/*****************************************************************************
*Module name                     :   measurelevel.h
*Module ID                       : 1
*Purpose of the module           :  Header file for measurelevel.c 
*Author/s                        :   Rahul Mhatre
*Date written                    :   01/01/2018
*Modification History
    >   Revision                :
    >   Purpose of Modification :
    >   Modification details    :
    >   Modified date           :
    >   Modified by             :
*****************************************************************************/
#ifndef __LEVEL_h__
#define __LEVEL_h__

#include "freeRTOS.h"
#include "timers.h"
#include "stdint.h"

#define level_check_DONE_TIMER_PERIOD_MS     	pdMS_TO_TICKS( 2500) //update rate

enum lvlCalRegId{LVL_EMPTY=0, LVL_FULL, LVL_START, LVL_MAX, LVL_MIN, TANK_FULL_LTRS, LVL_TYPE, MAX_LVL_PARA};

////level pv
//#define REG_INPUT_START_LVL 300
//#define REG_INPUT_NREGS_LVL 4
//extern float uiLevel_pv_[];
//
////level set points
//#define REG_HOLD_START_LVL 300
//#define REG_HOLD_NREGS_LVL 7
//extern unsigned short int uiLevel_cal[];
//
////level calibration
//#define REG_HOLD_START_CAL_LVL 307
//#define REG_HOLD_NREGS_CAL_LVL 3
//extern unsigned short int current_lvl_count;

void calibrate_level(unsigned short type, unsigned int count);


void init_level(void);																						
void vSwitchLevelCallback( TimerHandle_t xTimer );
void enable_level_measurment();
void disable_level_measurment();

uint8_t is_production_allowed();
uint8_t is_distrubution_allowed();


//void config_level_application(void);

//float get_current_level_percent(void);
//float get_current_level_liters(void);
//uint8_t get_production_status(void);
//uint8_t get_distrubution_status(void);

#endif
