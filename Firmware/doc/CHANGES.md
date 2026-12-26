# UltraPure: changes made to date

Dec 27, 2026 · Rahul Mhatre

## Summary

The control card firmware compiles again, the Type 2 (pure water) process now runs, and several safety and memory faults are fixed. **Nothing has been merged into `main` or tested on the real board yet.**

The work is in three open pull requests in [rahulmh06/UltraPure](https://github.com/rahulmh06/UltraPure). Each one builds on the one before.

| Pull request | Contents | Branch |
| --- | --- | --- |
| [#1](https://github.com/rahulmh06/UltraPure/pull/1) | Build fix, Type 2 control fixes, architecture document | `fix/gcc14-build-and-type2-enable` |
| [#2](https://github.com/rahulmh06/UltraPure/pull/2) | UV and leak inputs, interrupt safety, serial memory errors | `fix/uv-leak-irq-serial-safety` |
| [#3](https://github.com/rahulmh06/UltraPure/pull/3) | RO pump on/off, stop when the PC link is lost | `fix/ro-pump-and-pc-link` |

The last branch contains everything, so one build of it tests all the changes.

## Firmware changes

| No. | Problem | Change | Pull request |
| --- | --- | --- | --- |
| 1 | The project did not compile in MCUXpresso 25.6. Its compiler, GCC 14.2, treats missing declarations and mismatched function pointers as errors | Added the declarations and matched the types. No change in behaviour | #1 |
| 2 | The Type 2 control loop never ran, because its enable check was always false | Corrected the check | #1 |
| 3 | Disabling Type 2 while it ran would leave its outputs on and ignore stop commands | Disabling now stops the process and switches its outputs off. Start is ignored while Type 2 is disabled | #1 |
| 4 | A stop command could be lost if it arrived while another command was being handled | The command is now taken and cleared in one step | #1 |
| 5 | A step time that was not a multiple of 250 ms ran far too long | The countdown now stops at zero | #1 |
| 6 | UV feedback and leak reset read the wrong input pins | Each now reads its own pin | #2 |
| 7 | The leak interrupt sent the PC message itself, which FreeRTOS does not allow | The interrupt sets the error at once. The message follows within 0.75 s and is retried if it fails | #2 |
| 8 | All interrupts ran at a priority FreeRTOS does not allow, and error flags could overwrite each other | Set an allowed priority (6) and protected the flags | #2 |
| 9 | A long or damaged PC message overwrote memory | Bad messages are ignored, and the next good one still works | #2 |
| 10 | Every byte sent to the PC overwrote one extra byte of memory | Corrected the send queue item size | #2 |
| 11 | Type 2 kept running if the PC was disconnected | Type 2 stops after 10 s without a valid PC message, until a new start | #3 |

The repository also has a new firmware architecture document, [`ARCHITECTURE.md`](ARCHITECTURE.md). It covers the code structure, tasks, serial commands, Type 2 process and pin map.

## PC application changes

Both changes are in pull request #3.

| Problem | Change |
| --- | --- |
| The RO pump was set up as a variable-speed output and sent as `<2N..>`, which the card ignores. The pump never switched on | The output settings screen lists the relay and valve outputs, and the app sends `<2C..>`. The percentage box is removed |
| The app answered the card’s heartbeat only if “Reply heartbeat” was ticked | The app always answers, and the option is removed |

## What is different in use

- **Type 2 commands now move real pumps and valves.** Before, a start command did nothing.
- **Update the PC app and the card together.** With an older app, Type 2 can stop after 10 s because the heartbeat is not answered.
- **Select the RO pump output once** in SysConfig and press **Set**. The old setting was a variable-speed number and is not reused. Until then the RO pump stays off.
- **Closing or restarting the PC app stops Type 2** if it is running.
- **UV lamps are judged by their real feedback pins.** A low pin means no feedback, and the lamp is switched off after 15 to 20 s. If the board’s signal is the other way round, healthy lamps will be switched off.
- **Outputs switched on directly from the PC are not stopped** when the link is lost. Only the Type 2 outputs are.

## Test results

The real source files were run in a PC simulation with stand-in pins, outputs and serial port. The PC app was built on Linux with Qt 5.15 and connected to a simulated card.

| Test | Before | After |
| --- | --- | --- |
| Type 2 disabled while running: outputs on 1 s later | 6 of 6 | 0 |
| Step times of 1100, 333 or 100 ms | Stuck after 10 minutes | Production in 5.5 to 8.5 s |
| UV lamp fails | No alarm | Alarm |
| UV lamp healthy, another input low | False alarm | No alarm |
| Leak reset while still wet | Error cleared | Error stays |
| PC message too long | Memory overwritten | Ignored |
| Message sent to the PC | Memory overwritten | 8 of 8 sent correctly |
| PC link lost during production | Not tested | Outputs off after 10.5 s |
| PC link healthy for 60 s | Not tested | Keeps running |
| RO pump set to “Relay 2” | Not tested | Saved and sent as `<2C07>` |

In the first two rows, “Before” is the code with only the enable check corrected (change 2).

The full firmware also compiles and links for the LPC1768 with GCC 13.2 and the stricter GCC 14 checks.

**Not tested yet**

- A build in MCUXpresso 25.6, or of the PC app with MSVC
- Anything on the real board
- Interrupt timing and priorities, which the simulation cannot show

## Board test and merge

Start with pumps and valves disconnected. Use the branch `fix/ro-pump-and-pc-link`.

- [ ] Clean and build **Debug** for all four firmware projects
- [ ] Build the PC app and select the RO pump output in SysConfig
- [ ] Type 2: enable, start, stop, start again, then disable while running. All outputs switch off each time
- [ ] RO pump output switches on at the rinsing step
- [ ] Unplug the PC cable during production. Type 2 outputs switch off in about 10 s, and nothing restarts on reconnecting
- [ ] UV lamps 1 to 3: no alarm with feedback connected, alarm in 15 to 20 s with it disconnected
- [ ] Leak 1 and 2: alarm when wet, error stays if reset while wet, clears when dry
- [ ] Conductivity and level readings are the same as before
- [ ] Production runs for more than a minute without stopping
- [ ] Repeat with pumps and valves connected

After the tests pass, merge in this order:

1. Merge #1 and delete its branch, so that #2 points to `main`.
2. Merge #2 and delete its branch, so that #3 points to `main`.
3. Merge #3.

## Problems still open

These were found by reading the code and are not fixed. The first four can affect safe operation.

| Problem | Effect |
| --- | --- |
| No watchdog | Outputs stay on if the firmware hangs |
| Leak detectors react only to a change | A leak already present when the detector is enabled is not reported until the detector is reset |
| Several tasks change the outputs without a lock | A switch command can be lost if two happen together |
| Stack overflow checking is off | An overflow would not be detected |
| The PC app reads the Type 2 enable setting only after the temperature compensation setting | On a new PC, Type 2 stays disabled, because the app never saves the temperature compensation setting |
| The PC app sends a cell constant of about 1.05 or more in a message that is too long | The card ignores it and keeps its old value |
| The PC app accepts readings only at an exact length, and the card sends shorter ones | Tank level and Type 2 state never appear on the screen. Conductivity appears only from 10 MΩ upwards |
| Step times are stored in 16 bits | A time above 65.5 s is cut short |
| Type 1 (ultra pure water) logic is commented out | Type 1 does not control anything |

**Question for the process owner:** the rinsing and diversion valves stay open through production until Type 2 stops. Is that intended?

## Files changed

The three pull requests change 28 files, not counting this one and `WaterApplications/doc/ARCHITECTURE.md`.

| Area | Files |
| --- | --- |
| Type 2 process | `PureWaterControl.c`, `SM_PureWater.c`, `SM_PureWater.h` |
| PC commands | `command_interface.c`, `command_interface.h`, `config.c` |
| UV, leak and status | `uvLight.c`, `leak.c`, `leak.h`, `status_indicator.c` |
| Drivers | `input.c`, `input.h`, `uart.c`, `i2c.c`, `ssp.c`, `tim.c` |
| FreeRTOS settings | `FreeRTOSConfig.h` |
| PC app: serial link and Type 2 | `cserialio.cpp`, `cserialio.h`, `commands.h`, `type2control.cpp`, `io_settings.h`, `t2_config.h` |
| PC app: settings screens | `configdigitaloutput.cpp`, `configdigitaloutput.ui`, `logconfig.cpp`, `logconfig.ui` |
| Documentation | `Firmware/doc/ARCHITECTURE.md` (new) |
