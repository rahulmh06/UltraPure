/*****************************************************************************
 *Module name                     :   status_indicator.h

 *Module ID                       :	1

 *Purpose of the module           :  Header file for status_indicator.c

 *Author/s                        :   Rahul Mhatre

 *Date written                    :   27/03/2021

 *Modification History
    >   Revision                :	1.0.0.0
    >   Purpose of Modification :	status defined
    >   Modification details    :
    >   Modified date           :
    >   Modified by             :

 *****************************************************************************/
#ifndef __STATUS_INDICATOR_h__
#define __STATUS_INDICATOR_h__

#include "freeRTOS.h"
#include "timers.h"

#define LED1	0 // live
#define LED2	1 // error
#define LED3	2 // Warning
#define LED4	3 // conductivity switching
#define LED5	4
#define LED6	5

int32_t lLED_ON(int32_t num);
int32_t lLED_OFF(int32_t num);

enum ERROR_ID{	NO_ERROR=0x0,
	LEAK_1_ERROR=0x01,
	LEAK_2_ERROR=0x02,
	CONFIGURATION_ERROR=0x4,
	EEPROM_ERROR=0x8,
	LPC1768_ERROR=0x10,
	UV1_FB_ERROR=0x20,
	UV2_FB_ERROR=0x40,
	UV3_FB_ERROR=0x80,
	DUMMY_ERROR=0xFFFF
};

//							UART0_ERROR=3,
//							TYPE2_ERROR=5,
//							TYPE1_ERROR=6};

enum WORNING_ID{ NO_WORNING=0x0,
	DUMMY_WORNING=0xFFFF
};

#define COM_TOUT 3
extern volatile uint8_t com_count;


#define statusIndicatorERROR_TIMER_PERIOD_MS     pdMS_TO_TICKS(1000)

void vUpdateStatusCallback( TimerHandle_t xTimer );

void set_error(enum ERROR_ID err);
uint32_t get_error();

void set_worning(enum WORNING_ID worn);
uint32_t get_worning();

void clear_error(enum ERROR_ID err);
void clear_worning(enum WORNING_ID worn);

#endif
