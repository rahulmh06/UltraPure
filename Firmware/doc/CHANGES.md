# UltraPure: changes in this version

Dec 27, 2026 · Rahul Mhatre

## Summary

The repository now holds the control card firmware of February 2025, which is the version the PC application was written for. The faults found in that firmware and in the PC application are fixed. **Install the firmware and the PC application together. Neither has been tested on the real card yet.**

This replaces pull requests #1, #2 and #3, which were made for an older firmware.

## Faults fixed

### Safety

| Problem | Change |
| --- | --- |
| A stop pressed while the tank was full could be ignored. Production then started again by itself when the level fell | A stop is never overwritten |
| A stop during the 10 s wait before rinsing started the RO pump for 2 s with the feed pump off | On a stop, nothing is switched on |
| While waiting with a full tank, the card repeated the whole stop sequence and opened the rinsing valve about every 2.5 s | The sequence runs once |
| Disabling Type 2 while it ran left its outputs on | It now stops safely. Start is ignored while Type 2 is disabled |
| Outputs stayed as they were if the firmware hung | A watchdog resets the card, which switches everything off |

### PC link

| Problem | Change |
| --- | --- |
| After a break of 3 s the card stopped safely but lost its settings. The application had to be restarted, and still showed `PROD` | The card keeps its settings. The screen shows `NO LINK`, then recovers. The operator presses start again |
| Removing the USB serial cable needed a restart | The application opens the port again |
| After a card reset, the card had no settings until the application was restarted | The card asks for them with the new message `<CR01>` |
| Type 2 ran only if "Reply heartbeat" was ticked in SysConfig | The heartbeat is always on. The two options are removed |

### Firmware, other

| Problem | Change |
| --- | --- |
| It did not compile in MCUXpresso 25.6 (GCC 14.2) | Added the missing declarations |
| The leak alarm was sent from inside an interrupt, and interrupts had a priority FreeRTOS does not allow | The alarm is sent by a timer within 1 s. Interrupts use priority 6 |
| Every byte sent to the PC overwrote one extra byte | Corrected the queue item size |

### PC application, other

| Problem | Change |
| --- | --- |
| The raw level showed `\|>` | Shows the sensor count |
| `PRMT` and `DVRN` were the other way round from the card's state names | State 4 shows `DVRN` and state 5 shows `PRMT` |
| Constants for cells 5 and 6 were ignored | Cell numbers are sent in capital letters |
| On a new PC, Type 2 stayed disabled, and temperature compensation and recirculation were forgotten at restart | Both settings are saved and read correctly |
| Selecting the RO pump output also enabled an unrelated valve output | Removed |

## RO pump

The RO pump stays on its variable output, where it is wired, and is used as a simple on/off output. It always gets 100 %. The percentage box is removed from SysConfig.

## How it was tested

The real PC application was run on Linux against the real firmware code, with the card's hardware simulated.

| Test | Original | This version |
| --- | --- | --- |
| Full cycle, start to stop | Passed, with "Reply heartbeat" on | Passed, with no such setting |
| Link lost for 5 s while producing | Stopped, never recovered | Stopped, recovered, started again on command |
| Card reset while producing | Not tested | Settings sent again, started again on command |
| Serial port removed for 10 s | Not tested | Recovered, started again on command |
| Tank full, then stop pressed | Stop lost if pressed at the wrong moment | Always stopped, did not restart |
| Tank full, then level falls | Not tested | Started again by itself, as designed |
| Stop during the 10 s wait | RO pump ran for 2 s | RO pump stayed off |
| Rinse only, service run, disable while running, leak while running | Not tested | Passed |

The firmware also compiles and links for the LPC1768 with GCC 13, with the GCC 14 errors switched on: 46 KB of flash and 23 KB of RAM. It has not been built in MCUXpresso itself.

## Check on the real card

1. Build in MCUXpresso, program the card, and install the new PC application.
2. Run a full cycle with the pumps disconnected and watch the relays.
3. Pull the serial cable during production. Everything must be off within about 16 s, and the screen must show `NO LINK`. Plug it in and press start.
4. Fill the tank to the maximum. Production must pause. Press stop, then let the level fall. It must not start again.
5. Trigger each leak detector during production. The process must stop and the alarm must show.
6. Check that the RO pump runs at full speed.
7. Leave it running for a day, to confirm the watchdog does not reset it.

## To decide

**UV lamp monitoring is switched off in this firmware.** The call in `vConfigInit()` was already commented out, so it was left that way. A failed UV lamp is not reported.

Other known limits are in section 10 of the [firmware](ARCHITECTURE.md#10-known-limits) and [PC application](../../WaterApplications/doc/ARCHITECTURE.md#10-known-problems) documents.
