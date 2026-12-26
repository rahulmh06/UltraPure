#include "SM_PureWater.h"
#include "StateMachine.h"
#include "output_controller.h"
#include "input.h"
#include "fb_allocator.h"
#include "task.h"
#include "uart.h"
#include "utility.h"
#include "level.h"

#define START_WARMUP_TIME 3000   //warm up time after start.

// Define private instance of PureWaterControl state machine
PureWaterControl PureWaterControlObj; // state machine data object
SM_DEFINE(PureWaterSM, &PureWaterControlObj)
t2_status stat_t2;

// State enumeration order must match the order of state
// method entries in the state map
enum States
{
	ST_IDLE=0,
	ST_COMPLETED,
	ST_FAILED,

	ST_START_PUREWATER,
	ST_WAIT_FOR_START_PUREWATER,

	ST_BUILD_PRESSURE,
	ST_RINSING,
	ST_DIVERSION,
	ST_PERMEATE,

	ST_PRODUCTION,
	ST_WAIT_FOR_PRODUCTION,

	ST_MAX_STATES
};

// --------------------------------------------
// State machine state functions
//---------------------------------------------
// ideal state------------------
STATE_DECLARE(Idle, NoEventData)

// successfully completed state------------
STATE_DECLARE(Completed, NoEventData)

//failed state-----------------------------
STATE_DECLARE(Failed, NoEventData)

//start state------------------------------
GUARD_DECLARE(StartPureWater, RUN_MODE)
STATE_DECLARE(StartPureWater, RUN_MODE)

// wait state------------------------------
STATE_DECLARE(WaitForStartPureWater, NoEventData)
EXIT_DECLARE(WaitForStartPureWater)

//pressure build------------------------------
STATE_DECLARE(BuildPressure, NoEventData)
ENTRY_DECLARE(BuildPressure, NoEventData)

//rinsing state-----------------------------
GUARD_DECLARE(Rinsing, NoEventData)
ENTRY_DECLARE(Rinsing, NoEventData)
STATE_DECLARE(Rinsing, NoEventData)

//diversion state------------------------
STATE_DECLARE(Diversion, NoEventData)
ENTRY_DECLARE(Diversion, NoEventData)

//permeate state-----------------------------
STATE_DECLARE(Permeate, NoEventData)

//production stare--------------------------
STATE_DECLARE(Production, NoEventData)

// wait for production complete state------------------------------
STATE_DECLARE(WaitForProduction, NoEventData)
EXIT_DECLARE(WaitForProduction)
//STATE_DECLARE(Production, NoEventData)

// --------------------------------------------------------------------
// State map to define state function order
// --------------------------------------------------------------------
BEGIN_STATE_MAP_EX(PureWaterControl)
STATE_MAP_ENTRY_EX(ST_Idle)

STATE_MAP_ENTRY_EX(ST_Completed)
STATE_MAP_ENTRY_EX(ST_Failed)

STATE_MAP_ENTRY_ALL_EX((SM_StateFunc)ST_StartPureWater, (SM_GuardFunc)GD_StartPureWater, 0, 0)

STATE_MAP_ENTRY_ALL_EX(ST_WaitForStartPureWater, 0, 0, EX_WaitForStartPureWater)

STATE_MAP_ENTRY_ALL_EX(ST_BuildPressure, 0, EN_BuildPressure, 0)

STATE_MAP_ENTRY_ALL_EX(ST_Rinsing, GD_Rinsing, EN_Rinsing, 0)

STATE_MAP_ENTRY_ALL_EX(ST_Diversion, 0, EN_Diversion, 0)

STATE_MAP_ENTRY_EX(ST_Permeate)

STATE_MAP_ENTRY_EX(ST_Production)
STATE_MAP_ENTRY_ALL_EX(ST_WaitForProduction, 0, 0, EX_WaitForProduction)


END_STATE_MAP_EX(PureWaterControl)
// --------------------------------------------------------------------

//set sm start external event
EVENT_DEFINE(CFG_Start, NoEventData)
{
	BEGIN_TRANSITION_MAP   							// - Current State -
	TRANSITION_MAP_ENTRY(ST_START_PUREWATER)        // ST_IDLE
	TRANSITION_MAP_ENTRY(CANNOT_HAPPEN)             // ST_COMPLETED
	TRANSITION_MAP_ENTRY(CANNOT_HAPPEN)             // ST_FAILED

	TRANSITION_MAP_ENTRY(EVENT_IGNORED)             // ST_START_PUREWATER
	TRANSITION_MAP_ENTRY(EVENT_IGNORED)             //ST_WAIT_FOR_START_PUREWATER

	TRANSITION_MAP_ENTRY(EVENT_IGNORED)             // ST_BUILD_PRESSURE
	TRANSITION_MAP_ENTRY(EVENT_IGNORED)             // ST_RINSING
	TRANSITION_MAP_ENTRY(EVENT_IGNORED)             // ST_DIVERSION
	TRANSITION_MAP_ENTRY(EVENT_IGNORED)             // ST_PERMEATE

	TRANSITION_MAP_ENTRY(EVENT_IGNORED)             // ST_PRODUCTION
	TRANSITION_MAP_ENTRY(EVENT_IGNORED)             // ST_WAIT_FOR_PRODUCTION

	END_TRANSITION_MAP(PureWaterControl, pEventData)
}

//set sm cancel external event
EVENT_DEFINE(CFG_Cancel, NoEventData)
{
	BEGIN_TRANSITION_MAP							// - Current State -
	TRANSITION_MAP_ENTRY(EVENT_IGNORED)  			// ST_IDLE

	TRANSITION_MAP_ENTRY(ST_IDLE)  					// ST_COMPLETED
	TRANSITION_MAP_ENTRY(ST_IDLE)      				// ST_FAILED

	TRANSITION_MAP_ENTRY(ST_IDLE)                 	// ST_START_PUREWATER
	TRANSITION_MAP_ENTRY(ST_IDLE)             		//ST_WAIT_FOR_START_PUREWATER

	TRANSITION_MAP_ENTRY(ST_IDLE)             		// ST_START_PRESSURE
	TRANSITION_MAP_ENTRY(ST_IDLE)             		// ST_RINSING
	TRANSITION_MAP_ENTRY(ST_IDLE)             		// ST_DIVERSION
	TRANSITION_MAP_ENTRY(ST_IDLE)             		// ST_PERMEATE

	TRANSITION_MAP_ENTRY(ST_IDLE)             		// ST_PRODUCTION
	TRANSITION_MAP_ENTRY(ST_IDLE)             		// ST_WAIT_FOR_PRODUCTION

	END_TRANSITION_MAP(PureWaterControl, pEventData)
}

//set sm poll external event
EVENT_DEFINE(CFG_Poll, NoEventData)
{
	BEGIN_TRANSITION_MAP                            		// - Current State -
	TRANSITION_MAP_ENTRY(EVENT_IGNORED)             		// ST_IDLE
	TRANSITION_MAP_ENTRY(EVENT_IGNORED)             		// ST_COMPLETED
	TRANSITION_MAP_ENTRY(EVENT_IGNORED)             		// ST_FAILED

	TRANSITION_MAP_ENTRY(ST_WAIT_FOR_START_PUREWATER)       // ST_START_PUREWATER
	TRANSITION_MAP_ENTRY(ST_WAIT_FOR_START_PUREWATER) 		//ST_WAIT_FOR_START_PUREWATER

	TRANSITION_MAP_ENTRY(ST_WAIT_FOR_START_PUREWATER)       // ST_START_PRESSURE
	TRANSITION_MAP_ENTRY(ST_WAIT_FOR_START_PUREWATER)       // ST_RINSING
	TRANSITION_MAP_ENTRY(ST_WAIT_FOR_START_PUREWATER)       // ST_DIVERSION
	TRANSITION_MAP_ENTRY(ST_WAIT_FOR_START_PUREWATER)       // ST_PERMEATE

	TRANSITION_MAP_ENTRY(ST_WAIT_FOR_PRODUCTION)            // ST_PRODUCTION
	TRANSITION_MAP_ENTRY(ST_WAIT_FOR_PRODUCTION)            // ST_WAIT_FOR_PRODUCTION

	END_TRANSITION_MAP(PureWaterControl, pEventData)
}

/***********************************************************/
//         polling control
/***********************************************************/
static void StartPoll(unsigned short nxt_state)
{
	stat_t2.nxt_state = nxt_state;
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
	ALLOC_Init();

	PureWaterControlObj.run_mode=STOP;
	PureWaterControlObj.pollActive=FALSE;
	PureWaterControlObj.rinsingValveOnTime=0;
	PureWaterControlObj.diverValveOnTime=0;
	PureWaterControlObj.pressureBuildTime=0;
	PureWaterControlObj.diverValveOffTime=0;

	PureWaterControlObj.FeedWaterPressurePumpID=MAX_DO;
	PureWaterControlObj.FeedwaterValveID=MAX_DO;
	PureWaterControlObj.RO_PumpID=MAX_DO;
	PureWaterControlObj.RinsingValveID=MAX_DO;
	PureWaterControlObj.DiversionValveID=MAX_DO;
	PureWaterControlObj.PermeateValveID=MAX_DO;
	PureWaterControlObj.EDIValveID=MAX_DO;

	PureWaterControlObj.FeedWaterPressureSensorID=MAXINPUTS;

	stat_t2.current_state=ST_IDLE;
	stat_t2.nxt_state=ST_IDLE;
	stat_t2.progressTime=0;

	//	ALLOC_Term(); // on exit sm
}

void init_t2_output(BOOL enable)
{
	if(enable == FALSE){
		//set all output to low + disable all output
		lDO_OFF(PureWaterControlObj.FeedWaterPressurePumpID);
		lDO_disable(PureWaterControlObj.FeedWaterPressurePumpID);
		lDO_OFF(PureWaterControlObj.FeedwaterValveID);
		lDO_disable(PureWaterControlObj.FeedwaterValveID);
		lDO_OFF(PureWaterControlObj.RO_PumpID);
		lDO_disable(PureWaterControlObj.RO_PumpID);
		lDO_OFF(PureWaterControlObj.RinsingValveID);
		lDO_disable(PureWaterControlObj.RinsingValveID);
		lDO_OFF(PureWaterControlObj.DiversionValveID);
		lDO_disable(PureWaterControlObj.DiversionValveID);
		lDO_OFF(PureWaterControlObj.PermeateValveID);
		lDO_disable(PureWaterControlObj.PermeateValveID);
		lDO_OFF(PureWaterControlObj.EDIValveID);
		lDO_disable(PureWaterControlObj.EDIValveID);
	}else{
		//enable all output
		lDO_enable(PureWaterControlObj.FeedWaterPressurePumpID);
		lDO_enable(PureWaterControlObj.FeedwaterValveID);
		lDO_enable(PureWaterControlObj.RO_PumpID);
		lDO_enable(PureWaterControlObj.RinsingValveID);
		lDO_enable(PureWaterControlObj.DiversionValveID);
		lDO_enable(PureWaterControlObj.PermeateValveID);
		lDO_enable(PureWaterControlObj.EDIValveID);
	}
}

void init_t2_input(BOOL enable)
{
	if(enable == FALSE){
		lDI_disable(PureWaterControlObj.FeedWaterPressureSensorID);
	}else{
		lDI_enable(PureWaterControlObj.FeedWaterPressureSensorID);
	}
}

/***********************************************************/
//         ST_IDLE
/***********************************************************/
STATE_DEFINE(Idle, NoEventData)
{
	stat_t2.current_state=ST_IDLE;
	stat_t2.nxt_state=ST_IDLE;
	stat_t2.progressTime=0;
	stat_t2.check_pressure=FALSE;

	StopPoll();

	// switch off all the controls
	init_t2_output(FALSE);
	init_t2_input(FALSE);

	PureWaterControlObj.run_mode = STOP;

}

/***********************************************************/
//         ST_COMPLETED
/***********************************************************/
STATE_DEFINE(Completed, NoEventData)
{
	stat_t2.current_state=ST_COMPLETED;
	stat_t2.progressTime=0;

	SM_InternalEvent(ST_IDLE, NULL);
}
/***********************************************************/
//         ST_FAILED
/***********************************************************/
STATE_DEFINE(Failed, NoEventData)
{
	stat_t2.current_state=ST_FAILED;
	stat_t2.progressTime=0;

	SM_InternalEvent(ST_IDLE, NULL);
}  
/***********************************************************/
//         ST_START_PUREWATER
/***********************************************************/
// Guard condition to determine whether StartPureWater state is in progress.
GUARD_DEFINE(StartPureWater, RUN_MODE)
{
	stat_t2.current_state=ST_START_PUREWATER;
	stat_t2.progressTime=0;

	//stop is allowed in all states
	// all other are ignored if not in stop condition

	if ((*pEventData == STOP)||(PureWaterControlObj.run_mode == STOP ))
		return TRUE;    // event to stop or sm is stopped so ready to start.
	else
		return FALSE;   // sm running. Can't change / restart.
}

// Start the SM.
STATE_DEFINE(StartPureWater, RUN_MODE)
{
	stat_t2.current_state=ST_START_PUREWATER;
	stat_t2.progressTime=START_WARMUP_TIME;


	PureWaterControlObj.run_mode = *pEventData;
	if(PureWaterControlObj.run_mode != STOP){
		init_t2_output(TRUE);
		init_t2_input(TRUE);

		// waiting start warm up
		StartPoll(ST_BUILD_PRESSURE);
	}
}

/***********************************************************/
//         ST_WAIT_FOR_START_PUREWATER
/***********************************************************/
// wait to proceed
STATE_DEFINE(WaitForStartPureWater, NoEventData)
{
	// wait till time over
	if (stat_t2.progressTime==0){
		SM_InternalEvent(stat_t2.nxt_state, NULL);
	}else if (stat_t2.progressTime <= TYPE_2_REFRESH_DELAY){
		stat_t2.progressTime = 0; // don't wrap below zero
	}else{
		stat_t2.progressTime -= TYPE_2_REFRESH_DELAY;
	}
}

EXIT_DEFINE(WaitForStartPureWater)
{
	// wait over, stop polling
	StopPoll();
}

/***********************************************************/
//         ST_BUILD_PRESSURE
/***********************************************************/
// wait for pressure building
STATE_DEFINE(BuildPressure, NoEventData)
{
	stat_t2.current_state=ST_BUILD_PRESSURE;
	stat_t2.progressTime=PureWaterControlObj.pressureBuildTime;

	if(PureWaterControlObj.FeedWaterPressureSensorID == MAXINPUTS){ // sensor not configured
		SM_InternalEvent(ST_RINSING, NULL); // next stage
	}else{
		StartPoll(ST_RINSING);
	}
}

ENTRY_DEFINE(BuildPressure, NoEventData)
{
	stat_t2.current_state=ST_BUILD_PRESSURE;
	stat_t2.progressTime=PureWaterControlObj.pressureBuildTime;

	if(PureWaterControlObj.FeedWaterPressurePumpID != MAX_DO){
		// switch on external pump
		lDO_ON(PureWaterControlObj.FeedWaterPressurePumpID);
	}
}

/***********************************************************/
//         ST_RINSING
/***********************************************************/
// Start rinsing
STATE_DEFINE(Rinsing, NoEventData)
{
	stat_t2.current_state=ST_RINSING;
	stat_t2.progressTime=PureWaterControlObj.rinsingValveOnTime;

	StartPoll(ST_DIVERSION);
}

ENTRY_DEFINE(Rinsing, NoEventData)
{
	stat_t2.current_state=ST_RINSING;
	stat_t2.progressTime=PureWaterControlObj.rinsingValveOnTime;

	if(PureWaterControlObj.FeedwaterValveID != MAX_DO){
		// switch on RO feed water valve
		lDO_ON(PureWaterControlObj.FeedwaterValveID);
	}

	if(PureWaterControlObj.RO_PumpID != MAX_DO){
		// switch on RO pump valve
		lDO_ON(PureWaterControlObj.RO_PumpID);
	}

	if(PureWaterControlObj.RinsingValveID != MAX_DO){
		// switch on rinsing valve
		lDO_ON(PureWaterControlObj.RinsingValveID);
	}
}

GUARD_DEFINE(Rinsing, NoEventData)
{
	if(PureWaterControlObj.FeedWaterPressureSensorID != MAXINPUTS){ // sensor configured ?
		stat_t2.check_pressure=TRUE; // this will report error to pc in main loop
		if(!lSENSOR_Read(PureWaterControlObj.FeedWaterPressureSensorID)){ // pressure sensor error
			return FALSE;
		}
	}
	return TRUE;
}

/***********************************************************/
//         ST_DIVERSION
/***********************************************************/
// Start diversion
STATE_DEFINE(Diversion, NoEventData)
{
	stat_t2.current_state=ST_DIVERSION;
	stat_t2.progressTime=PureWaterControlObj.diverValveOnTime;

	if(PureWaterControlObj.run_mode==PRODUCTION){
		StartPoll(ST_PERMEATE);
	}else{
		SM_InternalEvent(ST_COMPLETED, NULL);
	}
}

ENTRY_DEFINE(Diversion, NoEventData)
{
	if(PureWaterControlObj.DiversionValveID != MAX_DO){
		// switch on diversion valve
		lDO_ON(PureWaterControlObj.DiversionValveID);
	}
}
/***********************************************************/
//         ST_PERMEATE
/***********************************************************/
// Start Permeate
STATE_DEFINE(Permeate, NoEventData)
{
	stat_t2.current_state=ST_PERMEATE;
	stat_t2.progressTime=PureWaterControlObj.diverValveOnTime;

	if(PureWaterControlObj.run_mode==PRODUCTION){
		StartPoll(ST_PRODUCTION);
	}else{
		SM_InternalEvent(ST_COMPLETED, NULL);
	}
}

/***********************************************************/
//         ST_PRODUCTION
/***********************************************************/
STATE_DEFINE(Production, NoEventData)
{
	stat_t2.current_state=ST_PRODUCTION;
	stat_t2.progressTime=0;

	if(is_production_allowed()){

		if(PureWaterControlObj.PermeateValveID != MAX_DO){
			// switch on permeate valve
			lDO_ON(PureWaterControlObj.PermeateValveID);
		}

	}

	StartPoll(ST_WAIT_FOR_PRODUCTION);
}

/***********************************************************/
//         ST_WAIT_FOR_PRODUCTION
/***********************************************************/
// wait to proceed
STATE_DEFINE(WaitForProduction, NoEventData)
{
	stat_t2.current_state=ST_WAIT_FOR_PRODUCTION;


	if(PureWaterControlObj.PermeateValveID != MAX_DO){
		if(is_production_allowed()){
			// switch on permeate valve
			lDO_ON(PureWaterControlObj.PermeateValveID);
			stat_t2.progressTime+=TYPE_2_REFRESH_DELAY;
		}else{
			stat_t2.progressTime+=0;
			lDO_OFF(PureWaterControlObj.PermeateValveID);
		}
	}
}

EXIT_DEFINE(WaitForProduction)
{
	// wait over, stop polling
	StopPoll();
}

/***********************************************************/
