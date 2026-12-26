/*****************************************************************************
*Module name                     :   measureFlow.h

*Module ID                       :

*Purpose of the module           :  Header file for flow.h

*Author/s                        :   Rahul Mhatre

*Date written                    :   2/04/2021

*Modification History
    >   Revision                :
    >   Purpose of Modification :
    >   Modification details    :
    >   Modified date           :
    >   Modified by             :

*****************************************************************************/
#ifndef __FLOW_h__
#define __FLOW_h__

#include "freeRTOS.h"
#include "timers.h"

#define FLOW_UPDATE_RATE	1000 //500
#define flow_check_DONE_TIMER_PERIOD_MS     	pdMS_TO_TICKS( FLOW_UPDATE_RATE)

enum FLOW_ID{FLOW_MTR1=0, FLOW_MTR2, MAX_FLOW_COUNT};
enum FLOW_CONTROL{FLOW_STOP=0, FLOW_START, FLOW_INPROGRESS, CALIB_START, CALIB_INPROGRESS};

enum FLOW_ERR{NO_FLOW_ERROR=0, UNDER_FLOW, OVER_FLOW};
enum FLUF_CONSUMTION_INFO{FLUID_CONSUMED=0, FLUID_CURRENT_CONSUMTION, FLUID_TOTAL_CONSUMTION, FLOW_RATE_CURRENT, FLOW_ERR_STATUS, CUSUMTION_INFO_MAX};
enum FLOW_PULSE_INFO{PULSES_PER_LITER, MIN_PULSES_UNDERFLOW, MAX_PULSES_OVERFLOW, ALARM_FLUID_CONSUMTION, ALARM_TIMEOUT, FLOW_MTR_ENABLE, FLOW_PULSE_INFO_MAX};

////flow pv
//#define REG_INPUT_START_FLOW 200
//#define REG_INPUT_NREGS_FLOW 8
//extern float uifluid_consumption_info[];
//
////pulses per liter
//#define REG_HOLD_START_FLOW_PULSE 170
//#define REG_HOLD_NREGS_FLOW_PULSE 12
//extern uint32_t  uiflow_setup_info[];
//
////pulses fluid start/stop
//#define REG_HOLD_START_FLUID_START 182
//#define REG_HOLD_NREGS_FLUID_START 2
//extern uint32_t  get_volume_pulses;
//void flowmeter_control(uint32_t cntrl);
//
//#define REG_HOLD_START_FLUID_CAL_START 184
//#define REG_HOLD_NREGS_FLUID_CAL_START 2
//void flowmeter_calibration(uint32_t cntrl);


uint32_t ulflow_initialise(void);
void vSwitchFlowCallback( TimerHandle_t xTimer );

void enable_flowMeter(int flowId);
void disable_flowMeter(int flowId);
void clear_flow_error(int flowId);

void start_Dispence(uint32_t flowId, uint32_t volume);
void stop_Dispence(int flowId);

void report_total_consumtion(int flowId);
void configure_dispence_valve(int valveId, int flowId);

uint32_t get_flow_rate_status(uint32_t mtrId);

void calibrate_underflowMeterPulses(uint32_t mtrId, uint32_t pulses);
void calibrate_overflowflowMeterPulses(uint32_t mtrId, uint32_t pulses);

#endif
