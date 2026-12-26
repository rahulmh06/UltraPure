#include "../UltraPureWater/ultraPureWaterControl.h"
#include "../UltraPureWater/SM_ultraPureWater.h"

#include "StateMachine.h"
#include "fb_allocator.h"
#include "utility.h"
#include "uart.h"
#include "input.h"
#include "output_controller.h"
#include "status_indicator.h"

#include "FreeRTOS.h"
#include "task.h"

void vTaskType1Control(void *pvType1Paramaters);
//
//uint8_t vrt2StatusBuffer[]={'2', '{', '0', '1', '|', '0', '0', '0', '0', '0', '|'};
//// 2 digit id, '|', 5 digit progress time, '|'
//
uint8_t t1_eventId_=0, t1_SM_running_=0,is_type_1_enabled_='0',is_serculation_enabled_='0',is_toc_enabled_='0';


//***********************************************************************
// configure output
//***********************************************************************
void configure_type1_output(uint8_t fnId, int DOId)
{
	if(DOId > MAX_DO)
		DOId = MAX_DO; // invalid id

	switch(fnId){
	case'A':
		UltraPureWaterControlObj.TankPumpID = DOId;
		break;
	case'B':
		UltraPureWaterControlObj.FeedwaterValveID = DOId;
		break;
	case'C':
		UltraPureWaterControlObj.UltraPurePumpID = DOId;
		break;
	case 'D':
		UltraPureWaterControlObj.UVLightID = DOId;
		break;
	case 'E':
		UltraPureWaterControlObj.RinsingValveID = DOId;
		break;
	case 'F':
		UltraPureWaterControlObj.productValveID = DOId;
		break;
	default:
		break;
	}
}

//***********************************************************************
// configure input
//***********************************************************************
void configure_type1_input(uint8_t fnId, int DIId)
{
	//	if(DIId > MAXINPUTS)
	//		DIId = MAXINPUTS; // invalid id
	//
	//	switch(fnId){
	//	case'!':
	//		PureWaterControlObj.FeedWaterPressureSensorID = DIId;
	//		break;
	//	default:
	//		break;
	//	}
}

//***********************************************************************
// configure timing
//***********************************************************************
void configure_type1_timing(uint8_t fnId, int value)
{
	if(value >= 999999) return;

	switch(fnId){
	case'a':
		UltraPureWaterControlObj.dispenceCount = value;
		break;
	case'b':
		UltraPureWaterControlObj.ReserculationRunTime = value;
		break;
	case'c':
		UltraPureWaterControlObj.ReserculationPauseTime = value;
		break;
	case'd':
		UltraPureWaterControlObj.RinsingOnTime = value;
		break;
	}
}

//***********************************************************************
// collect external events
//***********************************************************************
void ultra_pureWater_event(uint8_t eventId)
{
	t1_eventId_ = eventId;
}

//***********************************************************************
// type 1 system enable/disable
//***********************************************************************
void ultra_pureWater_enable(uint8_t func, uint8_t en)
{
	switch(func){
	case '1':
		is_type_1_enabled_ = en;
		break;
	case '2':
		is_serculation_enabled_ = en;
		break;
	case '3':
		is_toc_enabled_ = en;
		break;
	}
}
//***********************************************************************
// status update to pc
//***********************************************************************
void vUpdateType_1_StatusCallback()
{
	if(is_type_1_enabled_ != '0'){
		//	int ptr =2;
		//
		//	if(stat_t2.current_state > 99) stat_t2.current_state = 99;
		//	ptr += intToStr((int)(stat_t2.current_state),(char*)&vrt2StatusBuffer[ptr], 0);
		//	vrt2StatusBuffer[ptr++] ='|';
		//	ptr += intToStr((int)(stat_t2.progressTime),(char*)&vrt2StatusBuffer[ptr], 0);
		//	vrt2StatusBuffer[ptr++] ='|';
		//	sendMsgToPC((uint8_t*)&vrt2StatusBuffer[0], ptr, 15);
	}
}

//***********************************************************************
// ultra Pure water system controller
//***********************************************************************
void vTaskType1Control(void *pvType1Paramaters)
{
	// place state machine to ideal mode.
	t1_eventId_ = '0'; // execute stop event once


	while(1){

		if(is_type_1_enabled_ !='0'){
			//		//check for wait state
			//		if (CFG_IsPollActive()){
			//			SM_Event(PureWaterSM, CFG_Poll, NULL);
			//		}
			//
			//		// monitor running errors----------------
			//		if(SM_running_){
			//			if(stat_t2.check_pressure == TRUE){
			//				if(!lSENSOR_Read(PureWaterControlObj.FeedWaterPressureSensorID)){ // pressure sensor error
			//					SM_running_ = 0;
			//					SM_Event(PureWaterSM, CFG_Cancel, NULL);
			//					// report pressure error to pc
			//					sendMsgToPC((uint8_t*)"AP01", 4, 15);
			//				}
			//			}
			//
			//			if(get_error()){
			//				SM_running_ = 0;
			//				SM_Event(PureWaterSM, CFG_Cancel, NULL);
			//			}
			//		}
			//
			//		// check external events---------------------
			//		RUN_MODE *mode;
			//
			//		switch(eventId_){
			//		case '0':
			//			mode = SM_XAlloc(sizeof(RUN_MODE));
			//			*mode = STOP;
			//			SM_running_ = 0;
			//			SM_Event(PureWaterSM, CFG_Cancel, mode);
			//			break;
			//		case'1':
			//			mode = SM_XAlloc(sizeof(RUN_MODE));
			//			*mode = PRODUCTION;
			//			SM_running_ = 1;
			//			SM_Event(PureWaterSM, CFG_Start, mode);
			//			break;
			//		}
			//		eventId_ = '-';
			//
		}
		//refresh rate control--------------------------
		vTaskDelay(TYPE_1_REFRESH_DELAY/portTICK_PERIOD_MS);

	}
}

//***********************************************************************
// initialize type 1 ultra Pure water system
//***********************************************************************
void initialize_type1_system()
{
	//		init_PureWaterSM();

	//Create the type1 control task
	if(xTaskCreate(vTaskType1Control,(const char *)"T1",(100),NULL,1,NULL) == errCOULD_NOT_ALLOCATE_REQUIRED_MEMORY){
		//TASKNOTCREATED;
		//		return pdFALSE;
	}

	//	return pdTRUE;
}

//***********************************************************************





