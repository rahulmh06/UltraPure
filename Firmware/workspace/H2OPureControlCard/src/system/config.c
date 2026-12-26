/*****************************************************************************
 *Module name                     :   config.c

 *Module ID                       :

 *Purpose of the module           :

 *Author/s                        :   Rahul Mhatre

 *Date written                    :   14/04/2017

 *Modification History
    >   Revision                :
    >   Purpose of Modification :
    >   Modification details    :
    >   Modified date           :
    >   Modified by             :
 *****************************************************************************/
//Header files to be included

#include "Flow.h"
#include "stdint.h"
#include "config.h"

#include "FreeRTOSConfig.h"

#include "status_indicator.h"
#include "command_interface.h"

#include "timeKeeper.h"
#include "level.h"
//#include "signature.h"

#include "output.h"
#include "uart.h"
#include "ssp.h"
#include "pwm.h"
#include "i2c.h"

//#include "leak.h"
#include "uvLight.h"
#include "flow.h"
#include "Pressure.h"

#include "MCZ33996.h"
#include "ADS1118.h"


#include "input.h"
#include "conductivity.h"
#include "PureWaterControl.h"
#include "UltraPureWater/ultraPureWaterControl.h"

#include "SM_PureWater.h"
#include "UltraPureWater/SM_ultraPureWater.h"

#include "output_controller.h"
#include "watchdog.h"


xTimerHandle xTimers[NUM_TIMERS] = {NULL, NULL, NULL, NULL, NULL};

///********************************************************************************/
void initialize_command_initrface()
{
	portBASE_TYPE state;

	// Queue for Receiving UART serial data
	xQueueUARTRxBuffer = xQueueCreate(RX_BUFSIZE,sizeof(char));
	if(xQueueUARTRxBuffer == NULL)
	{
		// QUENOTCREATED;
	}

	// Queue for Sending SDIO message to PC
	xQueueUARTTxBuffer = xQueueCreate(TX_BUFSIZE, sizeof(uint8_t));
	if(xQueueUARTTxBuffer == NULL)
	{
		//QUENOTCREATED;
	}

	//	xQueueUARTTxBuffer2 = xQueueCreate(TX_BUFSIZE, sizeof(short));
	//	if(xQueueUARTTxBuffer2 == NULL)
	//	{
	//		//QUENOTCREATED;
	//	}

	// create mutex for Tx serial data
	xMutexTxUART = xSemaphoreCreateMutex();
	if(xMutexTxUART == NULL)
	{
		//SMPHRNOTCREATED;
	}

	// create counting semaphore for UART
	xSemaphoreRxUART = xSemaphoreCreateCounting(MAXCOUNT,INITIALCOUNT);
	if(xSemaphoreRxUART == NULL)
	{
		// SMPHRNOTCREATED;
	}
	else
	{
		//Create the configuration task//STACKSIZE
		state = xTaskCreate(vTaskCmdInterface, "CMD", STACKSIZE, NULL, CMD_INTERFACE_PRIORITY, NULL);
		if(state == errCOULD_NOT_ALLOCATE_REQUIRED_MEMORY)
		{
			//TASKNOTCREATED;
		}
	}

	//{9600,14400,19200,28800,38400,57600,115200}
	UARTInit(0, 19200, 8, UART_NO_PARITY);

	//sendMsgToPC((uint8_t*)"test", 4, 100);

}

///********************************************************************************/
void initialize_uv_feedback_monitor(void)
{
	// Task for status indication----------------
	xTimers[UV_FB_MONITOR] = xTimerCreate( ( const char * ) "",/* STATUS -> A text name, purely to help debugging. */
			uvFeedbackMONITOR_TIMER_PERIOD_MS, /* The timer period */
			pdTRUE, /* This is a periodic timer, so xAutoReload is set to pdTRUE. */
			( void * ) UV_FB_MONITOR, /* the timer id */
			vMonitorUVFeedbackCallback /* The callback function that monitors uv feedback. */
	);

	if(xTimers[UV_FB_MONITOR] == NULL) {
		//TIMERNOTCREATED;
		lLED_ON(LED6);
		return;
	} else {
		xTimerStart(xTimers[UV_FB_MONITOR], 0 );
	}
}

void initialize_status_indicator(void)
{
	// Task for status indication----------------
	xTimers[STATUS_INDICATOR] = xTimerCreate( ( const char * ) "",/* STATUS -> A text name, purely to help debugging. */
			statusIndicatorERROR_TIMER_PERIOD_MS, /* The timer period */
			pdTRUE, /* This is a periodic timer, so xAutoReload is set to pdTRUE. */
			( void * ) STATUS_INDICATOR, /* the timer id */
			vUpdateStatusCallback /* The callback function that switches the LED . */
	);

	if(xTimers[STATUS_INDICATOR] == NULL) {
		//TIMERNOTCREATED;
		lLED_ON(LED6);
		return;
	} else {
		xTimerStart(xTimers[STATUS_INDICATOR], 0 );
	}
}

void initialize_type2_indicator(void)
{
	// Task for status indication----------------
	xTimers[TYPE_2_STATE_UPDATE] = xTimerCreate( ( const char * ) "",/* STATUS -> A text name, purely to help debugging. */
			type_2_IndicatorTIMER_PERIOD_MS, /* The timer period */
			pdTRUE, /* This is a periodic timer, so xAutoReload is set to pdTRUE. */
			( void * ) TYPE_2_STATE_UPDATE, /* the timer id */
			vUpdateType_2_StatusCallback /* The callback function that update status to pc. */
	);

	if(xTimers[TYPE_2_STATE_UPDATE] == NULL) {
		//TIMERNOTCREATED;
		lLED_ON(LED6);
		return;
	} else {
		xTimerStart(xTimers[TYPE_2_STATE_UPDATE], 0 );
	}
}

void initialize_type1_indicator(void)
{
	// Task for status indication----------------
	xTimers[TYPE_1_STATE_UPDATE] = xTimerCreate( ( const char * ) "",/* STATUS -> A text name, purely to help debugging. */
			type_1_IndicatorTIMER_PERIOD_MS, /* The timer period */
			pdTRUE, /* This is a periodic timer, so xAutoReload is set to pdTRUE. */
			( void * ) TYPE_1_STATE_UPDATE, /* the timer id */
			vUpdateType_1_StatusCallback /* The callback function that update status to pc. */
	);

	if(xTimers[TYPE_1_STATE_UPDATE] == NULL) {
		//TIMERNOTCREATED;
		lLED_ON(LED6);
		return;
	} else {
		xTimerStart(xTimers[TYPE_1_STATE_UPDATE], 0 );
	}
}

void initialize_timeKeeper(void)
{
	// create task for time keeper----------------
	xTimers[TIME_KEEPER] = xTimerCreate( ( const char * ) "",/* STATUS -> A text name, purely to help debugging. */
			TIMER_TICK_PERIOD_MS, /* The timer period */
			pdTRUE, /* This is a periodic timer, so xAutoReload is set to pdTRUE. */
			( void * ) TIME_KEEPER, /* the timer id */
			vUpdateTickCallback /* The callback function that switches the LED . */
	);

	if(xTimers[STATUS_INDICATOR] == NULL) {
		//TIMERNOTCREATED;
		lLED_ON(LED6);
		return;
	} else {
		xTimerStart(xTimers[STATUS_INDICATOR], 0 );
	}
}

void initialize_level_measurement(void)
{
	// level measurement task------------------------
	//	read_data(APPLICATION_LEVEL_STATUS , &dummyRead);
	//	dummyRead=1; //for test remove
	//	if(dummyRead == LEVEL_APPLICATION_ENABLE){
	init_level();
	xTimers[LEVEL_MANAGER] = xTimerCreate(( const char * ) "LvlMgr",	/* A text name, purely to help debugging. */
			level_check_DONE_TIMER_PERIOD_MS, /* The timer period */
			pdTRUE, /* This is a periodic timer, so xAutoReload is set to pdTRUE. */
			( void * ) LEVEL_MANAGER, /* the timer id */
			vSwitchLevelCallback /* The callback function that switches the LED . */
	);

	if(xTimers[LEVEL_MANAGER] == NULL) {
		//TIMERNOTCREATED;
	} else {
		xTimerStart(xTimers[LEVEL_MANAGER], 0 );
	}
	//}

}

void initialize_flow_measurement()
{
	// flow measuremnt task------------------------
	//read_data(APPLICATION_FLOW_STATUS , &dummyRead);
	//dummyRead=1; //for test remove
	ulflow_initialise();
	//	if(dummyRead == LEAK_APPLICATION_ENABLE){
	xTimers[FLOW_MANAGER] = xTimerCreate(( const char * ) "FlowMgr", /* A text name, purely to help debugging. */
			flow_check_DONE_TIMER_PERIOD_MS,/* The timer period */
			pdTRUE,/* This is a periodic timer, so xAutoReload is set to pdTRUE. */
			( void * ) FLOW_MANAGER, /* the timer id */
			vSwitchFlowCallback /* The callback function . */
	);

	if(xTimers[FLOW_MANAGER] == NULL) {
		//TIMERNOTCREATED;
	} else {
		xTimerStart(xTimers[FLOW_MANAGER], 0 );
	}


}

/****************************************************/
//	Out_AD1118_Initialise();
//	release_AD1118();
//
//	state = xTaskCreate( vADS1118_scanTask, (const char *)"", configMINIMAL_STACK_SIZE, NULL, tskIDLE_PRIORITY, NULL ); //MODBUS
//	if(state == errCOULD_NOT_ALLOCATE_REQUIRED_MEMORY){
//		//TASKNOTCREATED;
//		set_error(CONFIGURATION_ERROR);
//		return;
//	}
//
/****************************************************/

void initialize_periferals(void)
{
	/****************************************************/
	SSP_Init();
	Out_MCZ33996_Initialise();	// initialize output
	reset_MCZ33996();
	/****************************************************/
	Out_L7987L_Initialise(); // enable pins
	initPWM();
	/****************************************************/
	//	Out_UV2_UV3_Initialise();
	/****************************************************/
	//	initialize_uv_feedback_monitor();
	/****************************************************/
	i2c1_init(MODE_100kbps, 3); //level meter
	initialize_level_measurement();
	/****************************************************/
	init_pressure();
	/****************************************************/
}


//********************************************************************************/

//********************************************************************************/
//*Initialization function where in the semaphores are created along with tasks.
//This function is called by vInitialise function in main.*/
void vConfigInit( void )
{
	/****************************************************/
	Out_status_LED_Initialise();
	/****************************************************/
	initialize_status_indicator();
	/****************************************************/
	init_input();
	/****************************************************/
	initialize_command_initrface();
	//	/****************************************************/
	//	// leak detector initialized
	//	// on input initialse + command initilise
	//	/****************************************************/
	//	//	initialize_timeKeeper();
	//	/****************************************************/
	initialize_periferals();
	//	/****************************************************/
	ulconductivity_initialise();
	//	/****************************************************/
	//	//	if(validate_signature()){// check for digital signature.
	//	//return;
	//	//	}
	//	/****************************************************/

	/****************************************************/
	/****************************************************/
	//	/****************************************************/
	initialize_flow_measurement();
	// flow indicator?
	//	/****************************************************/
	initialize_type2_system();
	initialize_type2_indicator();
	//	/****************************************************/
	//
	//	/****************************************************/
	//	initialize_type1_system();
	//	initialize_type1_indicator();
	//	//	///****************************************************/

	init_watchdog(); // last, it starts counting at once

	return;
}
//	set_error(DUMMY_ERROR);
//	set_worning(DUMMY_WORNING);


//	for(int i=0;i<500;i++){
//		lAO_enable(VARIABLE_SPEED_OUT_1);
//		lSET_VEROABLE_OUT_SPEED(VARIABLE_SPEED_OUT_1,i);
//		lAO_enable(VARIABLE_SPEED_OUT_2);
//		lSET_VEROABLE_OUT_SPEED(VARIABLE_SPEED_OUT_2,i);
//		lAO_enable(VARIABLE_SPEED_OUT_3);
//		lSET_VEROABLE_OUT_SPEED(VARIABLE_SPEED_OUT_3,i);
//		lAO_enable(VARIABLE_SPEED_OUT_4);
//		lSET_VEROABLE_OUT_SPEED(VARIABLE_SPEED_OUT_4,i);
//	}

//// init uart 0----------------

//		// Queue for Sending SDIO message to PC
////		xQueueUARTTxBuffer = xQueueCreate(TX_BUFSIZE, sizeof(char));
////		if(xQueueUARTTxBuffer == NULL){
////			//QUENOTCREATED;
////			gbl_error = UART0_ERROR;
////			return;
////		}

////		xMutexUARTTxQueue = xSemaphoreCreateMutex();
//		
//		// create mutex for Tx serial data
//    //create counting semaphore for UART
////    xSemaphoreTxForUART = xSemaphoreCreateCounting(MAXCOUNT,INITIALCOUNT);
////    if(xSemaphoreTxForUART == NULL){
////        //SMPHRNOTCREATED;
////			gbl_error = UART0_ERROR;
////			return;
////    }else{
////			// create task for sending data or response to PC
////			state = xTaskCreate(vTaskSendMsgToPC,(const char *)"TxString",STACKSIZE,NULL,2,NULL);
////			if(state == errCOULD_NOT_ALLOCATE_REQUIRED_MEMORY){
////					//TASKNOTCREATED;
////				gbl_error = UART0_ERROR;
////				return;
//			//}
////		}

//		
//		
//		
//	
//		
//		//Create the PC commans handler
//		state = xTaskCreate(vTaskPcCommandHandler,(const char *)"PcHandle",(STACKSIZE),NULL,6,NULL);
//		if(state == errCOULD_NOT_ALLOCATE_REQUIRED_MEMORY){
//			//TASKNOTCREATED;
//			gbl_error = UART0_ERROR;
//			return;
//		}
//		
//		if(UARTInit(0, 19200)==pdFAIL){				// INIT uart 0	
//			return;
//		}
//		
//		xTimers[KICK_WATCHDOG]= xTimerCreate( (const char *)"WdgTmr", KICK_WATCHDOG_TOUT, 
//    					pdTRUE,(void *) KICK_WATCHDOG, vTimerCallBack_KickWatchdog);

//    if(xTimers[KICK_WATCHDOG] == NULL)
//    {
//    	//TIMERNOTCREATED;
//    }
//    else
//    {
//    	xTimerStart(xTimers[KICK_WATCHDOG], 0 );
//    }
//			
//		
//		return;
///****************************************************/
//// initialize i2c to read eeprom parameters
//		i2c0_init(MODE_100kbps, 3);		
///****************************************************/		
///****************************************************//****************************************************/
//// cunfigure system hear after
///****************************************************//****************************************************/
//		

//	
////	
////	state = xTaskCreate(vTaskType1Control,(const char *)"Type1",(STACKSIZE),NULL,2,NULL);
////	if(state == errCOULD_NOT_ALLOCATE_REQUIRED_MEMORY){
////		//TASKNOTCREATED;
////		gbl_error = TYPE1_ERROR;
////		return;
////	}
//	
///****************************************************/
//// uv monitor task-----------------------
////	read_data(APPLICATION_LEVEL_STATUS , &dummyRead);
////	dummyRead=1; //for test remove	
//	//send sensor input as parameter
//	state = xTaskCreate(vTaskUVMonitor,(const char *)"UVfb",(STACKSIZE),NULL,1,NULL);
//	if(state == errCOULD_NOT_ALLOCATE_REQUIRED_MEMORY){
//		//TASKNOTCREATED;
//		return;
//	}
///****************************************************/
//// power monitor task--------------------
////	read_data(APPLICATION_LEVEL_STATUS , &dummyRead);
////	dummyRead=1; //for test remove
//	//send sensor input as parameter
////	state = xTaskCreate(vTaskPowerMonitor,(const char *)"PVMon",(STACKSIZE),NULL,1,NULL);
////	if(state == errCOULD_NOT_ALLOCATE_REQUIRED_MEMORY){
////		//TASKNOTCREATED;
////		return;
////	}
///****************************************************/
//// level measuremnt task------------------------		
//	read_data(APPLICATION_LEVEL_STATUS , &dummyRead);
//	dummyRead=1; //for test remove
//	if(dummyRead == LEVEL_APPLICATION_ENABLE){
//		init_level();
//		xTimers[LEVEL_MANAGER] = xTimerCreate(( const char * ) "LvlMgr",	/* A text name, purely to help debugging. */                                            
//                                            level_check_DONE_TIMER_PERIOD_MS, /* The timer period */                                            
//                                            pdTRUE, /* This is a periodic timer, so xAutoReload is set to pdTRUE. */                                            
//                                            ( void * ) LEVEL_MANAGER, /* the timer id */                                            
//                                            vSwitchLevelCallback /* The callback function that switches the LED . */
//                                        );
//																						
//    if(xTimers[LEVEL_MANAGER] == NULL) {
//    	//TIMERNOTCREATED;
//    } else {
//			xTimerStart(xTimers[LEVEL_MANAGER], 0 );
//		}
//	}
///****************************************************/
//// leack measuremnt task------------------------		
//	read_data(APPLICATION_LEAK_STATUS , &dummyRead);
//	dummyRead=1; //for test remove
//	if(dummyRead == LEAK_APPLICATION_ENABLE){
//		init_leak();
//		xTimers[LEAK_MANAGER] = xTimerCreate(( const char * ) "LeakMgr",	/* A text name, purely to help debugging. */                                            
//                                            leak_check_DONE_TIMER_PERIOD_MS, /* The timer period */                                            
//                                            pdTRUE, /* This is a periodic timer, so xAutoReload is set to pdTRUE. */                                            
//                                            ( void * ) LEAK_MANAGER, /* the timer id */                                            
//                                            vSwitchLeakCallback /* The callback function */
//                                        );
//																						
//    if(xTimers[LEAK_MANAGER] == NULL) {
//    	//TIMERNOTCREATED;
//    } else {
//			xTimerStart(xTimers[LEAK_MANAGER], 0 );
//		}
//	}
///****************************************************/	
//// flow measuremnt task------------------------		
//	read_data(APPLICATION_FLOW_STATUS , &dummyRead);
//	dummyRead=1; //for test remove
//	if(dummyRead == LEAK_APPLICATION_ENABLE){
//    xTimers[FLOW_MANAGER] = xTimerCreate(( const char * ) "FlowMgr", /* A text name, purely to help debugging. */
//                                            flow_check_DONE_TIMER_PERIOD_MS,/* The timer period */
//                                            pdTRUE,/* This is a periodic timer, so xAutoReload is set to pdTRUE. */
//                                            ( void * ) FLOW_MANAGER, /* the timer id */
//                                            vSwitchFlowCallback /* The callback function . */
//                                        );
//																						
//    if(xTimers[FLOW_MANAGER] == NULL) {
//    	//TIMERNOTCREATED;
//    } else {
//			xTimerStart(xTimers[FLOW_MANAGER], 0 );
//		}
//	}
///****************************************************/	
//// conductivity------------------------		
//	ulconductivity_initialise();

//}
/********************************************************************************/
//Create the semaphore for the hardware interrupt
//		vSemaphoreCreateBinary(xSemaphoreFromInterruptFalling[SENSOR1]);
//		if(xSemaphoreFromInterruptFalling[SENSOR1] == NULL){
//			//SMPHRNOTCREATED;
//		}
//		vSemaphoreCreateBinary(xSemaphoreFromInterruptFalling[SENSOR2]);
//		if(xSemaphoreFromInterruptFalling[SENSOR2] == NULL){
//			//SMPHRNOTCREATED;
//		}

//		vSemaphoreCreateBinary(xSemaphoreFromInterruptFalling[SENSOR3]);
//		if(xSemaphoreFromInterruptFalling[SENSOR3] == NULL){
//			//SMPHRNOTCREATED;
//		}

//		vSemaphoreCreateBinary(xSemaphoreFromInterruptFalling[SENSOR4]);
//		if(xSemaphoreFromInterruptFalling[SENSOR4] == NULL){
//			//SMPHRNOTCREATED;
//		}

//		vSemaphoreCreateBinary(xSemaphoreFromInterruptFalling[SENSOR5]);
//		if(xSemaphoreFromInterruptFalling[SENSOR5] == NULL){
//			//SMPHRNOTCREATED;
//		}

//		vSemaphoreCreateBinary(xSemaphoreFromInterruptFalling[SENSOR6]);
//		if(xSemaphoreFromInterruptFalling[SENSOR6] == NULL){
//			//SMPHRNOTCREATED;
//		}
