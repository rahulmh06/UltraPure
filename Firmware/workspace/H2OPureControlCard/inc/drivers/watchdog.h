#ifndef __WATCHDOG_H__
#define __WATCHDOG_H__

// Resets the card if the Type 2 task or the timer task stops running. After a
// reset all outputs are off until the PC sends its configuration again.
void init_watchdog(void);
void watchdog_task_alive(void);		// Type 2 task: call at least once a second
void watchdog_update(void);			// status timer callback: call every second

#endif // __WATCHDOG_H__
