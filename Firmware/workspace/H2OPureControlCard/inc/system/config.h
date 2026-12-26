/*****************************************************************************
*Module name                     :   config.h

*Module ID                       :

*Purpose of the module           :  Header file for config.c 

*Author/s                        :   Rahul Mhatre

*Date written                    :   14/04/2017

*Modification History
    >   Revision                :
    >   Purpose of Modification :
    >   Modification details    :
    >   Modified date           :
    >   Modified by             :

*****************************************************************************/
#ifndef __CONFIG_h__
#define __CONFIG_h__

#include "freeRTOS.h"
#include "timers.h"
//#include "semphr.h"
//#include "queue.h"


/**Stack Size for all Task Except Configuration Task**/
#define STACKSIZE 100
#define STACKSIZE_MAX 150

// timers-------------------------
#define NUM_TIMERS 7
/** INITIALIZE TIMER for status indication  **/
#define STATUS_INDICATOR 0
#define FLOW_MANAGER 1
#define TIME_KEEPER 2
#define LEVEL_MANAGER 3
#define UV_FB_MONITOR 4
#define TYPE_2_STATE_UPDATE 5
#define TYPE_1_STATE_UPDATE 6

//#define KICK_WATCHDOG 4

/* An array to hold handles to the created timers. */
extern xTimerHandle xTimers[NUM_TIMERS];
// timers-------------------------


/** Max Count for Counting Semaphore*/
#define MAXCOUNT 5
/**Initial Count for Counting Semaphore*/
#define INITIALCOUNT 0

/***************************************************************************/
void vConfigInit(void);

#endif
