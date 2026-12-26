/*****************************************************************************
*Module name                     :   gpio_intr.h

*Module ID                       :

*Purpose of the module           :  Header file for gpio_intr.c 

*Author/s                        :   Rahul Mhatre

*Date written                    :   15/04/2017

*Modification History
    >   Revision                :
    >   Purpose of Modification :
    >   Modification details    :
    >   Modified date           :
    >   Modified by             :

*****************************************************************************/
#ifndef __GPIO_INTR_h__
#define __GPIO_INTR_h__

#include "stdint.h"
#include "FreeRTOS.h"
//#include "semphr.h"

//#define DEBOUNCE_TIME_FOR_TRIGGER 10

enum inputEdge{FALLING_EDGE=0, RISING_EDGE, FALLING_RISING_EDGE, CHK_INPUT};
enum {DI_1=0, DI_2, DI_3, DI_4, DI_5, DI_6, DI_7, DI_8, DI_9, DI_10, MAXINPUTS};

//#define LEAK_1 DI_1 // fixed location
//#define LEAK_2 DI_2 // fixed location

#define SENSOR_MAX_INTERNAL 5

#define SENSOR_MAX 5
#define SENSOR_1 0
#define SENSOR_2 1
#define SENSOR_3 2
#define SENSOR_4 3
#define SENSOR_5 4

int32_t lDI_disable(int DI_Id);
int32_t lDI_enable(int DI_Id);

//#define SENSOR_UNDEFINED 100

// sensor input
//#define DISC_INPUT_START_SENSE 100
//#define DISC_INPUT_NREGS_SENSE 16
//#define NO_OF_SENSOR_BUF 2 // (16/8)
//extern unsigned char ucRegSensorBuf[NO_OF_SENSOR_BUF];

typedef void (*f_ptr_t)( unsigned int );

portBASE_TYPE registor_sensor(int32_t sensorID, int32_t edge, f_ptr_t fp);
//portBASE_TYPE registor_sensor_input(int32_t sensorID);
portBASE_TYPE deRegistor_sensor(int32_t sensorID);

//int32_t sync_registers_to_sensors(void);
int32_t lSENSOR_Read(int32_t sensorID);
int32_t lSENSOR_Read_internal(int32_t sensorID);

void init_input(void);

#endif
