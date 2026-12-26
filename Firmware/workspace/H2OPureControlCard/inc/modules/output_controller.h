/*****************************************************************************
*Module name                     :   output_controller.h
*Module ID                       : 
*Purpose of the module           :    
*Author/s                        :   Rahul Mhatre
*Date written                    :   01/01/2018
*Modification History
    >   Revision                :
    >   Purpose of Modification :
    >   Modification details    :
    >   Modified date           :
    >   Modified by             :
*****************************************************************************/
#ifndef __OUTPUT_CONTROLLER_H__
#define __OUTPUT_CONTROLLER_H__

#include "stdint.h"

#define MAX_DO 18

//#define RELAY_UNDEFINED 100

#define DO_1	0
#define DO_2	1
#define DO_3	2
#define DO_4	3
#define DO_5	4
#define DO_6	5
#define DO_7	6
#define DO_8	7
#define DO_9	8
#define DO_10	9
#define DO_11	10
#define DO_12	11
#define DO_13	12
#define DO_14	13
#define DO_15	14
#define DO_16	15
#define DO_17	16
#define DO_18	17




int32_t lDO_ON(int32_t num);
int32_t lDO_OFF(int32_t num);
int32_t lDO_enable(unsigned int id);
int32_t lDO_disable(unsigned int id);


//#define COIL_OUTPUT_START_RELAY 116
//#define COIL_OUTPUT_NREGS_RELAY 32
#define NO_OF_RELAY_BUF 4 // (32/8)
//extern unsigned char ucRegRelayBuf[];
//int32_t sync_relays_to_registers(void);
//
//
#define MAX_VERIABLE_SPEED_CHANNELS 4
#define VARIABLE_SPEED_OUT_1 0
#define VARIABLE_SPEED_OUT_2 1
#define VARIABLE_SPEED_OUT_3 2
#define VARIABLE_SPEED_OUT_4 3

int32_t lSET_VEROABLE_OUT_SPEED(int32_t num, uint32_t speed);
int32_t lAO_enable(unsigned int id);
int32_t lAO_disable(unsigned int id);

//
////level set points
//#define REG_HOLD_START_VERIABLE_SPEED_OUTPUT 500
//#define REG_HOLD_NREGS_VERIABLE_SPEED_OUTPUT 4
//extern unsigned short int uiveriable_speed_output[];
//int32_t lSET_VEROABLE_OUT_SPEED(int32_t num, uint32_t speed);
//int32_t update_veriable_output_speed(void);
//
//#define REG_HOLD_START_VERIABLE_SPEED_RELAY 504
//#define REG_HOLD_NREGS_VERIABLE_SPEED_RELAY 2
//extern unsigned short int veriable_speed_relay[2];
//int32_t lSET_RELAY_SPEED(uint32_t id, uint32_t speed);

#endif // __OUTPUT_CONTROLLER_H__
