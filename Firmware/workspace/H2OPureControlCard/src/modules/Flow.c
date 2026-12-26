/*****************************************************************************
 *Module name                     :   FlowRate.c

 *Module ID                       :

 *Purpose of the module           :

 *Author/s                        :   Rahul Mhatre

 *Date written                    :   2/04/2021

 *Modification History
    >   Revision                :
    >   Purpose of Modification :
    >   Modification details    :
    >   Modified date           :
    >   Modified by             :
 *****************************************************************************/
#include <Flow.h>
#include "tim.h"
#include "timeKeeper.h"
#include "config.h"
#include "output_controller.h"
#include "uart.h"
#include "utility.h"

#include "LPC17xx.h"

#define FLOW_RATE_SAMPLE_TIME 5000/FLOW_UPDATE_RATE
#define ONE_MINUTE_TIME 60000

// volume information
unsigned int  uifluid_consumption_info[MAX_FLOW_COUNT][CUSUMTION_INFO_MAX];

// calibration data
unsigned int  uiflow_setup_info[MAX_FLOW_COUNT][FLOW_PULSE_INFO_MAX];

// runnig cal data
unsigned int pulse_flowRate[MAX_FLOW_COUNT];
unsigned int flow_pulses[MAX_FLOW_COUNT];
unsigned int flow_pulses_bkp[MAX_FLOW_COUNT];


uint8_t timer_flowRate;
uint8_t flw_mtr_control;


//uint32_t get_volume_pulses;
//uint32_t flw_strt_pulses;
//uint32_t flw_stop_pulses;

uint8_t dispenceVale1=-1,dispenceVale2=-1;

uint8_t vrflowResultBuffer[]={'P', 'F', '0', '0', '|', '0', '0', '0','0', '0', '0', '0','|'};

/******************************************************************************/
//
/******************************************************************************/
void configure_dispence_valve(int valveId, int flowId)
{
	switch(flowId){
	case '1':
		dispenceVale1 = valveId;
		break;
	case '2':
		dispenceVale2 = valveId;
		break;
	}
}

void enable_flowMeter(int flowId)
{

	switch(flowId){
	case 0:
		// enable flow meter 1
		tim_TIM0_start();
		break;
	case 1:
		// enable flow meter 2
		tim_TIM2_start();
		break;
	}
}
//	if(flowId !='1') return;
//
//	if(xTimers[FLOW_MANAGER] == NULL){
//		ulflow_initialise();
//		xTimers[FLOW_MANAGER] = xTimerCreate(( const char * ) "", /* A text name, purely to help debugging. */
//				flow_check_DONE_TIMER_PERIOD_MS,/* The timer period */
//				pdTRUE,/* This is a periodic timer, so xAutoReload is set to pdTRUE. */
//				( void * ) FLOW_MANAGER, /* the timer id */
//				vSwitchFlowCallback /* The callback function . */
//		);
//	}
//
//	if(xTimers[FLOW_MANAGER] != NULL) {
//		tim_TIM2_start();
//		xTimerStart(xTimers[FLOW_MANAGER], 0 );
//	}
/******************************************************************************/

void disable_flowMeter(int flowId)
{
	switch(flowId){
	case 0:
		// disable flow meter 1
		tim_TIM0_stop();
		break;
	case 1:
		// disable flow meter 2
		tim_TIM2_stop();
		break;
	}
}
//	if(flowId !='1') return;
//
//	if(xTimers[FLOW_MANAGER] != NULL) {
//		tim_TIM2_stop();
//		xTimerStop(xTimers[FLOW_MANAGER], 0 );
//	}

/******************************************************************************/
void clear_flow_error(int leakId)
{
	switch(leakId){
	case '1':
		// clear error meter 1
		break;
	case '2':
		// clear error meter 2
		break;
	}
}
/******************************************************************************/


void start_Dispence(uint32_t relayID, uint32_t volume)
{

	//	relayID_ = relayID;
	//	get_volume_pulses = (volume * uiflow_setup_info[PULSES_PER_LITER])/1000; // liter or milliliter
	//	lRELAY_ON(relayID_);
	//	flowmeter_control(FLOW_START);
}

void stop_Dispence(int relayID)
{
	//	lRELAY_OFF(relayID_);
	//	flowmeter_control(FLOW_STOP);
}

void report_total_consumtion(int flowId)
{
	//	if(flowId>=MAX_FLOW_COUNT) return;
	//
	int ptr =5;
	//
	//	if(uifluid_consumption_info[flowId][FLUID_TOTAL_CONSUMTION]>= 100000) uifluid_consumption_info[flowId][FLUID_TOTAL_CONSUMTION] = 99999.99;
	//

	//		ptr += intToStr((int)((uifluid_consumption_info[flowId][FLUID_TOTAL_CONSUMTION])*100),(char*)&vrflowResultBuffer[ptr], 0);

	ptr += intToStr((int)pulse_flowRate[FLOW_MTR1],(char*)&vrflowResultBuffer[ptr], 3);
	vrflowResultBuffer[ptr++] ='|';
	ptr += intToStr((int)pulse_flowRate[FLOW_MTR2],(char*)&vrflowResultBuffer[ptr], 3);


	vrflowResultBuffer[ptr++] ='|';

	sendMsgToPC((uint8_t*)&vrflowResultBuffer[0], ptr, 13);
}
/******************************************************************************/
// auto calibrate
// start auto calibration mode
// pass the known amount of liquid
// after passing the volume provide the volume in mililiters
// calculate the pulses per liter and store.
/******************************************************************************/
void flowmeter_calibration(uint32_t cntrl)
{
	flw_mtr_control = CALIB_START;
}

/******************************************************************************/
// start / stop
void flowmeter_control(uint32_t cntrl)
{
	flw_mtr_control=cntrl;
}	

/******************************************************************************/
void update_pulses_per_liter(uint32_t pulses)
{
	// manual calibrate pulses per ltr 1- 65000
	uiflow_setup_info[FLOW_MTR1][PULSES_PER_LITER]=pulses;
}	

/******************************************************************************/
uint32_t get_flow_rate_status(uint32_t mtrId)
{
	if(mtrId < MAX_FLOW_COUNT){
		return uifluid_consumption_info[mtrId][FLOW_ERR_STATUS];
	}else{
		return 0;
	}
}
/******************************************************************************/
void calibrate_underflowMeterPulses(uint32_t mtrId, uint32_t pulses)
{
	if(mtrId < MAX_FLOW_COUNT){
		uiflow_setup_info[mtrId][MIN_PULSES_UNDERFLOW] = pulses;
	}
}
/******************************************************************************/
void calibrate_overflowflowMeterPulses(uint32_t mtrId, uint32_t pulses)
{
	if(mtrId < MAX_FLOW_COUNT){
		uiflow_setup_info[mtrId][MAX_PULSES_OVERFLOW] = pulses;
	}
}
/******************************************************************************
 ** Function name:				init_level
 **
 ** Descriptions:        initialize the level monitor module.
 **
 ** parameters:            None
 ** Returned value:        None
 **
 ******************************************************************************/

uint32_t ulflow_initialise(void)
{
	// flow meter 1
	uifluid_consumption_info[FLOW_MTR1][FLUID_TOTAL_CONSUMTION]=0;
	uifluid_consumption_info[FLOW_MTR1][FLUID_CONSUMED]=0;
	uifluid_consumption_info[FLOW_MTR1][FLUID_CURRENT_CONSUMTION]=0;
	uifluid_consumption_info[FLOW_MTR1][FLOW_RATE_CURRENT]=0;
	uifluid_consumption_info[FLOW_MTR1][FLOW_ERR_STATUS]=NO_FLOW_ERROR;
	// flow meter 2
	uifluid_consumption_info[FLOW_MTR2][FLUID_TOTAL_CONSUMTION]=0;
	uifluid_consumption_info[FLOW_MTR2][FLUID_CONSUMED]=0;
	uifluid_consumption_info[FLOW_MTR2][FLUID_CURRENT_CONSUMTION]=0;
	uifluid_consumption_info[FLOW_MTR2][FLOW_RATE_CURRENT]=0;
	uifluid_consumption_info[FLOW_MTR2][FLOW_ERR_STATUS]=NO_FLOW_ERROR;

	//-------------------------------
	// flow meter 1
	uiflow_setup_info[FLOW_MTR1][PULSES_PER_LITER] = 1876;
//	uiflow_setup_info[FLOW_MTR1][MIN_PULSES_UNDERFLOW] = 18;//50;
//	uiflow_setup_info[FLOW_MTR1][MAX_PULSES_OVERFLOW] = 38; //100;

	// flow meter 2
	uiflow_setup_info[FLOW_MTR2][PULSES_PER_LITER] = 1876;
//	uiflow_setup_info[FLOW_MTR2][MIN_PULSES_UNDERFLOW] = 18;//50;
//	uiflow_setup_info[FLOW_MTR2][MAX_PULSES_OVERFLOW] = 38; //100;
	//-------------------------------


	timer_flowRate=0;
	flw_mtr_control=FLOW_STOP;

	tim_TIM2_init();		// flow meter 2
	flow_pulses[FLOW_MTR2]=LPC_TIM2->TC;
	flow_pulses_bkp[FLOW_MTR2]=LPC_TIM2->TC;
	pulse_flowRate[FLOW_MTR2]=LPC_TIM2->TC;
	//	tim_TIM2_start();


	tim_TIM0_init();		// flow meter 1
	flow_pulses[FLOW_MTR1]=LPC_TIM0->TC;
	flow_pulses_bkp[FLOW_MTR1]=LPC_TIM0->TC;
	pulse_flowRate[FLOW_MTR1]=LPC_TIM0->TC;
	//	tim_TIM0_start();

	return 0;
}

/******************************************************************************/
void reset_flow_meter()
{
	// reset flow meter 1
	uifluid_consumption_info[FLOW_MTR1][FLUID_CONSUMED]=0;
	uifluid_consumption_info[FLOW_MTR1][FLUID_CURRENT_CONSUMTION]=0;
	uifluid_consumption_info[FLOW_MTR1][FLOW_RATE_CURRENT]=0;
	uifluid_consumption_info[FLOW_MTR1][FLOW_ERR_STATUS]=NO_FLOW_ERROR;

	// reset flow meter 2
	uifluid_consumption_info[FLOW_MTR2][FLUID_CONSUMED]=0;
	uifluid_consumption_info[FLOW_MTR2][FLUID_CURRENT_CONSUMTION]=0;
	uifluid_consumption_info[FLOW_MTR2][FLOW_RATE_CURRENT]=0;
	uifluid_consumption_info[FLOW_MTR2][FLOW_ERR_STATUS]=NO_FLOW_ERROR;

}

/******************************************************************************
 ** Function name:        vSwitchFlowCallback
 **
 ** Descriptions:        update flow control handler
 **
 ** parameters:            None
 ** Returned value:        None
 **
// 1 ltr = 1000 mL
// pulses per ltr = 2026

// average rotation per min = 500
// rotation in 1 sec = 8.3
// 1 pulse duration 120mS
// pulses per ml =2.026
// duration to masure 1ml = 2.026 * 120 = 243mS
// task rate(sampling rate + calculation) = 100mS.
 ******************************************************************************/
void vSwitchFlowCallback( TimerHandle_t xTimer )
{
//	return; //RM

	//1. current consummation
	//2. total consumption

	/* Optionally do something if the pxTimer parameter is NULL. */
//	configASSERT( pxTimer );



	flow_pulses[FLOW_MTR1] = LPC_TIM0->TC; // Read the counter value
	//
	flow_pulses[FLOW_MTR2] = LPC_TIM2->TC; // Read the counter value


	//flow_pulses += 5; // for testing only get pulses from tim2

	//	uifluid_consumption_info[FLUID_CONSUMED] = flow_pulses/uiflow_setup_info[PULSES_PER_LITER];
	//
	//	// volume limit pulses to generate alarm
	//	if (flow_pulses > uiflow_setup_info[ALARM_FLUID_CONSUMTION]){
	//		// Consummation exceeded error
	//	}

	// volume consumed from start to stop -> one cycle
	//	if(flw_mtr_control==FLOW_START){
	//		flw_strt_pulses=flow_pulses;
	//		flw_stop_pulses=flw_strt_pulses+get_volume_pulses;
	//		uifluid_consumption_info[FLUID_CURRENT_CONSUMTION]=0;
	//		flw_mtr_control=FLOW_INPROGRESS;
	//	}else if(flw_mtr_control==FLOW_INPROGRESS){
	//		uifluid_consumption_info[FLUID_CURRENT_CONSUMTION] = (flow_pulses-flw_strt_pulses)/uiflow_setup_info[PULSES_PER_LITER];
	//		//update volume data
	//		sendMsgToPC((uint8_t*)"VC10000", 7, 0);
	//		if(flw_stop_pulses <= flow_pulses){
	//			stop_Dispence(1);
	//			flowmeter_control(FLOW_STOP);
	//		}
	//	}else if(flw_mtr_control==CALIB_START){
	//		flw_strt_pulses=flow_pulses;
	//		flw_mtr_control=FLOW_INPROGRESS;
	//	}else if(flw_mtr_control==CALIB_INPROGRESS){
	//		if(get_volume_pulses){
	//			uiflow_setup_info[PULSES_PER_LITER]=get_volume_pulses/(flw_strt_pulses-flow_pulses);
	//			flowmeter_control(FLOW_STOP);
	//		}
	//	}

	// continuous flow rate (ltrs/min) calculation.------------------
	if(timer_flowRate++ >= FLOW_RATE_SAMPLE_TIME){
		//-----------------------------------
		pulse_flowRate[FLOW_MTR1] = flow_pulses[FLOW_MTR1] - flow_pulses_bkp[FLOW_MTR1];
		if(pulse_flowRate[FLOW_MTR1] < uiflow_setup_info[FLOW_MTR1][MIN_PULSES_UNDERFLOW]){
			uifluid_consumption_info[FLOW_MTR1][FLOW_ERR_STATUS]=UNDER_FLOW; // under flow error
		}else if(pulse_flowRate[FLOW_MTR1] > uiflow_setup_info[FLOW_MTR1][MAX_PULSES_OVERFLOW]){
			uifluid_consumption_info[FLOW_MTR1][FLOW_ERR_STATUS]=OVER_FLOW; // over flow error
		}else{
			uifluid_consumption_info[FLOW_MTR1][FLOW_ERR_STATUS]=NO_FLOW_ERROR;
		}
		//-----------------------------------
		pulse_flowRate[FLOW_MTR2] = flow_pulses[FLOW_MTR2] - flow_pulses_bkp[FLOW_MTR2];
		if(pulse_flowRate[FLOW_MTR2] < uiflow_setup_info[FLOW_MTR2][MIN_PULSES_UNDERFLOW]){
			uifluid_consumption_info[FLOW_MTR2][FLOW_ERR_STATUS]=UNDER_FLOW; // under flow error
		}else if(pulse_flowRate[FLOW_MTR2] > uiflow_setup_info[FLOW_MTR2][MAX_PULSES_OVERFLOW]){
			uifluid_consumption_info[FLOW_MTR2][FLOW_ERR_STATUS]=OVER_FLOW; // over flow error
		}else{
			uifluid_consumption_info[FLOW_MTR2][FLOW_ERR_STATUS]=NO_FLOW_ERROR;
		}
		//-----------------------------------

		//
		////			uifluid_consumption_info[FLOW_RATE_CURRENT] = (ONE_MINUTE_TIME*pulse_flowRate)/(FLOW_RATE_SAMPLE_TIME*uiflow_setup_info[PULSES_PER_LITER]);
		//--------------------------
		timer_flowRate=0;
		flow_pulses_bkp[FLOW_MTR1] = flow_pulses[FLOW_MTR1];
		flow_pulses_bkp[FLOW_MTR2] = flow_pulses[FLOW_MTR2];
		//-----------------------------------
	}
	// continuous flow rate (ltrs/min) calculation.------------------

	//	// time limit to generate alarm (date-time)-----------
	//	if(is_time_out(uiflow_setup_info[ALARM_TIMEOUT])){
	//		// time out error
	//	}
	//	report_total_consumtion(1);

}

/******************************************************************************/
