/*
 * uvLight.h
 *
 *  Created on: 02-Apr-2021
 *      Author: Rahul
 */

#ifndef MODULES_UVLIGHT_H_
#define MODULES_UVLIGHT_H_

#include "freeRTOS.h"
#include "timers.h"

#define UV_MAX 3
#define UV_1 0
#define UV_2 1
#define UV_3 2

#define UVFB_1_RETRY_COUNT 4
#define UVFB_2_RETRY_COUNT 4
#define UVFB_3_RETRY_COUNT 4

#define uvFeedbackMONITOR_TIMER_PERIOD_MS     pdMS_TO_TICKS(5000)

void vMonitorUVFeedbackCallback( TimerHandle_t xTimer);

int32_t enable_uv_feedbak(int uvfbId);
int32_t disable_uv_feedbak(int uvfbId);
void clear_uvfb_error(int uvfbId);

int32_t uv_on(int uvId);
int32_t uv_off(int uvId);

//void uv_start(int uvId);
//void uv_stop(int uvId);
//int report_total_burning_hours(int uvId);
//
//void disable_uv(int uvId);
//void enable_uv(int uvId);

#endif /* MODULES_UVLIGHT_H_ */
