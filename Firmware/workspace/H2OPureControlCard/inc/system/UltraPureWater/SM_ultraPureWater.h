#ifndef _SM_ULTRA_PUREWATER_H
#define _SM_ULTRA_PUREWATER_H

#include "DataTypes.h"
#include "StateMachine.h"

#define type_1_IndicatorTIMER_PERIOD_MS     pdMS_TO_TICKS(1000)
#define TYPE_1_REFRESH_DELAY 250


// Declare the private instance of state machine
SM_DECLARE(UltraPureWaterSM)

//void init_PureWaterSM(void);

BOOL CFG_IsPollActive_t1(void);


typedef enum {T1_STOP=0, T1_RINSING, T1_PRODUCTION, T1_UNDEFINED=0xff} T1_RUN_MODE;

typedef struct
{
	unsigned short current_state;
	unsigned short nxt_state;
	unsigned short progressTime;

	BOOL check_pressure;
}t1_status;

extern t1_status stat_t1;

typedef struct
{
	BOOL pollActive;

	unsigned short run_mode;

	unsigned short dispenceCount;
	unsigned short ReserculationRunTime;
	unsigned short ReserculationPauseTime;
	unsigned short RinsingOnTime;

	// output control Id
	unsigned short TankPumpID;
	unsigned short FeedwaterValveID;
	unsigned short UltraPurePumpID;
	unsigned short UVLightID;
	unsigned short RinsingValveID;
	unsigned short productValveID;

//	// input check
//	unsigned short FeedWaterPressureSensorID;
//
//
} UltraPureWaterControl;

extern UltraPureWaterControl UltraPureWaterControlObj; // state machine data object









#endif // _SM_PUREWATER_H
