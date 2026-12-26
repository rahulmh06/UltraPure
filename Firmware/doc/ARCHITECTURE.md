# Firmware architecture

Firmware for the H2OPure control card (`H2OPureControlCard`). It runs on an NXP LPC1768 with FreeRTOS, switches the pumps, valves and UV lamps of a water purifier, reads its sensors, and is configured and commanded by a PC over a serial link.

This document describes the firmware of February 2025 with the corrections listed in [`CHANGES.md`](CHANGES.md). Parts that exist in the source but are not used are marked as such. Known problems are in [section 10](#10-known-limits).

## 1. Overview

```mermaid
flowchart LR
    PC["PC application<br/>(WaterApplications)"]
    subgraph CARD["Control card: LPC1768"]
        FW["H2OPureControlCard<br/>firmware"]
    end
    DO["Relays, pumps, valves<br/>16 outputs, MCZ33996"]
    AO["4 variable outputs<br/>L7987L: RO pump, EDI"]
    UV["UV lamps 1 to 3<br/>drive and feedback"]
    DI["Leak detectors and<br/>digital inputs"]
    COND["Conductivity cells<br/>DG409 multiplexers"]
    ADC["Temperature, RO pressure<br/>ADS1118"]
    LVL["Tank level<br/>AMS5915 pressure sensor"]
    FLOW["Flow meters 1 and 2"]

    PC <-->|"UART0, 19200 8N1"| FW
    FW -->|SSP0| DO
    FW -->|PWM1| AO
    ADC -->|SSP0| FW
    FW <-->|"SSP0 and GPIO"| UV
    DI -->|GPIO| FW
    COND -->|"Timer 1 capture"| FW
    LVL -->|I2C1| FW
    FLOW -->|"Timer 0 and 2"| FW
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
        T1["UltraPureWater<br/>Type 1, not started"]
    end
    subgraph MOD["modules: functions"]
        CMD["command_interface"]
        OUT["output_controller"]
        MEAS["Level, Flow, Pressure,<br/>conductivity"]
        SAFE["leak, uvLight,<br/>status_indicator"]
    end
    subgraph DRV["drivers: hardware"]
        BUS["uart, ssp, i2c, tim,<br/>pwm, watchdog"]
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
| `modules` | One file per function: commands, outputs, level, flow, pressure, conductivity, leak, UV, status |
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
    C->>C: SSP0, MCZ33996 reset, L7987L, PWM, I2C1
    C->>C: level timer, pressure
    C->>C: ADS1118 task, conductivity task
    C->>C: flow counters and timer
    C->>C: Type 2 task and status timer
    C->>C: watchdog
    M->>K: vTaskStartScheduler
    Note over K: Tasks run from here
```

After every reset all outputs are disabled and settings are back to their compiled defaults. Nothing is stored on the card, so **the PC must send the whole configuration again after each reset**. The card asks for it with `<CR01>`.

## 4. Tasks, timers and interrupts

### Tasks

| Task | Priority | Stack (words) | Job |
|---|---|---|---|
| `CMD` `vTaskCmdInterface` | 4 | 100 | Checks and runs PC commands |
| `T2` `vTaskType2Control` | 1 | 100 | Runs the Type 2 state machine every 500 ms |
| Conductivity `vTaskConductivityMonitor` | 1 | 80 | Measures one channel at a time |
| FreeRTOS timer task | 1 | 80 | Runs every callback below |
| ADC `vADS1118_scanTask` | 0 | 80 | Reads temperatures and RO pressure |
| Idle | 0 | 80 | |

### Software timers

| Timer | Period | Job |
|---|---|---|
| Status | 1 s | Blinks LED1, feeds the watchdog, sends waiting leak alarms, counts down the PC link time and sends `LIVE` |
| Flow | 1 s | Reads the pulse counters and compares the flow with its limits |
| Level | 2.5 s | Reads the tank level, sets the production and distribution permission, reports to the PC |
| Type 2 status | 1 s | Reports the state to the PC, runs the recirculation pump and valve |

The UV feedback timer exists, but its start is commented out in `vConfigInit()`. Callbacks share one task, so a slow callback delays all the others.

### Interrupts

| Handler | Source | Passes data to |
|---|---|---|
| `UART0_IRQHandler` | PC serial link | Receive queue and semaphore; empties the transmit queue |
| `TIMER1_IRQHandler` | Conductivity signal edges | Sample buffer, then a semaphore after 20 samples |
| `EINT3_IRQHandler` | GPIO inputs on ports 0 and 2 | The callback registered for that input (sets the leak error) |
| `SSP0_IRQHandler` | SPI transfer | Semaphore |
| `I2C1_IRQHandler` | Level sensor transfer | Semaphore |

All of these use priority `configAPP_INTERRUPT_PRIORITY` (6), set in `FreeRTOSConfig.h`. An interrupt that calls FreeRTOS must use 5 or a higher number. Never call `sendMsgToPC()` from an interrupt.

### Watchdog

The card resets itself in about 8 s if the timer task stops, or in about 13 s if the Type 2 task stops. A reset switches all outputs off, and the card then asks the PC for its settings. The watchdog is off while a debugger is connected. Code that keeps the Type 2 task busy for more than 5 s must call `watchdog_task_alive()`.

### Shared resources

| Object | Protects or carries |
|---|---|
| `xQueueUARTRxBuffer` (100), `xSemaphoreRxUART` | Received bytes, and the count of complete messages |
| `xQueueUARTTxBuffer` (100), `xMutexTxUART` | Bytes to send, one message at a time |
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
    Note over T2: next 500 ms pass
    T2->>SM: CFG_Start
    SM->>OUT: lDO_ON(output)
    OUT->>OUT: MCZ33996 over SSP0
    T2-->>PC: state report each second
```

## 6. Serial protocol

19200 baud, 8 data bits, no parity, 1 stop bit. The full command list is the `command` sheet of [`Product_API.xls`](Product_API.xls).

**Frame, both ways:** `<` + command + `>` + two checksum characters + newline. The checksum is the low byte of the sum of all characters from `<` to `>`, as two uppercase hex digits. Hex digits inside commands must be uppercase too.

The card ignores a message with a wrong checksum, one shorter than 9 characters or one longer than 20, newline included. It **answers every accepted command by sending it back**. `<LIVE>` is answered with character 06 hex and `XXX`.

Numbers sent to the card are hexadecimal. Numbers in reports are decimal with leading zeros, so every report has a fixed length. `nn` is two digits, `vvvv` four and `vvvvv` five.

### Link supervision

- The PC sends `<LIVE>` every second. The card also sends `<LIVE>` every second while it hears the PC.
- After 3 s without `<LIVE>` from the PC, the card stops reporting and stops Type 2 safely. It keeps its settings, so the operator can start again when the link is back.
- After a reset the card answers `<LIVE>` with `<CR01>` until it has received its settings (it looks for `<2@..>`).

### Commands

| Command | Action |
|---|---|
| `<EDnn>` `<DDnn>` | Enable or disable output `nn` (an output must be enabled before it can switch) |
| `<ODnn>` `<FDnn>` | Output on or off |
| `<EAnn>` `<DAnn>` | Enable or disable variable output `nn` |
| `<OAnnvvvv>` `<FAnn>` | Set variable output to 0 to 1000 (100.0 %), or switch it off |
| `<EInn>` `<DInn>` | Enable or disable general input |
| `<EL01>` `<DL01>` `<RL01>` | Leak detector enable, disable, reset (01 or 02) |
| `<EUnn>` `<DUnn>` `<RUnn>` | UV feedback enable, disable, reset |
| `<ECnn>` `<ETnn>` `<ERnn>` | Conductivity channel: measure, temperature compensation, report. `D` in place of `E` disables |
| `<EVxx>` `<DVxx>` | Level measurement on or off |
| `<EFnn>` `<EPnn>` | Flow meter, RO pressure sensor. `D` in place of `E` disables |
| `<CAvvvv>` to `<CFvvvv>` | Level: full count, empty count, start, minimum, maximum (% × 10), tank litres × 10. A count of 0 takes the present reading |
| `<CGnn\|vvvvv>` | Cell constant × 10000 |
| `<CHnn\|vvvvv>` `<CInn\|vvvvv>` | Flow meter limits: lowest and highest pulse count |
| `<Canvvvvv>` `<Cb0vvvvv>` | Reference resistor `n`, temperature reference |
| `<VHXX>` `<VSXX>` `<VMXX>` `<VNXX>` | Hardware version, software version, model, serial number |
| `<2@01>` `<2@00>` | Enable or disable Type 2. Disabling stops it safely |
| `<2#01>` `<2#00>` | Recirculation on or off |
| `<21xx>` `<20xx>` | Start or stop production |
| `<23xx>` `<22xx>` | Start or stop rinsing |
| `<25xx>` `<24xx>` | Start or stop service run |
| `<2Ann>` to `<2Inn>`, `<2Nnnvvvv>`, `<2Onnvvvv>` | Assign Type 2 outputs (section 7) |
| `<2!nn>` `<2$nn>` `<2%nn>` | Assign feed pressure switch, flow meter, RO pressure sensor |
| `<2avvvvv>` to `<2ivvvvv>` | Type 2 times in seconds, and pressures in bar |
| `<ARST>` | Reset the card |
| `<1...>` | Type 1 settings: stored, but nothing uses them |

**Numbering starts at 0**: `<ED00>` is DO_1 and `<EU00>` is UV lamp 1. The exceptions are the leak detectors (01 and 02), `<RUnn>` (01 to 03) and the alarm messages, which start at 1. Conductivity channels 00 to 05 are the reference resistors and 06 to 11 (`06` to `0B` hex) are cells 1 to 6. One above the last number means "not fitted": 12 hex for outputs, 04 for variable outputs.

### Reports

| Message | Length | Meaning |
|---|---|---|
| `<LIVE>` | 9 | Heartbeat, every second |
| `<2{ss\|ee\|ttt\|>` | 17 | Type 2 state, error bits and time in seconds, every second |
| `<PRnn\|ttt\|rrrrrrrr\|>` | 23 | Channel, temperature × 10, resistivity in ohm |
| `<PL00\|pppp\|ccccc\|>` | 21 | Level % × 10, raw sensor count |
| `<AL01>` `<AL02>` | 9 | Leak alarm |
| `<AU01>` to `<AU03>` | 9 | UV lamp feedback alarm (monitor not started) |
| `<CR01>` | 9 | The card was reset and needs its settings |
| `^` in place of the first letter | | Unknown command |

Lengths include the checksum and newline.

## 7. Type 2 (pure water) process

`PureWaterControl.c` holds the task and commands. `SM_PureWater.c` holds the states.

```mermaid
stateDiagram-v2
    [*] --> Idle
    Idle --> CheckFeedWater: start, rinse or service run
    CheckFeedWater --> Rinsing: feed pressure OK
    CheckFeedWater --> Idle: no feed water
    Rinsing --> Diversion: 10 s
    Diversion --> Permeate: rinsing time
    Diversion --> Idle: rinse only, finished
    Permeate --> Production: diversion time, RO pressure OK
    Permeate --> Idle: RO pressure wrong
    Production --> StandBy: tank full
    StandBy --> CheckFeedWater: level at start point
    note right of Idle: A stop returns to Idle from any state
```

The states are named after what comes next, so the name is one step ahead of the valves:

| No. | State | On screen | Outputs on during the state |
|---|---|---|---|
| 0 | Idle | IDLE | None |
| 1 | StandBy | STBY | None, waiting for the tank level |
| 2 | CheckFeedWater | FWTR | Feed pump |
| 3 | Rinsing | RINS | Feed pump, feed valve |
| 4 | Diversion | DVRN | + RO pump, rinsing valve (**this is the actual rinse**) |
| 5 | Permeate | PRMT | Rinsing valve off, diversion valve on |
| 6 | Production | PROD | Diversion valve off, EDI valve and EDI current on |

If a feed pressure switch is assigned, CheckFeedWater waits up to the pressure build time for it, then shows "good" for 3 s.

| Error bits | Meaning | Error bits | Meaning |
|---|---|---|---|
| 1 | No feed water | 16 | RO pressure low |
| 2 | Feed water good | 32 | RO pressure high |
| 4 | Flow too low | 64 | Busy: safe stop running |
| 8 | Flow too high | | |

| Code | Output | Code | Setting |
|---|---|---|---|
| `A` | Feed pressure pump | `a` | Rinsing time |
| `B` | Feed water valve | `b` | Diversion time |
| `D` | Rinsing valve | `c` | Diversion off time (stored, not used) |
| `E` | Diversion valve | `d` | Pressure build time |
| `F` | Permeate valve (switched off at a stop, never on) | `e` `f` | Recirculation on and off time |
| `G` | EDI valve | `g` `h` | RO pressure minimum and maximum |
| `H` `I` | Recirculation pump and valve | `i` | RO pressure at which a stop may finish |
| `N` | RO pump, variable output and value | | |
| `O` | EDI current, variable output and value | | |

The RO pump is used as on/off: the PC app always sends 1000 (100 %).

**Safe stop** (`execute_safe_stop()`): feed pump off, wait 2 s, feed valve closed, rinsing valve open, EDI and RO pump off, wait up to 10 s for the RO pressure to fall, rinsing valve closed, everything off.

**What stops it**
- A stop command, or disabling Type 2.
- A leak.
- No `<LIVE>` from the PC for 3 s.
- No feed water, or a wrong RO pressure before production.
- A full tank. This is a pause: production starts again when the level falls to the start point. A stop command during the pause ends it.

**Tank level control.** Production is allowed when the level falls to the start level (default 80.0 %) and is blocked at the maximum (90.0 %). Distribution, which the recirculation pump follows, stops at the minimum (10.0 %) and is allowed again at the start level. Both are blocked while level measurement is off.

**Type 1 (ultra pure water)** has files with the same layout, but its task is not started. It controls nothing yet.

## 8. Other functions

| Function | How it works |
|---|---|
| Outputs | `output_controller.c` keeps one 16-bit image and sends it to the MCZ33996 on each change. DO_12 to DO_15 switch together and drive UV lamp 1. DO_17 and DO_18 are direct pins for UV lamps 2 and 3 |
| Variable outputs | `L7987L.c` and `pwm.c` drive 4 power outputs with PWM1. An output has an enable pin and a value of 0 to 1000 |
| Conductivity | The DG409s select one of 6 reference resistors or 6 cells. Timer 1 times 20 signal edges, the middle values are averaged, and resistance is interpolated from the references, then divided by the cell constant |
| Temperature, RO pressure | The two ADS1118 converters are read in turn by a background task |
| Leak | A falling edge sets the error at once, inside the interrupt. The status timer then sends the alarm to the PC, within 1 s, and tries again if it could not be sent |
| UV feedback | **The monitor is not started**, so a failed lamp is not reported. The code is there: a lamp that is on without feedback for 4 checks in a row would be switched off and raise an error |
| Flow | Pulses are counted in hardware. Every 6 s the count is compared with the limits. Too little flow in production switches the EDI current off |

| LED | Meaning |
|---|---|
| LED1 | Blinks: firmware running |
| LED4 | Toggles on each conductivity measurement |
| LED5 | Toggles on each level reading |
| LED6 | Blinks while Type 2 runs, or on if a software timer could not be created |

**In the source but not started:** UV feedback monitor, Type 1, AT24C512 EEPROM, `timeKeeper`, I2C2, and the Modbus map in the project's `doc` folder.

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
| Flow meters 1, 2 | P1.27 (CAP0.1), P0.5 (CAP2.1) |
| ADS1118 select 1, 2 | P2.5, P2.4 |
| Variable outputs 1 to 4, PWM | P3.25, P1.18, P1.21, P1.26 |
| Variable outputs 1 to 4, enable | P2.6, P1.28, P1.29, P0.0 |
| LED1 to LED6 | P1.0, P1.1, P1.4, P1.8, P1.9, P1.10 |

Connector details are in `connection info.xlsx` in `workspace/H2OPureControlCard/doc`.

## 10. Known limits

Found by reading the code. None is fixed yet.

| Problem | Effect | Where |
|---|---|---|
| The UV feedback monitor is not started | A failed UV lamp is not reported | `config.c` |
| Leak detectors react only to a change | A leak already present when the detector is enabled is not reported until it is reset with `<RL..>` | `leak.c` |
| Several tasks change the output image without a lock | A switch command can be lost if two happen together | `output_controller.c` |
| Only Type 2 stops when the PC link is lost | Outputs switched on directly with `<ODnn>` or `<OAnn..>` stay on | `PureWaterControl.c` |
| Recirculation does not stop on a leak | The pump keeps following the tank level | `PureWaterControl.c` |
| Status errors above 99 or times above 999 s need an extra digit | The PC app drops that status message | `PureWaterControl.c` |
| A version request is also answered with the request itself | The PC may show the echo instead of the version | `command_interface.c` |
| Stack overflow checking is off, and task stacks are small | An overflow would not be detected | `FreeRTOSConfig.h` |

## 11. Where to make changes

| To | Change |
|---|---|
| Add a PC command | `command_interface.c`, and `commands.h` in the PC application |
| Change the Type 2 sequence | `SM_PureWater.c`. The `States` enum, the state map and all three event tables must stay in the same order, and the exit functions name the state that follows |
| Add a periodic job | A timer in `config.c`: add its number and raise `NUM_TIMERS`. Five timers can be started before the scheduler; for more, raise `configTIMER_QUEUE_LENGTH` |
| Read an input | `lDI_Read(DI_x)` for any input, `lSENSOR_Read(SENSOR_x)` for general inputs 1 to 5 only |
| Change a pin | The tables at the top of `input.c` or `output.c` |
| Add an error | `ERROR_ID` in `status_indicator.h`. Only leaks stop Type 2 |
