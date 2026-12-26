/****************************************************************************
 *   $Id:: uart.h 5751 2010-11-30 23:56:11Z usb00423                        $
 *   Project: NXP LPC17xx UART example
 *
 *   Description:
 *     This file contains UART code header definition.
 *
 ****************************************************************************
 * Software that is described herein is for illustrative purposes only
 * which provides customers with programming information regarding the
 * products. This software is supplied "AS IS" without any warranties.
 * NXP Semiconductors assumes no responsibility or liability for the
 * use of the software, conveys no license or title under any patent,
 * copyright, or mask work right to the product. NXP Semiconductors
 * reserves the right to make changes in the software without
 * notification. NXP Semiconductors also make no representation or
 * warranty that such application will be suitable for the specified
 * use without further testing or modification.
****************************************************************************/
#ifndef __TIM_H 
#define __TIM_H

#include "FreeRTOS.h"
#include "semphr.h"
#include "task.h"
#include "timers.h"

// for MODBUS
uint32_t tim_RIT_init(uint32_t  uSecTout);
uint32_t tim_RIT_enable(void);
uint32_t tim_RIT_disable(void);

// for FLOW
void tim_TIM2_init(void);
void tim_TIM2_stop(void);
void tim_TIM2_start(void);

void tim_TIM0_init(void);
void tim_TIM0_stop(void);
void tim_TIM0_start(void);

// for conductivity
void tim_TIM1_init(void);

#endif /* end __TIM_H */
/*****************************************************************************
**                            End Of File
******************************************************************************/
