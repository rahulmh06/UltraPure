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
//float uifluid_consumption_info[MAX_FLOW_COUNT][CUSUMTION_INFO_MAX];
float uifluid_consumption_info[CUSUMTION_INFO_MAX];

float uifluid_total_consumption[MAX_FLOW_COUNT];


// calibration data 
//uint32_t uiflow_setup_info[MAX_FLOW_COUNT][FLOW_PULSE_INFO_MAX];
uint32_t uiflow_setup_info[FLOW_PULSE_INFO_MAX];

uint8_t timer_flowRate;
uint32_t pulse_flowRate;
uint32_t flw_mtr_control;

uint32_t flow_pulses;
uint32_t get_volume_pulses;
uint32_t flw_strt_pulses;
uint32_t flw_stop_pulses;

uint32_t dispenceVale1=-1,dispenceVale2=-1;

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
	case '1':
		// enable flow meter 1

		break;
	case '2':
		// enable flow meter 2

		break;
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
}
/******************************************************************************/

void disable_flowMeter(int flowId)
{
	switch(flowId){
	case '1':
		// disable flow meter 1

		break;
	case '2':
		// disable flow meter 2

		break;
	}

	//	if(flowId !='1') return;
	//
	//	if(xTimers[FLOW_MANAGER] != NULL) {
	//		tim_TIM2_stop();
	//		xTimerStop(xTimers[FLOW_MANAGER], 0 );
	//	}
}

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
	if(flowId>=MAX_FLOW_COUNT) return;

	int ptr =5;

		if(uifluid_total_consumption[flowId]>= 100000) uifluid_total_consumption[flowId] = 99999.99;

		ptr += intToStr((int)(uifluid_total_consumption[flowId]*100),(char*)&vrflowResultBuffer[ptr], 0);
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
	uiflow_setup_info[PULSES_PER_LITER]=pulses;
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
	uifluid_total_consumption[FLOW_MTR1]=0;
	uifluid_total_consumption[FLOW_MTR2]=0;


	uifluid_consumption_info[FLUID_CONSUMED]=0;
	uifluid_consumption_info[FLUID_CURRENT_CONSUMTION]=0;
	uifluid_consumption_info[FLOW_RATE_CURRENT]=0;
	uifluid_consumption_info[FLOW_ERR_STATUS]=NO_FLOW_ERROR;

	uiflow_setup_info[PULSES_PER_LITER] = 1876;

	timer_flowRate=0;
	flw_mtr_control=FLOW_STOP;

	tim_TIM2_init();		// count pulses
	flow_pulses=LPC_TIM2->TC;
	pulse_flowRate=LPC_TIM2->TC;
	tim_TIM2_start();


	tim_PWM1_init();
	flow_pulses=LPC_PWM1->TC;
	pulse_flowRate=LPC_PWM1->TC;
	tim_PWM1_start();

	return 0;
}

/******************************************************************************/
void reset_flow_meter()
{
	uifluid_consumption_info[FLUID_CONSUMED]=0;
	uifluid_consumption_info[FLUID_CURRENT_CONSUMTION]=0;
	uifluid_consumption_info[FLOW_RATE_CURRENT]=0;
	uifluid_consumption_info[FLOW_ERR_STATUS]=NO_FLOW_ERROR;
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
	//1. current consummation
	//2. total consumption

	/* Optionally do something if the pxTimer parameter is NULL. */
	configASSERT( pxTimer );


	flow_pulses = LPC_PWM1->TC; // Read the counter value

	flow_pulses = LPC_TIM2->TC; // Read the counter value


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
	//	if(timer_flowRate++ >= FLOW_RATE_SAMPLE_TIME){
	//		pulse_flowRate = flow_pulses - pulse_flowRate;
	//
	//		if(pulse_flowRate < uiflow_setup_info[MIN_PULSES_UNDERFLOW]){
	//			// under flow error
	//			uifluid_consumption_info[FLOW_ERR_STATUS]=UNDER_FLOW;
	//		}else if(pulse_flowRate > uiflow_setup_info[MAX_PULSES_OVERFLOW]){
	//			// over flow error
	//			uifluid_consumption_info[FLOW_ERR_STATUS]=OVER_FLOW;
	//		}
	//
	//		uifluid_consumption_info[FLOW_RATE_CURRENT] = (ONE_MINUTE_TIME*pulse_flowRate)/(FLOW_RATE_SAMPLE_TIME*uiflow_setup_info[PULSES_PER_LITER]);
	//		timer_flowRate=0;
	//		pulse_flowRate = flow_pulses;
	//	}
	// continuous flow rate (ltrs/min) calculation.------------------

	//	// time limit to generate alarm (date-time)-----------
	//	if(is_time_out(uiflow_setup_info[ALARM_TIMEOUT])){
	//		// time out error
	//	}
}

/******************************************************************************/
