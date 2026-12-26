#include "PureWaterControl.h"
#include "SM_PureWater.h"

#include "StateMachine.h"
#include "fb_allocator.h"
#include "utility.h"
#include "uart.h"
#include "input.h"
#include "output_controller.h"
#include "status_indicator.h"
#include "command_interface.h"

#include "FreeRTOS.h"
#include "task.h"


//void vTaskType2Control(void *pvType2Paramaters);

uint8_t vrt2StatusBuffer[]={'2', '{', '0', '1', '|', '0', '0', '0', '0', '0', '|'};
// 2 digit id, '|', 5 digit progress time, '|'

volatile uint8_t eventId_=0, is_type_2_enabled_='0'; // shared with command task
uint8_t SM_running_=0;



//***********************************************************************
// configure output
//***********************************************************************
void configure_type2_output(uint8_t fnId, int DOId)
{
	if(DOId > MAX_DO)
		DOId = MAX_DO; // invalid id

	switch(fnId){
	case'A':
		PureWaterControlObj.FeedWaterPressurePumpID = DOId;
		break;
	case'B':
		PureWaterControlObj.FeedwaterValveID = DOId;
		break;
	case'C':
		PureWaterControlObj.RO_PumpID = DOId;
		break;
	case 'D':
		PureWaterControlObj.RinsingValveID = DOId;
		break;
	case 'E':
		PureWaterControlObj.DiversionValveID = DOId;
		break;
	case 'F':
		PureWaterControlObj.PermeateValveID = DOId;
		break;
	case 'G':
		PureWaterControlObj.EDIValveID = DOId;
		break;
	default:
		break;
	}
}

//***********************************************************************
// configure input
//***********************************************************************
void configure_type2_input(uint8_t fnId, int DIId)
{
	if(DIId > MAXINPUTS)
		DIId = MAXINPUTS; // invalid id

	switch(fnId){
	case'!':
		PureWaterControlObj.FeedWaterPressureSensorID = DIId;
		break;
	default:
		break;
	}
}

//***********************************************************************
// configure timing
//***********************************************************************
void configure_type2_timing(uint8_t fnId, int value)
{
	if(value >= 999999) return;

	switch(fnId){
	case'a':
		PureWaterControlObj.rinsingValveOnTime = value;
		break;
	case'b':
		PureWaterControlObj.diverValveOnTime = value;
		break;
	case'c':
		PureWaterControlObj.diverValveOffTime = value;
		break;
	case'd':
		PureWaterControlObj.pressureBuildTime = value;
		break;
	default:
		break;
	}
}

//***********************************************************************
// collect external events
//***********************************************************************
void pureWater_event(uint8_t eventId)
{
	// while disabled accept only stop, so a start can't run later on enable
	if((is_type_2_enabled_ == '0') && (eventId != '0')) return;

	eventId_ = eventId;
}

//***********************************************************************
// type 2 system enable/disable
//***********************************************************************
void pureWater_enable(uint8_t en)
{
	is_type_2_enabled_ = en;

	if(en == '0')
		eventId_ = '0'; // stop, so that all outputs are switched off
}

//***********************************************************************
// status update to pc
//***********************************************************************
void vUpdateType_2_StatusCallback()
{
	int ptr =2;

	if(is_type_2_enabled_ != '0'){
		if(stat_t2.current_state > 99) stat_t2.current_state = 99;
		ptr += intToStr((int)(stat_t2.current_state),(char*)&vrt2StatusBuffer[ptr], 0);
		vrt2StatusBuffer[ptr++] ='|';
		ptr += intToStr((int)(stat_t2.progressTime),(char*)&vrt2StatusBuffer[ptr], 0);
		vrt2StatusBuffer[ptr++] ='|';
		sendMsgToPC((uint8_t*)&vrt2StatusBuffer[0], ptr, 15);
	}
}

//***********************************************************************
// Pure water system controller
//***********************************************************************
void vTaskType2Control(void *pvType2Paramaters)
{
	// place state machine to ideal mode.
	eventId_ = '0'; // execute stop event once


	while(1){

		// execute only if type 2 is enabled, or to complete a pending stop
		if((is_type_2_enabled_ != '0') || (eventId_ == '0'))
		{
			//check for wait state
			if (CFG_IsPollActive()){
				SM_Event(PureWaterSM, CFG_Poll, NULL);
			}

			// monitor running errors----------------
			if(SM_running_){
				if(stat_t2.check_pressure == TRUE){
					if(!lSENSOR_Read(PureWaterControlObj.FeedWaterPressureSensorID)){ // pressure sensor error
						SM_running_ = 0;
						SM_Event(PureWaterSM, CFG_Cancel, NULL);
						// report pressure error to pc
						sendMsgToPC((uint8_t*)"AP01", 4, 15);
					}
				}

				if(get_error() || is_pc_link_lost()){
					SM_running_ = 0;
					SM_Event(PureWaterSM, CFG_Cancel, NULL);
				}
			}

			// check external events---------------------
			RUN_MODE *mode;
			uint8_t event;

			// take the event and clear it in one step, so that a stop
			// received while handling this one is not lost
			taskENTER_CRITICAL();
			event = eventId_;
			eventId_ = '-';
			taskEXIT_CRITICAL();

			switch(event){
			case '0':
				mode = SM_XAlloc(sizeof(RUN_MODE));
				*mode = STOP;
				SM_running_ = 0;
				SM_Event(PureWaterSM, CFG_Cancel, mode);
				break;
			case'1':
				mode = SM_XAlloc(sizeof(RUN_MODE));
				*mode = PRODUCTION;
				SM_running_ = 1;
				SM_Event(PureWaterSM, CFG_Start, mode);
				break;
			}
		}

		//refresh rate control--------------------------
		vTaskDelay(TYPE_2_REFRESH_DELAY/portTICK_PERIOD_MS);

	}
}

//***********************************************************************
// initialize type 2 Pure water system
//***********************************************************************
void initialize_type2_system()
{
	init_PureWaterSM();

	//Create the type2 control task
	if(xTaskCreate(vTaskType2Control,(const char *)"T2",(100),NULL,1,NULL) == errCOULD_NOT_ALLOCATE_REQUIRED_MEMORY){
		//TASKNOTCREATED;
		//		return pdFALSE;
	}

	//	return pdTRUE;
}

//***********************************************************************





