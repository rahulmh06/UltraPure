#ifndef _SM_PUREWATER_H
#define _SM_PUREWATER_H

#include "DataTypes.h"
#include "StateMachine.h"

#define type_2_IndicatorTIMER_PERIOD_MS     pdMS_TO_TICKS(1000)
#define TYPE_2_REFRESH_DELAY 500 //250


// Declare the private instance of state machine
SM_DECLARE(PureWaterSM)

// state machine events (defined in SM_PureWater.c)
EVENT_DECLARE(CFG_Start, NoEventData)
EVENT_DECLARE(CFG_WaitStart, NoEventData)
EVENT_DECLARE(CFG_Cancel, NoEventData)
EVENT_DECLARE(CFG_Poll, NoEventData)

BOOL CFG_IsPollActive(void);


typedef enum {STOP=0x00, PRODUCTION=0x01, STOPRINSE=0x02, RINSE=0x04, STOPSERVRUN=0x08, SERVRUN=0x10, WAIT_RESTART=0x20, UNDEFINED=0xff} RUN_MODE;

typedef enum {T2_NO_ERROR=0x00, T2_NO_FEEDWATER=0x01, T2_GOOD_FEEDWATER=0x02, T2_UNDERFLOW=0x04, T2_OVERFLOW=0x08, T2_UNDERPREESSURE=0x10, T2_OVERPREESSURE=0x20, T2_BUSY=0x40, T2_UNDEFINED=0xff} RUN_ERROR;

typedef struct
{
	unsigned short current_state;
	RUN_ERROR error;
	unsigned int progressTime;
}t2_status;

extern t2_status stat_t2;

typedef struct
{
	BOOL pollActive;

	unsigned int run_mode;

	unsigned int rinsingValveOnTime;
	unsigned int diverValveOnTime;
	unsigned int pressureBuildTime;
	unsigned int diverValveOffTime;

	unsigned int recirculationONTime;
	unsigned int recirculationOffTime;

	// output control Id
	unsigned short FeedWaterPressurePumpID;
	unsigned short FeedwaterValveID;

	unsigned short RinsingValveID;

	unsigned short DiversionValveID;

	unsigned short PermeateValveID;

	unsigned short EDIValveID;

	unsigned short recirculationPumpID;
	unsigned short recirculationValveID;


	unsigned short RO_PumpID;
	unsigned int RO_PumpID_percent;

	unsigned short EDI_current_ID;
	unsigned int EDI_current_percent;

	unsigned short RO_PressureSensorID;
	unsigned int RO_AcceptPressureMin;
	unsigned int RO_AcceptPressureMax;
	unsigned int RO_PressureSafeToOff;

	// input check
	unsigned short FeedWaterPressureSensorID;
	unsigned short FlowMeterID;

} PureWaterControl;

extern PureWaterControl PureWaterControlObj; // state machine data object

void init_PureWaterSM();







#endif // _SM_PUREWATER_H
