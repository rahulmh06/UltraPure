#ifndef _SM_PUREWATER_H
#define _SM_PUREWATER_H

#include "DataTypes.h"
#include "StateMachine.h"

#define type_2_IndicatorTIMER_PERIOD_MS     pdMS_TO_TICKS(1000)
#define TYPE_2_REFRESH_DELAY 250


// Declare the private instance of state machine
SM_DECLARE(PureWaterSM)

void init_PureWaterSM(void);

// state machine events (defined in SM_PureWater.c)
EVENT_DECLARE(CFG_Start, NoEventData)
EVENT_DECLARE(CFG_Cancel, NoEventData)
EVENT_DECLARE(CFG_Poll, NoEventData)

BOOL CFG_IsPollActive(void);


typedef enum {STOP=0, RINSING, PRODUCTION, UNDEFINED=0xff} RUN_MODE;

typedef struct
{
	unsigned short current_state;
	unsigned short nxt_state;
	unsigned short progressTime;

	BOOL check_pressure;
}t2_status;

extern t2_status stat_t2;

typedef struct
{
	BOOL pollActive;

	RUN_MODE run_mode;

	unsigned short rinsingValveOnTime;
	unsigned short diverValveOnTime;
	unsigned short pressureBuildTime;
	unsigned short diverValveOffTime;

	// output control Id
	unsigned short FeedWaterPressurePumpID;
	unsigned short FeedwaterValveID;
	unsigned short RO_PumpID;
	unsigned short RinsingValveID;

	unsigned short DiversionValveID;

	unsigned short PermeateValveID;

	unsigned short EDIValveID;

	// input check
	unsigned short FeedWaterPressureSensorID;


} PureWaterControl;

extern PureWaterControl PureWaterControlObj; // state machine data object









#endif // _SM_PUREWATER_H
