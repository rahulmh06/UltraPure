#include "SM_PureWater.h"
#include "StateMachine.h"
#include "output_controller.h"
#include "input.h"
#include "fb_allocator.h"
#include "task.h"
#include "uart.h"
#include "utility.h"
#include "level.h"
#include "flow.h"
#include "Pressure.h"
#include "watchdog.h"

// implemented
//6. display incrementing time when executing switch off sequence in progress
// work on initial communication timing and communication timeout count short.
//3. work on leak detector alarm.

//4. work on enable / disable table as per system selected. - no priority
//b. feed water conductivity - over ride display enable
//c. RO water conductivity - over ride display enable
//d. type 2 conductivity - over ride display enable
//k. tank conductivity over - ride display enable
//a. feed water sense - override sensor id
//f. edi present - override edi id
//i. external 24 - override external relay id
//h. flow meter - override flow meter enable
//g. pressure sensor - override sensor id
//j. alarm show - override enable disable - NOT IMPLEMENTED
//e. tank level - override enable.disable - NOT IMPLEMENTED

// application hung issue resolution
// card is not responding to any command, but live led is blinking
// serial communication data received semaphore was reached to limit
// max 5 count and no new semaphore was generated causing to incoming
// command notification and process - correction - received data handling modified.
// application restarted in between and card not restarted the limit cross issue observed
// loose connection observed at uart connector at board side.
// -> level  data not processed and updated. - restored
// will evaluate and enable one by one, - done
// seems the state machine heap parameter creating problem as it is continuously created and deleted.
// memory management issue
// let system rum with this till tomorrow. system down in 30 mins
// issue observed with communication timeout logic - fixed and system under testing.
//-------------------------------------

//next immediate
//1. read adc readings for current measurement
//2. work on EDI current control

//5. work on product info - version serial no... bug fix - no priority
//6. led 2 and 3 not working - check
//7. serial communication wireless.


#define GOOD_FEEDWATER_MESSAGE_TIME 3000
#define RO_PUMP_ON_WAIT_TIME 10000

#define FEEDWATER_PUMP_OFF_TIME 2000
#define PRESSURE_RELEASE_TIME 10000

PureWaterControl PureWaterControlObj;
SM_DEFINE(PureWaterSM, &PureWaterControlObj)
t2_status stat_t2;

// --------------------------------------------
// method entries in the state map
//---------------------------------------------
enum States
{
	ST_IDLE=0,

	ST_STANDBY,

	ST_CHECK_FEED_WATER,

	ST_RINSING,

	ST_DIVERSION,

	ST_PERMEATE,

	ST_PRODUCTION,

	ST_MAX_STATES=99
};

// --------------------------------------------
// functions
//---------------------------------------------
STATE_DECLARE(Idle, NoEventData) // ideal state
EXIT_DECLARE(Idle)

GUARD_DECLARE(StandBy, unsigned int)
STATE_DECLARE(StandBy, NoEventData) // stand by state ( check level)
EXIT_DECLARE(StandBy)

STATE_DECLARE(CheckFeedWater, NoEventData) // check feed water pressure state
EXIT_DECLARE(CheckFeedWater)

STATE_DECLARE(Rinsing, NoEventData) // wait and start rinsing
EXIT_DECLARE(Rinsing)

STATE_DECLARE(Diversion, NoEventData) // wait and start diversion
EXIT_DECLARE(Diversion)

STATE_DECLARE(Permeate, NoEventData) // wait to permit production
EXIT_DECLARE(Permeate)

STATE_DECLARE(Production, NoEventData) // monitor production
EXIT_DECLARE(Production)

// --------------------------------------------------------------------
// State map to define state function order
// --------------------------------------------------------------------
BEGIN_STATE_MAP_EX(PureWaterControl)

STATE_MAP_ENTRY_ALL_EX(ST_Idle, 0, 0, EX_Idle)  // ideal state

STATE_MAP_ENTRY_ALL_EX(ST_StandBy, (SM_GuardFunc)GD_StandBy, 0, EX_StandBy) // stand by state ( check level)

STATE_MAP_ENTRY_ALL_EX(ST_CheckFeedWater, 0, 0, EX_CheckFeedWater) // check feed water pressure state

STATE_MAP_ENTRY_ALL_EX(ST_Rinsing, 0, 0, EX_Rinsing) // wait and start rinsing

STATE_MAP_ENTRY_ALL_EX(ST_Diversion, 0, 0, EX_Diversion) // wait and start diversion

STATE_MAP_ENTRY_ALL_EX(ST_Permeate, 0, 0, EX_Permeate) //wait to permit production

STATE_MAP_ENTRY_ALL_EX(ST_Production, 0, 0, EX_Production) // monitor production

END_STATE_MAP_EX(PureWaterControl)

// --------------------------------------------------------------------
// set sm start event
// --------------------------------------------------------------------
EVENT_DEFINE(CFG_Start, NoEventData)
{
	BEGIN_TRANSITION_MAP   							// - Current State -
	TRANSITION_MAP_ENTRY(ST_STANDBY)				// ST_IDLE

	TRANSITION_MAP_ENTRY(EVENT_IGNORED)				// ST_STANDBY

	TRANSITION_MAP_ENTRY(EVENT_IGNORED)				// ST_CHECK_FEED_WATER

	TRANSITION_MAP_ENTRY(EVENT_IGNORED)				// ST_RINSING

	TRANSITION_MAP_ENTRY(EVENT_IGNORED)				// ST_DIVERSION

	TRANSITION_MAP_ENTRY(EVENT_IGNORED)				// ST_PERMEATE

	TRANSITION_MAP_ENTRY(EVENT_IGNORED)				// ST_PRODUCTION

	END_TRANSITION_MAP(PureWaterControl, pEventData)
}

// --------------------------------------------------------------------
// set sm Wait for Start event
// --------------------------------------------------------------------
EVENT_DEFINE(CFG_WaitStart, NoEventData)
{
	BEGIN_TRANSITION_MAP   							// - Current State -
	TRANSITION_MAP_ENTRY(EVENT_IGNORED)				// ST_IDLE

	TRANSITION_MAP_ENTRY(ST_STANDBY)				// ST_STANDBY

	TRANSITION_MAP_ENTRY(ST_STANDBY)				// ST_CHECK_FEED_WATER

	TRANSITION_MAP_ENTRY(ST_STANDBY)				// ST_RINSING

	TRANSITION_MAP_ENTRY(ST_STANDBY)				// ST_DIVERSION

	TRANSITION_MAP_ENTRY(ST_STANDBY)				// ST_PERMEATE

	TRANSITION_MAP_ENTRY(ST_STANDBY)				// ST_PRODUCTION

	END_TRANSITION_MAP(PureWaterControl, pEventData)
}

// --------------------------------------------------------------------
//set sm cancel event
// --------------------------------------------------------------------
EVENT_DEFINE(CFG_Cancel, NoEventData)
{
	BEGIN_TRANSITION_MAP							// - Current State -
	TRANSITION_MAP_ENTRY(ST_IDLE)					// ST_IDLE

	TRANSITION_MAP_ENTRY(ST_IDLE)					// ST_STANDBY

	TRANSITION_MAP_ENTRY(ST_IDLE)					// ST_CHECK_FEED_WATER

	TRANSITION_MAP_ENTRY(ST_IDLE)					// ST_RINSING

	TRANSITION_MAP_ENTRY(ST_IDLE)					// ST_DIVERSION

	TRANSITION_MAP_ENTRY(ST_IDLE)					// ST_PERMEATE

	TRANSITION_MAP_ENTRY(ST_IDLE)					// ST_PRODUCTION

	END_TRANSITION_MAP(PureWaterControl, pEventData)
}

// --------------------------------------------------------------------
//set sm poll event
// --------------------------------------------------------------------
EVENT_DEFINE(CFG_Poll, NoEventData)
{
	BEGIN_TRANSITION_MAP                         	// - Current State -
	TRANSITION_MAP_ENTRY(EVENT_IGNORED)				// ST_IDLE

	TRANSITION_MAP_ENTRY(ST_STANDBY)				// ST_STANDBY

	TRANSITION_MAP_ENTRY(ST_CHECK_FEED_WATER)		// ST_CHECK_FEED_WATER

	TRANSITION_MAP_ENTRY(ST_RINSING)				// ST_RINSING

	TRANSITION_MAP_ENTRY(ST_DIVERSION)				// ST_DIVERSION

	TRANSITION_MAP_ENTRY(ST_PERMEATE)				// ST_PERMEATE

	TRANSITION_MAP_ENTRY(ST_PRODUCTION)				// ST_PRODUCTION

	END_TRANSITION_MAP(PureWaterControl, pEventData)
}

/***********************************************************/
//         polling control
/***********************************************************/
static void StartPoll(void)
{
	PureWaterControlObj.pollActive = TRUE;
}

static void StopPoll(void)
{
	PureWaterControlObj.pollActive = FALSE;
}

BOOL CFG_IsPollActive(void)
{
	return PureWaterControlObj.pollActive;
}

/***********************************************************/
//         init pure water SM
/***********************************************************/
void init_PureWaterSM()
{
	//	ALLOC_Init(); // on start sm

	PureWaterControlObj.pollActive=FALSE;
	PureWaterControlObj.rinsingValveOnTime=0;
	PureWaterControlObj.diverValveOnTime=0;
	PureWaterControlObj.pressureBuildTime=0;
	PureWaterControlObj.diverValveOffTime=0;
	PureWaterControlObj.recirculationONTime=0;
	PureWaterControlObj.recirculationOffTime=0;

	PureWaterControlObj.FeedWaterPressurePumpID=MAX_DO;
	PureWaterControlObj.FeedwaterValveID=MAX_DO;
	PureWaterControlObj.RinsingValveID=MAX_DO;
	PureWaterControlObj.DiversionValveID=MAX_DO;
	PureWaterControlObj.PermeateValveID=MAX_DO;
	PureWaterControlObj.EDIValveID=MAX_DO;
	PureWaterControlObj.recirculationPumpID=MAX_DO;
	PureWaterControlObj.recirculationValveID=MAX_DO;

	PureWaterControlObj.RO_PumpID=MAX_VERIABLE_SPEED_CHANNELS;
	PureWaterControlObj.RO_PumpID_percent=0;

	PureWaterControlObj.EDI_current_ID=MAX_VERIABLE_SPEED_CHANNELS;
	PureWaterControlObj.EDI_current_percent=0;

	PureWaterControlObj.FeedWaterPressureSensorID=MAXINPUTS;
	PureWaterControlObj.FlowMeterID=MAX_FLOW_COUNT;

	PureWaterControlObj.run_mode = UNDEFINED;

	PureWaterControlObj.RO_PressureSensorID = MAX_PRESSURE_COUNT;
	PureWaterControlObj.RO_AcceptPressureMin = 0;
	PureWaterControlObj.RO_AcceptPressureMax = 0;
	PureWaterControlObj.RO_PressureSafeToOff =0;

	stat_t2.current_state=ST_IDLE;
	stat_t2.progressTime=0;
	stat_t2.error=T2_NO_ERROR;


	//	ALLOC_Term(); // on exit sm
}

/***********************************************************/
void init_t2_output(BOOL enable)
{
	if(enable == FALSE){
		//set all output to low
		lDO_OFF(PureWaterControlObj.FeedWaterPressurePumpID);
		lDO_OFF(PureWaterControlObj.FeedwaterValveID);
		lDO_OFF(PureWaterControlObj.RinsingValveID);
		lDO_OFF(PureWaterControlObj.DiversionValveID);
		lDO_OFF(PureWaterControlObj.PermeateValveID);
		lDO_OFF(PureWaterControlObj.EDIValveID);

		lDO_OFF(PureWaterControlObj.recirculationPumpID);
		lDO_OFF(PureWaterControlObj.recirculationValveID);


		lSET_VEROABLE_OUT_SPEED(PureWaterControlObj.RO_PumpID,0);
		lSET_VEROABLE_OUT_SPEED(PureWaterControlObj.EDI_current_ID, 0);

	}
}

/***********************************************************/
void init_t2_input(BOOL enable)
{
	if(enable == FALSE){
		lDI_disable(PureWaterControlObj.FeedWaterPressureSensorID);
	}else{
		lDI_enable(PureWaterControlObj.FeedWaterPressureSensorID);
	}
}

/***********************************************************/
void execute_safe_stop()
{
	stat_t2.error|=T2_BUSY;
	stat_t2.progressTime=0;
	//-------------------------------
	unsigned int tout;
	//	1. External Pump (P1)will stop
	if(PureWaterControlObj.FeedWaterPressurePumpID != MAX_DO){			//External Pump (P1)
		lDO_OFF(PureWaterControlObj.FeedWaterPressurePumpID);
	}
	//	2. wait for 2 sec
	//	vTaskDelay(pdMS_TO_TICKS(FEEDWATER_PUMP_OFF_TIME));
	tout = FEEDWATER_PUMP_OFF_TIME;
	while(tout){
		tout -= 500;
		stat_t2.progressTime += 500;
		watchdog_task_alive();
		vTaskDelay(pdMS_TO_TICKS(500));
	}

	//	3. Feed Water Solenoid Valve (SV1 closes
	if(PureWaterControlObj.FeedwaterValveID != MAX_DO){   //Feedwater solenoid valve (SV1)
		lDO_OFF(PureWaterControlObj.FeedwaterValveID);
	}
	//	4. Concentrate Valve (SV2) opens
	if(PureWaterControlObj.RinsingValveID != MAX_DO){	//concentrate solenoid valve (SV2)
		lDO_ON(PureWaterControlObj.RinsingValveID);
	}
	//	5. EDI Feed solenoid valve (SV4) closes
	if(PureWaterControlObj.EDIValveID != MAX_DO){		// EDI Feed solenoid valve (SV4)
		lDO_OFF(PureWaterControlObj.EDIValveID);
	}
	//	6. EDI power stops
	if(PureWaterControlObj.EDI_current_ID!= MAX_VERIABLE_SPEED_CHANNELS){
		lSET_VEROABLE_OUT_SPEED(PureWaterControlObj.EDI_current_ID, 0);
	}
	//	7. P2 stops,
	if(PureWaterControlObj.RO_PumpID != MAX_VERIABLE_SPEED_CHANNELS){	// P2 RO pump
		lSET_VEROABLE_OUT_SPEED(PureWaterControlObj.RO_PumpID, 0);
	}
	//	8. RO pressure monitor PT1 wait for below 1 bar
	if(PureWaterControlObj.RO_PressureSensorID != MAX_PRESSURE_COUNT){ //if pressure sensor present
		tout = PRESSURE_RELEASE_TIME;
		while(tout){
			if(get_pressure() < PureWaterControlObj.RO_PressureSafeToOff ){
				break;
			}
			tout -= 500;
			stat_t2.progressTime += 500;
			watchdog_task_alive();
			vTaskDelay(pdMS_TO_TICKS(500));
		}
	}
	//	9. Concentrate Valve (SV2) closes
	if(PureWaterControlObj.RinsingValveID != MAX_DO){	//concentrate solenoid valve (SV2)
		lDO_OFF(PureWaterControlObj.RinsingValveID);
	}
	//	10.  FLM1 and PT1 monitoring stops.

	// for safer side.
	init_t2_output(FALSE);			// all output off
	init_t2_input(FALSE);			// all input off
	//-------------------------------
	stat_t2.error&=~T2_BUSY;
	stat_t2.progressTime=0;
}
/***********************************************************/
//         ST_IDLE
/***********************************************************/
STATE_DEFINE(Idle, NoEventData)
{
	execute_safe_stop();

	stat_t2.current_state=ST_IDLE;  // init current state
	stat_t2.progressTime=0;			// timeout for poll

	StopPoll();						// stop running loop

	PureWaterControlObj.run_mode = STOP;
}

EXIT_DEFINE(Idle)
{
	stat_t2.error = T2_NO_ERROR;    // all error clear on start
	StartPoll();					// start running loop
}

/***********************************************************/
//         ST_STANDBY -> polling to check level
/***********************************************************/
GUARD_DEFINE(StandBy, unsigned int)
{
	if(pEventData != NULL){	// polling has no data
		PureWaterControlObj.run_mode = *pEventData;  // capture run mode
	}
	return TRUE;
}

STATE_DEFINE(StandBy, NoEventData)
{
	if((stat_t2.current_state==ST_IDLE) || (PureWaterControlObj.run_mode == RINSE) || PureWaterControlObj.run_mode ==SERVRUN) {
		SM_InternalEvent(ST_CHECK_FEED_WATER, NULL); // immediate next state as came from Ideal or rinsing or service run
	}else{
		if(stat_t2.current_state != ST_STANDBY){
			execute_safe_stop();	// was running, stop once
		}
		stat_t2.current_state=ST_STANDBY;
		stat_t2.progressTime=0;

		//	check to start production
		if(is_production_allowed()){
			SM_InternalEvent(ST_CHECK_FEED_WATER, NULL); // next state
		}
	}
}

EXIT_DEFINE(StandBy)
{
	// Action only on the way to the next step. On a stop nothing may be switched on.
	if(self->newState != ST_CHECK_FEED_WATER) return;

	init_t2_output(TRUE);			// output initialized
	init_t2_input(TRUE);			// input initialized

	// switch on feed water pressure pump for given time if configured
	if(PureWaterControlObj.FeedWaterPressurePumpID != MAX_DO){			//External Pump (P1)
		lDO_ON(PureWaterControlObj.FeedWaterPressurePumpID);
	}

	if(PureWaterControlObj.FeedWaterPressureSensorID != SENSOR_MAX){ //External pressure sensor
		stat_t2.progressTime=PureWaterControlObj.pressureBuildTime;		// 0-10 mins
	}else{
		stat_t2.progressTime=0;
	}
}

/***********************************************************/
//         ST_CHECK_FEED_WATER -> wait for pressure build
/***********************************************************/
STATE_DEFINE(CheckFeedWater, NoEventData)
{
	stat_t2.current_state=ST_CHECK_FEED_WATER;

	if(stat_t2.progressTime >= TYPE_2_REFRESH_DELAY)
		stat_t2.progressTime -= TYPE_2_REFRESH_DELAY;
	else
		stat_t2.progressTime = 0; // pressure build time may be 0

	if (!(stat_t2.error & T2_GOOD_FEEDWATER)){
		//		if (stat_t2.progressTime==0){
		//sensor is configured
		if(PureWaterControlObj.FeedWaterPressureSensorID != SENSOR_MAX){
			if(!lSENSOR_Read(PureWaterControlObj.FeedWaterPressureSensorID)){ // feed water error goto ideal
				if (stat_t2.progressTime==0){
					stat_t2.error|=T2_NO_FEEDWATER;
					SM_InternalEvent(ST_IDLE, NULL); // ideal on error
				}
			}else{
				stat_t2.error|=T2_GOOD_FEEDWATER;
				stat_t2.progressTime=GOOD_FEEDWATER_MESSAGE_TIME; //constant
			}
		}else{
			stat_t2.progressTime=0;
			SM_InternalEvent(ST_RINSING, NULL); // next stage on sensor not configured
		}
		//		}
	}else if (stat_t2.progressTime==0){
		SM_InternalEvent(ST_RINSING, NULL); // next stage on ok
	}

}

EXIT_DEFINE(CheckFeedWater)
{
	stat_t2.error&=~T2_GOOD_FEEDWATER;
	// Action only on the way to the next step. On a stop nothing may be switched on.
	if(self->newState != ST_RINSING) return;

	// feed water valve on
	if(stat_t2.error == T2_NO_ERROR){
		if(PureWaterControlObj.FeedwaterValveID != MAX_DO){   //Feedwater solenoid valve (SV1)
			// switch on RO feed water valve
			stat_t2.progressTime=RO_PUMP_ON_WAIT_TIME; // constant
			lDO_ON(PureWaterControlObj.FeedwaterValveID);
		}
	}
}
/***********************************************************/
//         ST_RINSING -> wait for start rinsing
/***********************************************************/
STATE_DEFINE(Rinsing, NoEventData)
{
	stat_t2.current_state=ST_RINSING;

	if (stat_t2.progressTime==0){
		SM_InternalEvent(ST_DIVERSION, NULL); // next stage
	}else{
		stat_t2.progressTime -= TYPE_2_REFRESH_DELAY;
	}
}

EXIT_DEFINE(Rinsing)
{
	// Action only on the way to the next step. On a stop nothing may be switched on.
	if(self->newState != ST_DIVERSION) return;

	if(PureWaterControlObj.RO_PumpID != MAX_VERIABLE_SPEED_CHANNELS){	// P2 RO pump
		lSET_VEROABLE_OUT_SPEED(PureWaterControlObj.RO_PumpID, PureWaterControlObj.RO_PumpID_percent);
	}

	if(PureWaterControlObj.RinsingValveID != MAX_DO){	//concentrate solenoid valve (SV2)
		stat_t2.progressTime=PureWaterControlObj.rinsingValveOnTime;   // 1min time
		lDO_ON(PureWaterControlObj.RinsingValveID);
	}
}
/***********************************************************/
//         ST_DIVERSION -> wait for start diversion
/***********************************************************/
STATE_DEFINE(Diversion, NoEventData)
{
	stat_t2.current_state=ST_DIVERSION;

	if (stat_t2.progressTime==0){
		// if mode is rinsing -> goto standby with safe switch off
		if(PureWaterControlObj.run_mode == RINSE){
			SM_InternalEvent(ST_IDLE, NULL); // next stage
		}else{
			SM_InternalEvent(ST_PERMEATE, NULL); // next stage
		}
	}else{
		stat_t2.progressTime -= TYPE_2_REFRESH_DELAY;
	}
}

EXIT_DEFINE(Diversion)
{
	// Action only on the way to the next step. On a stop nothing may be switched on.
	if(self->newState != ST_PERMEATE) return;

	if(PureWaterControlObj.RinsingValveID != MAX_DO){ //concentrate solenoid valve (SV2)
		lDO_OFF(PureWaterControlObj.RinsingValveID);
	}

	if(PureWaterControlObj.DiversionValveID != MAX_DO){		 //time RO Permeate Dump valves (SV3)
		stat_t2.progressTime=PureWaterControlObj.diverValveOnTime; // 3 min time
		lDO_ON(PureWaterControlObj.DiversionValveID);
	}
}
/***********************************************************/
//         ST_PERMEATE -> wait for start production
/***********************************************************/
STATE_DEFINE(Permeate, NoEventData)
{
	stat_t2.current_state=ST_PERMEATE;

	// check pressure pressure sensor (PT1).
	if( PureWaterControlObj.RO_PressureSensorID != MAX_PRESSURE_COUNT){
		//1. update status
		if(get_pressure() < PureWaterControlObj.RO_AcceptPressureMin){
			stat_t2.error |= T2_UNDERPREESSURE;
			stat_t2.error &= ~T2_OVERPREESSURE;
		}else if(get_pressure() > PureWaterControlObj.RO_AcceptPressureMax){
			stat_t2.error &= ~T2_UNDERPREESSURE;
			stat_t2.error |= T2_OVERPREESSURE;
		}else{
			stat_t2.error &= ~T2_UNDERPREESSURE;
			stat_t2.error &= ~T2_OVERPREESSURE;
		}
	}

	if (stat_t2.progressTime==0){
		//2. if pressure not ok till timeout , system standby
		if((stat_t2.error & T2_UNDERPREESSURE)||(stat_t2.error & T2_OVERPREESSURE)){
			SM_InternalEvent(ST_IDLE, NULL);
		}else{
			SM_InternalEvent(ST_PRODUCTION, NULL); // next stage
		}
	}else{
		stat_t2.progressTime -= TYPE_2_REFRESH_DELAY;
	}
}

EXIT_DEFINE(Permeate)
{
	// Action only on the way to the next step. On a stop nothing may be switched on.
	if(self->newState != ST_PRODUCTION) return;

	if(PureWaterControlObj.EDIValveID != MAX_DO){		// EDI Feed solenoid valve (SV4)
		lDO_ON(PureWaterControlObj.EDIValveID);
	}
	if(PureWaterControlObj.DiversionValveID != MAX_DO){   //time RO Permeate Dump valves (SV3)
		lDO_OFF(PureWaterControlObj.DiversionValveID);
	}
}
/***********************************************************/
//         ST_PRODUCTION -> monitor production
/***********************************************************/
STATE_DEFINE(Production, NoEventData)
{
	stat_t2.current_state=ST_PRODUCTION;

	if(PureWaterControlObj.FlowMeterID < MAX_FLOW_COUNT){

		if(get_flow_rate_status(PureWaterControlObj.FlowMeterID) == UNDER_FLOW){
			stat_t2.error |=T2_UNDERFLOW;
			// switch off edi current (no requirement to switch off)
			if(PureWaterControlObj.EDI_current_ID!= MAX_VERIABLE_SPEED_CHANNELS){
				lSET_VEROABLE_OUT_SPEED(PureWaterControlObj.EDI_current_ID, 0);
			}
		}else{
			stat_t2.error &= ~ (T2_UNDERFLOW);
		}

		if(get_flow_rate_status(PureWaterControlObj.FlowMeterID) == OVER_FLOW){
			stat_t2.error |=T2_OVERFLOW;
			// switch off edi current (no requirement to switch off)
			if(PureWaterControlObj.EDI_current_ID!= MAX_VERIABLE_SPEED_CHANNELS){
				lSET_VEROABLE_OUT_SPEED(PureWaterControlObj.EDI_current_ID, 0);
			}
		}else{
			stat_t2.error &= ~ (T2_OVERFLOW);
		}
	}

	if(!(stat_t2.error & T2_UNDERFLOW)){
		// may need PID control to set the current
		if(PureWaterControlObj.EDI_current_ID!= MAX_VERIABLE_SPEED_CHANNELS){
			lSET_VEROABLE_OUT_SPEED(PureWaterControlObj.EDI_current_ID, PureWaterControlObj.EDI_current_percent);
		}
	}
}

EXIT_DEFINE(Production)
{
	stat_t2.error &= ~ (T2_UNDERFLOW+T2_OVERFLOW);
}
/***********************************************************/

