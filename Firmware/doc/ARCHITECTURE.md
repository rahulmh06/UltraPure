# Firmware architecture

Firmware for the H2OPure control card (`H2OPureControlCard`). It runs on an NXP LPC1768 with FreeRTOS, switches the pumps, valves and UV lamps of a water purifier, reads its sensors, and is configured and commanded by a PC over a serial link.

This document describes the code as it is. Parts that exist in the source but are not used are marked as such. Known problems are in [section 10](#10-known-limits).

## 1. Overview

```mermaid
flowchart LR
    PC["PC application<br/>(WaterApplications)"]
    subgraph CARD["Control card: LPC1768"]
        FW["H2OPureControlCard<br/>firmware"]
    end
    DO["Relays, pumps, valves<br/>16 outputs, MCZ33996"]
    UV["UV lamps 1 to 3<br/>drive and feedback"]
    DI["Leak detectors and<br/>digital inputs"]
    COND["Conductivity cells<br/>DG409 multiplexers"]
    LVL["Tank level<br/>AMS5915 pressure sensor"]
    FLOW["Flow meters 1 and 2"]

    PC <-->|"UART0, 19200 8N1"| FW
    FW -->|SSP0| DO
    FW <-->|"SSP0 and GPIO"| UV
    DI -->|GPIO| FW
    COND -->|"Timer 1 capture"| FW
    LVL -->|I2C1| FW
    FLOW -->|"Timer 2, PWM1 counter"| FW
```

| Item | Value |
|---|---|
| Controller | LPC1768, Cortex-M3, 100 MHz from a 12 MHz crystal |
| Memory | 512 KB flash, 32 KB main RAM, 32 KB AHB RAM (unused) |
| RTOS | FreeRTOS 10.4.1, 1 ms tick, preemptive, `heap_4`, 19 KB heap |
| IDE | MCUXpresso IDE, **Debug** configuration |
| Entry point | `main()` in `src/H2OPureControlCard.c` |

## 2. Projects and layers

The workspace has four projects. The three libraries are linked into the application.

| Project | Contents |
|---|---|
| `H2OPureControlCard` | The application |
| `StateMachine` | Table-driven state machine engine and fixed-block allocator |
| `FreeRTOS_LPC1968` | FreeRTOS kernel and `FreeRTOSConfig.h` (the name is a typo for LPC1768) |
| `CMSIS_CORE_LPC17xx` | Register definitions and clock setup |

```mermaid
flowchart TB
    subgraph SYS["system: process control"]
        CFG["config.c<br/>startup"]
        T2["PureWater<br/>Type 2"]
        T1["UltraPureWater<br/>Type 1, stub"]
    end
    subgraph MOD["modules: functions"]
        CMD["command_interface"]
        OUT["output_controller"]
        MEAS["Level, Flow, conductivity"]
        SAFE["leak, uvLight,<br/>status_indicator"]
    end
    subgraph DRV["drivers: hardware"]
        BUS["uart, ssp, i2c, tim, pwm"]
        IO["input, output, GPIO"]
        PER["periferals: MCZ33996, DG409,<br/>AMS5915, ADS1118, AT24C512, L7987L"]
    end
    LIB["StateMachine, FreeRTOS, CMSIS"]

    SYS --> MOD --> DRV --> LIB
    SYS --> LIB
```

| Folder (under `src` and `inc`) | Responsibility |
|---|---|
| `system` | Startup, and the Type 1 and Type 2 process sequences |
| `modules` | One file per function: commands, outputs, level, flow, conductivity, leak, UV, status |
| `drivers` | On-chip peripherals and pins |
| `drivers/periferals` | External chips on the board |

The layering is a convention. A few drivers call upwards; for example, `ADS1118.c` drives a status LED.

## 3. Startup

```mermaid
sequenceDiagram
    participant R as ResetISR
    participant M as main
    participant C as vConfigInit
    participant K as FreeRTOS
    R->>M: clock and RAM ready
    M->>C: vInitialise
    C->>C: status LEDs, status timer, inputs
    C->>C: UART0, its queues, command task
    C->>C: UV timer, flow counters and timer
    C->>C: SSP0, MCZ33996 reset, UV pins, I2C1
    C->>C: conductivity task, level timer
    C->>C: Type 2 task and timer, Type 1 task and timer
    M->>K: vTaskStartScheduler
    Note over K: Tasks run from here
```

After every reset all outputs are disabled and settings are back to their compiled defaults. Nothing is stored on the card, so **the PC must send the whole configuration again after each reset**.

## 4. Tasks, timers and interrupts

### Tasks

| Task | Priority | Stack (words) | Job |
|---|---|---|---|
| `CMD` `vTaskCmdInterface` | 4 | 100 | Parses PC commands and calls the modules |
| `T2` `vTaskType2Control` | 1 | 100 | Runs the Type 2 state machine every 250 ms |
| `T1` `vTaskType1Control` | 1 | 100 | Wakes every 250 ms; its logic is commented out |
| Conductivity `vTaskConductivityMonitor` | 1 | 80 | Measures one channel at a time |
| FreeRTOS timer task | 1 | 80 | Runs every callback below |
| Idle | 0 | 80 | |

`CMD_INTERFACE_PRIORITY` is 6, but FreeRTOS limits it to `configMAX_PRIORITIES - 1`, which is 4.

### Software timers

| Timer | Period | Job |
|---|---|---|
| Status | 750 ms | Blinks LED1, shows error and warning LEDs, sends waiting leak alarms, sends `LIVE` every second call |
| UV feedback | 5 s | Checks that lamps that are on give feedback |
| Flow | 250 ms | Reads the pulse counters; the values are not used yet |
| Level | 2.5 s | Reads the tank level and sets the production permission |
| Type 2 status | 1 s | Reports the state and step time to the PC |
| Type 1 status | 1 s | Empty callback |

Callbacks share one task, so a slow callback delays all the others.

### Interrupts

| Handler | Source | Passes data to |
|---|---|---|
| `UART0_IRQHandler` | PC serial link | Receive queue and semaphore; empties the transmit queue |
| `TIMER1_IRQHandler` | Conductivity signal edges | Sample buffer, then a semaphore after 20 samples |
| `EINT3_IRQHandler` | GPIO inputs on ports 0 and 2 | The callback registered for that input (sets the leak error) |
| `SSP0_IRQHandler` | SPI transfer | Semaphore |
| `I2C1_IRQHandler` | Level sensor transfer | Semaphore |

All of these use priority `configAPP_INTERRUPT_PRIORITY` (6), set in `FreeRTOSConfig.h`. An interrupt that calls FreeRTOS must use 5 or a higher number. Never call `sendMsgToPC()` from an interrupt.

### Shared resources

| Object | Protects or carries |
|---|---|
| `xQueueUARTRxBuffer` (20), `xSemaphoreRxUART` | Received bytes, and the count of complete messages |
| `xQueueUARTTxBuffer` (25), `xMutexTxUART` | Bytes to send, one message at a time |
| `xMutex_ssp`, `xMutex_i2c1` | One user of each bus at a time |
| `eventId_` in `PureWaterControl.c` | Latest Type 2 command, from `CMD` to `T2` |

## 5. How a command becomes an action

```mermaid
sequenceDiagram
    participant PC
    participant ISR as UART0 ISR
    participant CMD as CMD task
    participant T2 as T2 task
    participant SM as State machine
    participant OUT as output_controller
    PC->>ISR: start command, newline
    ISR->>CMD: bytes by queue, then semaphore
    CMD->>T2: pureWater_event sets eventId_
    Note over T2: next 250 ms pass
    T2->>SM: CFG_Start
    SM->>OUT: lDO_ON(output)
    OUT->>OUT: MCZ33996 over SSP0
    T2-->>PC: state report each second
```

## 6. Serial protocol

**PC to card:** `<` + command + `>` + two checksum characters + newline. The card does not check the checksum. It ignores a message that has no `<` or `>`, is longer than 15 characters including the newline, or has lost its newline. It sends no reply in those cases.

**Card to PC:** the same frame. The checksum is the low byte of the sum of all characters from `<` to `>`, as two uppercase hex digits.

Numbers are hexadecimal. `nn` is two digits and `vvvvv` is five.

### Commands

| Command | Action |
|---|---|
| `<EDnn>` `<DDnn>` | Enable or disable output `nn` (an output must be enabled before it can switch) |
| `<ODnn>` `<FDnn>` | Output on or off |
| `<EInn>` `<DInn>` | Enable or disable digital input |
| `<EL01>` `<DL01>` `<RL01>` | Leak detector enable, disable, reset (01 or 02) |
| `<EUnn>` `<DUnn>` `<RUnn>` | UV feedback enable, disable, reset (01 to 03) |
| `<ECnn>` `<ETnn>` `<ERnn>` | Conductivity channel: measure, temperature compensation, report. `D` in place of `E` disables |
| `<EVxx>` `<DVxx>` | Level measurement on or off |
| `<CA..>` to `<CF..>` | Level calibration (4 digits): full, empty, start, minimum, maximum, tank litres |
| `<CG..>` `<Ca..>` `<Cb..>` | Cell constant, reference resistors, temperature reference |
| `<VHXX>` `<VSXX>` `<VMXX>` `<VNXX>` | Hardware version, software version, model, serial number |
| `<LIVE>` | Heartbeat answer. The PC app sends it each time it receives `LIVE`. No reply |
| `<2@01>` `<2@00>` | Enable or disable Type 2. Disabling stops it and switches its outputs off |
| `<21xx>` `<20xx>` | Start or stop Type 2. Start is ignored while Type 2 is disabled |
| `<2Ann>` to `<2Gnn>` | Assign Type 2 outputs (section 7) |
| `<2!nn>` | Assign the feed water pressure sensor |
| `<2avvvvv>` to `<2dvvvvv>` | Type 2 step times in ms |
| `<1...>` | Type 1 settings: stored, but nothing uses them |

> **Numbering differs.** `ED`, `DD`, `OD`, `FD` and the other `E` and `D` commands count from 1. The Type 2 assignments (`2A` to `2G`, `2!`) count from 0, so `<2A00>` means DO_1. An output value of `12` hex (18) means "not fitted".

### Reports

| Message | Meaning |
|---|---|
| `LIVE` | Heartbeat, every 1.5 s. The PC must answer it |
| `2{state\|ms\|` | Type 2 state number and step time |
| `PRnn\|temp\|ohms\|` | Channel, temperature × 10, resistance |
| `PL01\|level\|litres\|` | Level in tenths of a percent, tank size |
| `AL01` `AL02` | Leak alarm |
| `AU01` to `AU03` | UV lamp feedback alarm |
| `AP01` | Feed water pressure low |
| `^` + echoed character + `00` | Unknown command |

## 7. Type 2 (pure water) process

`PureWaterControl.c` holds the task and settings. `SM_PureWater.c` holds the states.

```mermaid
stateDiagram-v2
    [*] --> Idle
    Idle --> StartPureWater: start
    StartPureWater --> BuildPressure: 3 s warm-up
    BuildPressure --> Rinsing: pressure build time, pressure OK
    Rinsing --> Diversion: rinsing time
    Diversion --> Permeate: diversion time
    Permeate --> Production: diversion time
    Production --> WaitForProduction
    WaitForProduction --> WaitForProduction: permeate valve follows tank level
    WaitForProduction --> Idle: stop, disable or fault
    note right of Idle: Stop, disable or a fault returns to Idle from any state
```

Timed steps pass through `WaitForStartPureWater` while they count down. It is left out of the diagram, along with `Completed` and `Failed`, which the start command never leads to.

| No. | State | What it switches |
|---|---|---|
| 0 | Idle | All Type 2 outputs off and disabled |
| 3 | StartPureWater | Enables the outputs, switches nothing on |
| 5 | BuildPressure | Feed pressure pump on; no wait if no pressure sensor is assigned |
| 6 | Rinsing | Feed valve, RO pump and rinsing valve on |
| 7 | Diversion | Diversion valve on |
| 8 | Permeate | Nothing new; waits the diversion time again |
| 9, 10 | Production, WaitForProduction | Permeate valve on while the tank needs water |

Outputs stay on from the state that switches them on until Idle, except the permeate valve.

| Code | Output | Code | Time |
|---|---|---|---|
| `A` | Feed pressure pump | `a` | Rinsing |
| `B` | Feed water valve | `b` | Diversion |
| `C` | RO pump (on/off) | `c` | Diversion off (stored, not used) |
| `D` | Rinsing valve | `d` | Pressure build |
| `E` | Diversion valve | | |
| `F` | Permeate valve | | |
| `G` | EDI valve (enabled, never switched on) | | |

**What stops it**
- A stop command or disabling Type 2.
- Any active error: leak, or UV feedback failure.
- No valid message from the PC for 10 s (`PC_LINK_TIMEOUT_MS`). It stays stopped until the PC sends a new start.
- Low feed pressure from the rinsing step onwards, if a sensor is assigned. This also sends `AP01`.

**Tank level control.** Production is allowed when the level falls to the start level (80.0 %) and is blocked at the maximum (90.0 %). These are the defaults. It is also blocked whenever level measurement is off, so **the permeate valve never opens unless `<EV..>` has been sent**.

**Type 1 (ultra pure water)** has the same file layout, but its states and events are commented out. It controls nothing yet.

## 8. Other functions

| Function | How it works |
|---|---|
| Outputs | `output_controller.c` keeps one 16-bit image and sends it to the MCZ33996 on each change. DO_12 to DO_15 switch together and drive UV lamp 1. DO_17 and DO_18 are direct pins for UV lamps 2 and 3 |
| Conductivity | The DG409s select one of 6 reference resistors or 6 cells. Timer 1 times 20 signal edges, the middle values are averaged, and resistance is interpolated from the references |
| Temperature | The ADS1118 scan is switched off, so the reported temperature stays at 25.0 |
| Leak | A falling edge sets the error at once, inside the interrupt. The status timer then sends the alarm to the PC, within 750 ms, and tries again if it could not be sent |
| UV feedback | A lamp that is on without feedback for 4 checks in a row (15 to 20 s) is switched off and raises an error |
| Flow | Pulses are counted in hardware, but no flow rate or volume is calculated yet |

| LED | Meaning |
|---|---|
| LED1 | Blinks: firmware running |
| LED2 | Error active |
| LED3 | Warning active |
| LED4 | Toggles on each conductivity measurement |
| LED5 | Toggles on each level reading |
| LED6 | A software timer could not be created |

**In the source but not started:** ADS1118 temperature scan, AT24C512 EEPROM and signature check, PWM speed control with the L7987L, `timeKeeper`, I2C2, and the Modbus map in the project's `doc` folder.

## 9. Pin map

| Function | Pins |
|---|---|
| UART0 to PC | P0.2 TX, P0.3 RX |
| SSP0 | P1.20 clock, P1.23 in, P1.24 out |
| MCZ33996 | P2.13 select, P2.12 reset |
| I2C1 level sensor | P0.19 data, P0.20 clock |
| UV lamps 2, 3 | P4.28, P0.4 |
| Leak 1, 2 (DI_1, DI_2) | P0.16, P2.8 |
| UV feedback 1 to 3 (DI_3 to DI_5) | P0.21, P2.7, P2.2 |
| General inputs 1 to 5 (DI_6 to DI_10) | P2.11, P0.22, P0.18, P0.15, P0.17 |
| Conductivity signal | P1.19 (CAP1.1) |
| DG409 address, enables | P0.28, P1.30; P3.26, P1.22, P1.25 |
| Flow meters | P2.6 (PCAP1.0), P0.5 (CAP2.1) |
| LED1 to LED6 | P1.0, P1.1, P1.4, P1.8, P1.9, P1.10 |

Connector details are in `connection info.xlsx` in `workspace/H2OPureControlCard/doc`.

## 10. Known limits

Found by reading the code. None has been checked on hardware, and none is fixed here.

### Can affect safe operation

| Problem | Effect | Where |
|---|---|---|
| No watchdog | Outputs stay as they are if the firmware hangs | whole firmware |
| Only Type 2 stops when the PC link is lost | Outputs switched on directly with `<ODnn>` stay on | `PureWaterControl.c` |
| Leak detectors react only to a change | A leak already present when the detector is enabled is not reported until it is reset with `<RL..>` | `leak.c` |
| Several tasks change the output image without a lock | A switch command can be lost if two happen together | `output_controller.c` |

### Function gaps

| Problem | Effect |
|---|---|
| The PC app reads the Type 2 enable setting only after the temperature compensation setting | The app never saves temperature compensation, so on a new PC it always disables Type 2 |
| Six timers are started before the scheduler, but the timer queue holds five | The Type 1 timer never starts (harmless today, as its callback is empty) |
| The PC sends six digits for a cell constant of about 1.05 or more | The message is too long, so the card ignores it and keeps the old constant |
| Numbers in reports are not padded, but the PC app expects fixed lengths | The app ignores every level and Type 2 state report, and conductivity below 10 MΩ. See the [PC app document](../../WaterApplications/doc/ARCHITECTURE.md#10-known-problems) |
| Step times are stored in 16 bits | Times above 65535 ms are cut short |
| Stack overflow checking is off, and task stacks are small | An overflow would not be detected |
| PWM1 counts flow pulses | It cannot also drive PWM outputs |

## 11. Where to make changes

| To | Change |
|---|---|
| Add a PC command | `command_interface.c`, and `commands.h` in the PC application |
| Change the Type 2 sequence | `SM_PureWater.c`. The `States` enum, the state map and all three event tables must stay in the same order |
| Add a periodic job | A timer in `config.c`: add its number, raise `NUM_TIMERS`, and raise `configTIMER_QUEUE_LENGTH` |
| Read an input | `lDI_Read(DI_x)` for any input, `lSENSOR_Read(SENSOR_x)` for general inputs 1 to 5 only |
| Change a pin | The tables at the top of `input.c` or `output.c` |
| Add an error | `ERROR_ID` in `status_indicator.h`. Any error also stops Type 2 |
