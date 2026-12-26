/*****************************************************************************
 *Module name                     :   status_indicator.c

 *Module ID                       :

 *Purpose of the module           :

 *Author/s                        :   Rahul Mhatre

 *Date written                    :   27/03/2021

 *Modification History
    >   Revision                :
    >   Purpose of Modification :
    >   Modification details    :
    >   Modified date           :
    >   Modified by             :
 *****************************************************************************/
#include "status_indicator.h"

#include "output.h"
#include "output_controller.h"
#include "uart.h"
#include "leak.h"
#include "watchdog.h"
#include "task.h"


// LED1 -> Live
// LED2 -> Error
// LED3 -> warning
// LED4 -> conductivity switching rate.
// LED5 -> level update rate
// LED6 -> type 2


const uint8_t vrLiveBuffer[]={'L','I','V','E'};
volatile uint8_t com_count=0; //COM_TOUT
//***************************************************************************/
volatile uint32_t gbl_error=NO_ERROR, gbl_worning=NO_WORNING;
//***************************************************************************/

// this is called periodically to update the status on LEDs
void vUpdateStatusCallback( TimerHandle_t xTimer )
{
	static int32_t status;

	/* Optionally do something if the pxTimer parameter is NULL. */
	configASSERT( pxTimer );

	status ^= 0x01;
	(status)? lLED_ON(LED1): lLED_OFF(LED1); // live indicator

//	(gbl_error)? lLED_ON(LED2): lLED_OFF(LED2); // error indicator

//	(gbl_worning)? lLED_ON(LED3): lLED_OFF(LED3); // warning indicator

	watchdog_update();

	report_pending_leaks(); // leak alarms raised by the interrupt

	if(com_count){
		com_count--;
//		if(status)
			sendMsgToPC((uint8_t*)&vrLiveBuffer[0], 4, 15);
	}
}
//***************************************************************************/

/***********************************************************************/
int32_t lLED_ON(int32_t num)
{
	return set_LED(num, 1);
}
/***********************************************************************/
int32_t lLED_OFF(int32_t num)
{
	return set_LED(num, 0);
}
/***********************************************************************/
void set_error(enum ERROR_ID err)
{
	// changed by tasks and by the leak interrupt; the FROM_ISR macros are safe in both
	uint32_t mask = taskENTER_CRITICAL_FROM_ISR();
	gbl_error |= err;
	taskEXIT_CRITICAL_FROM_ISR(mask);
}

uint32_t get_error()
{
	return gbl_error;
}

void set_worning(enum WORNING_ID worn)
{
	gbl_worning |= worn;
}

uint32_t get_worning()
{
	return gbl_worning;
}

void clear_error(enum ERROR_ID err)
{
	uint32_t mask = taskENTER_CRITICAL_FROM_ISR();
	gbl_error &= ~err;
	taskEXIT_CRITICAL_FROM_ISR(mask);
}

void clear_worning(enum WORNING_ID worn)
{
	gbl_worning &= ~worn;
}
/***********************************************************************/
