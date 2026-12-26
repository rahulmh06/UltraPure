#include "PureWaterControl.h"
#include "SM_PureWater.h"
#include "StateMachine.h"

#include "fb_allocator.h"
#include "utility.h"
#include "uart.h"
#include "input.h"
#include "output_controller.h"
#include "status_indicator.h"
#include "level.h"
#include "Flow.h"
#include "Pressure.h"
#include "watchdog.h"

#include "FreeRTOS.h"
#include "task.h"

#define STOP_PRODUCTION	'0'
#define START_PRODUCTION '1'
#define STOP_RINSING	 '2'
#define START_RINSING	 '3'
#define STOP_SERV_RUN	 '4'
#define START_SERV_RUN	 '5'
//6,7,
#define WAIT_RESTART_PRODUCTION '8'
#define NO_ACTION '-'

#define DISABLED '0'
#define ENABLED '1'

uint8_t vrt2StatusBuffer[]={'2', '{', '0', '0', '|', '0', '0', '|', '0', '0', '0', '|'};
//       2 id, '|', 2 err,    '|' 3 progress time, '|'

volatile uint8_t eventId_=STOP_PRODUCTION, is_type_2_enabled_=DISABLED; // shared with command task
uint8_t SM_running_=0;
uint8_t  recerculationPumpRunning=0, recerculationValveState=0, is_recirculation_enabled_=DISABLED;
unsigned int recirculationValveONTime=0, recirculationValveOFFTime=0;


void vUpdateRecerculationStatus(void);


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
	case 'H':
		PureWaterControlObj.recirculationPumpID = DOId;
		break;
	case 'I':
		PureWaterControlObj.recirculationValveID = DOId;
		break;
	default:
		break;
	}
}

//***********************************************************************
void configure_type2_variable_output(uint8_t fnId, int AOId, unsigned int value)
{
	if(AOId > MAX_VERIABLE_SPEED_CHANNELS)
		AOId = MAX_VERIABLE_SPEED_CHANNELS; // invalid id

	if(value >1000) return;

	switch(fnId){
	case'N':
		PureWaterControlObj.RO_PumpID = AOId;
		PureWaterControlObj.RO_PumpID_percent = value;
		break;
	case'O':
		PureWaterControlObj.EDI_current_ID = AOId;
		PureWaterControlObj.EDI_current_percent= value;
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


	switch(fnId){
	case'!':
		if(DIId > SENSOR_MAX)
			DIId = SENSOR_MAX; // invalid id
		PureWaterControlObj.FeedWaterPressureSensorID = DIId;
		break;
	case'$':
		if(DIId > MAX_FLOW_COUNT)
			DIId = MAX_FLOW_COUNT; // invalid id
		PureWaterControlObj.FlowMeterID = DIId;
		break;
	case'%':
		if(DIId > MAX_PRESSURE_COUNT)
			DIId = MAX_PRESSURE_COUNT; // invalid id
		PureWaterControlObj.RO_PressureSensorID = DIId;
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
		PureWaterControlObj.rinsingValveOnTime = value*1000; // second to milliseconds
		break;
	case'b':
		PureWaterControlObj.diverValveOnTime = value*1000; // second to milliseconds
		break;
	case'c':
		PureWaterControlObj.diverValveOffTime = value*1000; // second to milliseconds
		break;
	case'd':
		PureWaterControlObj.pressureBuildTime = value*1000; // second to milliseconds
		break;
	case'e':
		PureWaterControlObj.recirculationONTime = value*1000; // second to milliseconds
		break;
	case'f':
		PureWaterControlObj.recirculationOffTime = value*1000; // second to milliseconds
		break;
	case'g':
		PureWaterControlObj.RO_AcceptPressureMin = value;
		break;
	case'h':
		PureWaterControlObj.RO_AcceptPressureMax = value;
		break;
	case'i':
		PureWaterControlObj.RO_PressureSafeToOff = value;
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
	if((is_type_2_enabled_ == DISABLED) && (eventId != STOP_PRODUCTION)) return;

	eventId_ = eventId;
}

//***********************************************************************
// type 2 system enable/disable
//***********************************************************************
void pureWater_enable(uint8_t en)
{
	is_type_2_enabled_ = en;

	if(en == DISABLED)
		eventId_ = STOP_PRODUCTION; // stop, so that all outputs are switched off
}
//***********************************************************************
// Recirculation enable/disable
//***********************************************************************
void recirculation_enable(uint8_t en)
{
	is_recirculation_enabled_ = en;
}

//***********************************************************************
// status update to pc
//***********************************************************************
void vUpdateType_2_StatusCallback()
{
	int ptr =2;

	if(is_type_2_enabled_ != DISABLED){

		// current state
		if(stat_t2.current_state > UNDEFINED) stat_t2.current_state = UNDEFINED;
		ptr += intToStr((int)(stat_t2.current_state),(char*)&vrt2StatusBuffer[ptr], 2);
		vrt2StatusBuffer[ptr++] ='|';
		// current error
		if(stat_t2.error > T2_UNDEFINED) stat_t2.error = T2_UNDEFINED;
		ptr += intToStr((int)(stat_t2.error),(char*)&vrt2StatusBuffer[ptr], 2);
		vrt2StatusBuffer[ptr++] ='|';
		// current timeout in seconds
		ptr += intToStr((int)(stat_t2.progressTime/1000),(char*)&vrt2StatusBuffer[ptr], 3);
		vrt2StatusBuffer[ptr++] ='|';

		sendMsgToPC((uint8_t*)&vrt2StatusBuffer[0], ptr, 15);
	}

	vUpdateRecerculationStatus();
}


//***********************************************************************
// Pure water recirculation control
//***********************************************************************
void vUpdateRecerculationStatus()
{
	if((is_recirculation_enabled_==ENABLED)&&(com_count)){
		//-----------------------------------------------------
		// control recirculation Pump
		if(is_distrubution_allowed()){
			if(recerculationPumpRunning==0){
				// switch on pump
				if(PureWaterControlObj.recirculationPumpID != MAX_DO){
					lDO_ON(PureWaterControlObj.recirculationPumpID);
				}

				recerculationPumpRunning=1;
			}
		}else{
			if(recerculationPumpRunning==1){
				// switch off pump
				if(PureWaterControlObj.recirculationPumpID != MAX_DO){
					lDO_OFF(PureWaterControlObj.recirculationPumpID);
				}

				recerculationPumpRunning=0;
			}
		}
		//-----------------------------------------------------
		// control recirculation Valve
		if(recerculationValveState==0){
			// off time tracker
			// update time
			if(recirculationValveOFFTime > type_2_IndicatorTIMER_PERIOD_MS){
				recirculationValveOFFTime -=type_2_IndicatorTIMER_PERIOD_MS;
			}else{
				recirculationValveOFFTime=0;
			}

			if(recirculationValveOFFTime==0){
				// reinitialize off time
				recirculationValveOFFTime = PureWaterControlObj.recirculationOffTime;

				// switch on valve
				if(PureWaterControlObj.recirculationValveID != MAX_DO){
					lDO_ON(PureWaterControlObj.recirculationValveID);
				}

				// change state
				recerculationValveState=1;
			}
		}else{
			// on time tracker
			// update time
			if(recirculationValveONTime > type_2_IndicatorTIMER_PERIOD_MS){
				recirculationValveONTime -=type_2_IndicatorTIMER_PERIOD_MS;
			}else{
				recirculationValveONTime=0;
			}

			if (recirculationValveONTime==0){
				//reinitialize on time
				recirculationValveONTime = PureWaterControlObj.recirculationONTime;

				//switch off valve
				if(PureWaterControlObj.recirculationValveID != MAX_DO){
					lDO_OFF(PureWaterControlObj.recirculationValveID);
				}

				//change state
				recerculationValveState=0;
			}
		}
		//-----------------------------------------------------
	}else{

		if(recerculationPumpRunning){// switch off pump
			recerculationPumpRunning=0;
			if(PureWaterControlObj.recirculationPumpID != MAX_DO){
				lDO_OFF(PureWaterControlObj.recirculationPumpID);
			}
		}
		//switch off valve
		if(recerculationValveState){
			recerculationValveState=0;
			if(PureWaterControlObj.recirculationValveID != MAX_DO){
				lDO_OFF(PureWaterControlObj.recirculationValveID);
			}
		}

		recirculationValveOFFTime = PureWaterControlObj.recirculationOffTime;
		recirculationValveONTime = PureWaterControlObj.recirculationONTime;
	}
}
//***********************************************************************
// Pure water system controller
//***********************************************************************
void vTaskType2Control(void *pvType2Paramaters)
{
	static int32_t status_level =1;
	unsigned int *execute;
	uint8_t event;

	eventId_ = STOP_PRODUCTION; // execute stop event once

	while(1){
		// execute only if type 2 is enabled, or to complete a pending stop
		if((is_type_2_enabled_!=DISABLED) || (eventId_ == STOP_PRODUCTION))
		{
			// take the event and clear it in one step, so that a stop
			// received while handling this one is not lost
			taskENTER_CRITICAL();
			event = eventId_;
			eventId_ = NO_ACTION;
			taskEXIT_CRITICAL();

			//-----------------------------------------------------
			// Stop the running system if tank level is full
			// but never in place of a command from the operator
			if(SM_running_ && (event == NO_ACTION)){
				if(!is_production_allowed()){
					event = WAIT_RESTART_PRODUCTION;
				}
			}
			//-----------------------------------------------------
			// Stop the running system if leak detected
			if(SM_running_){
				if((get_error() & LEAK_1_ERROR)||(get_error() & LEAK_2_ERROR)){
					event = STOP_PRODUCTION;
				}
			}
			//-----------------------------------------------------
			// Stop the running system on communication break. The settings are
			// kept, so the operator can start again when the link is back.
			if(SM_running_ && !com_count){
				event = STOP_PRODUCTION;
			}
			//-----------------------------------------------------
			// generate status check signal for SM update
			if (CFG_IsPollActive()){
				SM_Event(PureWaterSM, CFG_Poll, NULL);
			}
			//-----------------------------------------------------

			// check external events---------------------
			switch(event){

			case STOP_PRODUCTION: // external stop - leak error
				execute = SM_XAlloc(sizeof(unsigned int));
				*execute = STOP;
				SM_running_ = 0;
				SM_Event(PureWaterSM, CFG_Cancel, execute);
				break;
			case START_PRODUCTION: // external start
				execute = SM_XAlloc(sizeof(unsigned int));
				*execute = PRODUCTION;
				SM_running_ = 1;
				SM_Event(PureWaterSM, CFG_Start, execute);
				break;
			case WAIT_RESTART_PRODUCTION: // tank full wait
				if((PureWaterControlObj.run_mode != RINSE)&&
						(PureWaterControlObj.run_mode != SERVRUN)){
					execute = SM_XAlloc(sizeof(unsigned int));
					*execute = WAIT_RESTART;
					SM_running_ = 1;
					SM_Event(PureWaterSM, CFG_WaitStart, execute);
				}
				break;

			case STOP_RINSING: // external stop rinsing
				if(PureWaterControlObj.run_mode == RINSE){
					execute = SM_XAlloc(sizeof(unsigned int));
					*execute = STOPRINSE;
					SM_running_ = 0;
					SM_Event(PureWaterSM, CFG_Cancel, execute);
				}
				break;
			case START_RINSING: // external rinsing
				execute = SM_XAlloc(sizeof(unsigned int));
				*execute = RINSE;
				SM_running_ = 1;
				SM_Event(PureWaterSM, CFG_Start, execute);
				break;

			case STOP_SERV_RUN: // external stop service run
				if(PureWaterControlObj.run_mode == SERVRUN){
					execute = SM_XAlloc(sizeof(unsigned int));
					*execute = STOPSERVRUN;
					SM_running_ = 0;
					SM_Event(PureWaterSM, CFG_Cancel, execute);
				}
				break;
			case START_SERV_RUN: // external start service run
				execute = SM_XAlloc(sizeof(unsigned int));
				*execute = SERVRUN;
				SM_running_ = 1;
				SM_Event(PureWaterSM, CFG_Start, execute);
				break;

			default:
				break;

			}
		}

		watchdog_task_alive();

		//refresh rate control--------------------------
		vTaskDelay(TYPE_2_REFRESH_DELAY/portTICK_PERIOD_MS);

		if(SM_running_){
			status_level ^= 0x01;
			(status_level)? lLED_ON(LED6): lLED_OFF(LED6);
		}else{
			lLED_OFF(LED6);
		}
	}
}

//***********************************************************************
// initialize type 2 Pure water system
//***********************************************************************
void initialize_type2_system()
{
	ALLOC_Init(); // start of SM
	init_PureWaterSM();

	//Create the type2 control task
	if(xTaskCreate(vTaskType2Control,(const char *)"T2",(100),NULL,1,NULL) == errCOULD_NOT_ALLOCATE_REQUIRED_MEMORY){
		//TASKNOTCREATED;
		//		return pdFALSE;
	}

	//	return pdTRUE;
}

//***********************************************************************





