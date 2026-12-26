/**************************************************************************/
#ifndef __TIMEKEEPER_H 
#define __TIMEKEEPER_H

#include "freeRTOS.h"
#include "timers.h"

#define TIME_ONE_SEC 1000
#define TIMER_TICK_PERIOD_MS     pdMS_TO_TICKS(TIME_ONE_SEC)

uint32_t get_current_timeStamp(void);
void set_current_timeStamp(uint32_t time);
void vUpdateTickCallback(TimerHandle_t xTimer);
uint16_t is_time_out(uint32_t end_time);
uint16_t get_time_remaining(uint32_t end_time, uint32_t *remaining_time);

#endif /* end __TIMEKEEPER_H*/
/*****************************************************************************
**                            End Of File
******************************************************************************/
