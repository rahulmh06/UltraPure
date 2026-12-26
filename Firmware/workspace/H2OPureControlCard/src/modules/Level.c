/*****************************************************************************
 *Module name                     : measurelevel.c
 *Module ID                       : 1
 *Purpose of the module           : measure the liquid level in tank.
 *Author/s                        :   Rahul Mhatre
 *Date written                    :   01/01/2018
 *Modified on 										 :
 *Modification History
		>   Revision                :
		>   Purpose of Modification :
		>   Modification details    :
		>   Modified date           :
		>   Modified by             :
 *****************************************************************************/

/*****************************************************************************/
//include 
/*****************************************************************************/
#include "level.h"
#include "AMS5915.h"
#include "status_indicator.h"
#include "uart.h"
#include "utility.h"

/*****************************************************************************/
//constant
/*****************************************************************************/
#define TRUE 1
#define FALSE 0

unsigned int uiLevel_pv_=0;

enum lvlType{DISABLED=0, PRESSURE_SENCE};
unsigned short int uiLevel_cal[MAX_LVL_PARA]={2425, 13878, 80, 90, 10, 50, PRESSURE_SENCE}; //set points

unsigned short int current_lvl_count;

uint8_t vrLvlResultBuffer[]={'P', 'L', '0', '1', '|', '5', '5', '0','|', '5', '0', '0', '0','|'};
// 2 digit id, '|', 3 digit %lvl*10, '|', 4 digit lit lvl *10, '|'

uint8_t enable_level=FALSE, allow_production=FALSE, allow_distribution=FALSE; // control variables



void update_level_to_pc(unsigned int sampID);
/******************************************************************************/
void enable_level_measurment()
{
	enable_level=TRUE;
}

void disable_level_measurment()
{
	enable_level=FALSE;

	allow_production=FALSE;
	allow_distribution=FALSE;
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
void init_level(void)
{
	// get data from eeprom
	uiLevel_cal[LVL_EMPTY]=2425; 	// calibration count 0%
	uiLevel_cal[LVL_FULL]=13878;	// calibration count 100%
	current_lvl_count=0;
	uiLevel_cal[LVL_START]=800;  // start production % * 10
	uiLevel_cal[LVL_MAX]=900; 	// stop production % * 10
	uiLevel_cal[LVL_MIN]=100; 	// stop distribution % * 10

	uiLevel_cal[TANK_FULL_LTRS] = 500; // liters *10

	allow_production=FALSE;
	allow_distribution=FALSE;
}

/*********************************************************************************/
void calibrate_level(unsigned short type, unsigned int count)
{
	if(type >= MAX_LVL_PARA){return;}

	switch(type){
	case LVL_EMPTY:
		if(count!=0){
			uiLevel_cal[LVL_EMPTY] = count;
		}else{
			uiLevel_cal[LVL_EMPTY] = current_lvl_count;
		}
		break;
	case LVL_FULL:
		if(count!=0){
			uiLevel_cal[LVL_FULL] = count;
		}else{
			uiLevel_cal[LVL_FULL] = current_lvl_count;
		}
		break;
	case LVL_START:
	case LVL_MAX:
	case LVL_MIN:
	case TANK_FULL_LTRS:
		uiLevel_cal[type] = count;
		break;
	default:
		break;
	}
}

/******************************************************************************
 ** Function name:        vSwitchLevelCallback
 **
 ** Descriptions:        update level control handler
 **
 ** parameters:            None
 ** Returned value:        None
 **
 ******************************************************************************/
void vSwitchLevelCallback( TimerHandle_t xTimer )
{
	static int32_t status_level =1;

	if(enable_level == FALSE){return;}

	status_level ^= 0x01;
	(status_level)? lLED_ON(LED5): lLED_OFF(LED5);

	//1. read pressure
	current_lvl_count = read_pressure();

	//2. convert to level in percent
	//uiLevel_pv_= (uiLevel_cal[LVL_FULL] - uiLevel_cal[LVL_EMPTY])*0.01*current_lvl_count;
	//uiLevel_pv_= (uiLevel_cal[LVL_FULL] - uiLevel_cal[LVL_EMPTY])*0.1*(current_lvl_count-uiLevel_cal[LVL_EMPTY]); // %*10
	uiLevel_pv_=((current_lvl_count-uiLevel_cal[LVL_EMPTY]) *1000.0)/(uiLevel_cal[LVL_FULL] - uiLevel_cal[LVL_EMPTY]);

	//3. update production status
	if(uiLevel_pv_ <= uiLevel_cal[LVL_START]){ allow_production=TRUE;	}
	else if(uiLevel_pv_ >= uiLevel_cal[LVL_MAX]){allow_production=FALSE; }

	//4. update distribution status
	if(uiLevel_pv_ <= uiLevel_cal[LVL_MIN]){ allow_distribution=FALSE; }
	else if(uiLevel_pv_ >= uiLevel_cal[LVL_START]){ allow_distribution=TRUE; }

	//5. update to pc
	update_level_to_pc(1);
}


void update_level_to_pc(unsigned int sampID)
{
	int ptr =5;

	if(uiLevel_pv_> 999) uiLevel_pv_ = 999;
	ptr += intToStr((int)(uiLevel_pv_),(char*)&vrLvlResultBuffer[ptr], 0);
	vrLvlResultBuffer[ptr++] ='|';
	ptr += intToStr((int)(uiLevel_cal[TANK_FULL_LTRS]),(char*)&vrLvlResultBuffer[ptr], 0);
	vrLvlResultBuffer[ptr++] ='|';

	sendMsgToPC((uint8_t*)&vrLvlResultBuffer[0], ptr, 15);
}

/******************************************************************************/

/******************************************************************************
 ** Function name:        	get_current_level_percent()
 **
 ** Descriptions:        	returns current level in percent
 **
 ** parameters:            None
 ** Returned value:        None
 **
 ******************************************************************************/
//float get_current_level_percent()
//{
//	return uiLevel_pv_[LVL_PV_PERCENT];
//}

/******************************************************************************
 ** Function name:        	get_current_level_liters()
 **
 ** Descriptions:        	returns current level in liters
 **
 ** parameters:            None
 ** Returned value:        None
 **
 ******************************************************************************/
//float get_current_level_liters()
//{
//	return uiLevel_pv_[LVL_PV_LTRS];
//}

/******************************************************************************
 ** Function name:        	get_production_status()
 **
 ** Descriptions:        	returns  true if production can be started
 **
 ** parameters:            None
 ** Returned value:        None
 **
 ******************************************************************************/
uint8_t is_production_allowed()
{
	return allow_production;
}

/******************************************************************************
 ** Function name:        	get_distrubution_status()
 **
 ** Descriptions:        	returns  true if distrubution can be started
 **
 ** parameters:            None
 ** Returned value:        None
 **
 ******************************************************************************/
uint8_t is_distrubution_allowed()
{
	return allow_distribution;
}
/******************************************************************************/

