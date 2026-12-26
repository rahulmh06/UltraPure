/*****************************************************************************

 *   Name of project                     :   WaterPurifier Controller board
 *   Project Author/s                    :   Rahul Mhatre
 *   Date Written                        :   04/14/2017
 *   Modification History:
        >   Revision                    :
        >   Purpose of Modification     :
        >   Modification details        :
        >   Modified date               :
        >   Modified by                 :
 *****************************************************************************/
//Header files to be included

#include "H2OPureControlCard.h"
#include <cr_section_macros.h>

#include "FreeRTOS.h"
#include "task.h"

#include "config.h"

/***************************************************************************/
/*  main                                                                   */
/***************************************************************************/

/***************************************************************************
 *Function name                  :   vInitialise

 *Function ID                    :

 *Purpose of the module          :   This is the Initialization Function. Here
                                    1. LED + software timer
																		gets initialized

 *Author/s                       :   Rahul Mhatre

 *Date written                   :   14/04/2017






// *Global Variables Referred      :   rgpuiIndicatorLED[]
// *Global Variables Modified      :   (a)rgpuiIndicatorLED[] -> address of all the
//                                       indicator LEds on embed assigned to it
//                                    (b)rgpuiIndicatorLED[3] is SET ->indicating
//                                       WakeOff
// *Functions called               :   (a) SystemInit() -> SystemCoreClockUpdate
//                                    (b) uiUARTInit() -> UART Initialization
//                                    (c) vConfigInit() -> Initialization of config module
//                                    (d) vFaultInit() -> Exception Handling initialization
//                                    (e) NVIC_EnableIRQ() -> Enable External Interrupts

 *Arguments                      :   void

 *Return Values                  :   void

 *Modification History
    >   Revision                :
    >   Purpose of Modification :
    >   Modification details    :
    >   Modified date           :
    >   Modified by             :

 ***************************************************************************/
void vInitialise(void)
{
	SystemCoreClockUpdate();			// initialize system clock.
	vConfigInit();						// configure system.
}

/***************************************************************************
 *Function name                  :   main

 *Function ID                    :

 *Purpose of the module          :   This is point of start for the project.
                                    Here the scheduler is started. If no problem
                                    is encountered, then control never gets out
                                    of this function.

 *Author/s                       :   Rahul Mhatre

 *Date written                   :   04/14/2017

 *Global Variables Referred      :   NONE

 *Global Variables Modified      :   NONE

 *Functions called               :   (a) vInitialise -> Initialization function
                                    (b) vTaskStartScheduler -> Starts the scheduler

 *Arguments                      :   void

 *Return Values                  :   int

 *Modification History
    >   Revision                :
    >   Purpose of Modification :
    >   Modification details    :
    >   Modified date           :
    >   Modified by             :

 ***************************************************************************/
int main (void)
{
	vInitialise();
	vTaskStartScheduler();
	return(0);
}
/***************************************************************************/

