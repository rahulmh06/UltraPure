/*****************************************************************************
*Module name                     :   conductivity.h

*Module ID                       :

*Purpose of the module           :  Header file for conductivity.c 

*Author/s                        :   Rahul Mhatre

*Date written                    :   14/04/2017

*Modification History
    >   Revision                :
    >   Purpose of Modification :
    >   Modification details    :
    >   Modified date           :
    >   Modified by             :

*****************************************************************************/
#ifndef __CONDUCTIVITY_h__
#define __CONDUCTIVITY_h__

#include "FreeRTOS.h"
#include "task.h"
#include "semphr.h"

//#define REG_INPUT_START_RESISTANCE    100
//#define REG_INPUT_NREGS_RESISTANCE    24
//extern float cell_res[];
//
//#define REG_INPUT_START_CONDUCTIVITY    124
//#define REG_INPUT_NREGS_CONDUCTIVITY    24
//extern float conductivity[];
//
//#define REG_INPUT_START_TEMPERATURE    148
//#define REG_INPUT_NREGS_TEMPERATURE    16
//extern float temperature[];
//
//#define REG_HOLD_START_CELL_CONST   100
//#define REG_HOLD_NREGS_CELL_CONST   24
//extern float cell_constant[];
//
//#define REG_HOLD_START_REF_REG    124
//#define REG_HOLD_NREGS_REF_REG    12
//extern uint32_t cal_res[];
//
//#define REG_HOLD_START_RTD_REF_REG    154
//#define REG_HOLD_NREGS_RTD_REF_REG    2
//extern uint32_t calibration_res;
//
//
//#define REG_HOLD_START_TEMP_OFFET    136
//#define REG_HOLD_NREGS_TEMP_OFFET    12
//extern float temperature_offset[];
//
//#define REG_HOLD_START_TEMP_COMP    148
//#define REG_HOLD_NREGS_TEMP_COMP    6
//extern uint8_t temp_comp[];


uint32_t ulconductivity_initialise(void);

extern int32_t enable_conductivity_cell(unsigned int cellId);
extern int32_t disable_conductivity_cell(unsigned int cellID);
extern int32_t enable_temperature_comp(unsigned int cellID);
extern int32_t disable_temperature_comp(unsigned int cellID);
extern int32_t enable_display_conductivity_temperature(unsigned int cellID);
extern int32_t disable_display_conductivity_temperature(unsigned int cellID);

extern int32_t calibrate_conductivity_constant(unsigned int cellId, unsigned int value);
extern int32_t set_cell_ref_resistance(unsigned int refResId, unsigned int value);
extern int32_t set_temperature_ref_resistance(unsigned int refResId, unsigned int value);


//void enable_conductivity_cell(int lvlId);
//void disable_conductivity_cell(int lvlId);


#endif
