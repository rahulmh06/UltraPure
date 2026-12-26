/*
 * watchdog.c
 *
 * The status timer feeds the watchdog, but only while the Type 2 task is also
 * running. If the timer task hangs the card resets after WATCHDOG_TOUT_S. If
 * the Type 2 task hangs it resets after TASK_TOUT_S more.
 */
#include "LPC17xx.h"
#include "FreeRTOS.h"
#include "task.h"
#include "watchdog.h"

#define WATCHDOG_TOUT_S		8
#define TASK_TOUT_S			5
#define WATCHDOG_TICKS_1S	1000000UL	// internal RC oscillator 4 MHz / 4

static volatile uint8_t task_alive=0;

static void feed(void)
{
	// the two writes must not be separated
	taskENTER_CRITICAL();
	LPC_WDT->WDFEED = 0xAA;
	LPC_WDT->WDFEED = 0x55;
	taskEXIT_CRITICAL();
}

void init_watchdog(void)
{
	// a breakpoint would cause a reset, so leave it off under a debugger
	if(CoreDebug->DHCSR & CoreDebug_DHCSR_C_DEBUGEN_Msk) return;

	LPC_WDT->WDCLKSEL = 0;		// internal RC oscillator
	LPC_WDT->WDTC = WATCHDOG_TOUT_S * WATCHDOG_TICKS_1S;
	LPC_WDT->WDMOD = 0x03;		// enable, reset on timeout. Stays on until reset
	feed();
}

void watchdog_task_alive(void)
{
	task_alive = 1;
}

void watchdog_update(void)
{
	static uint8_t missed=0;

	if(task_alive){
		task_alive = 0;
		missed = 0;
	}else if(missed < TASK_TOUT_S){
		missed++;
	}

	if(missed < TASK_TOUT_S) feed();
}
