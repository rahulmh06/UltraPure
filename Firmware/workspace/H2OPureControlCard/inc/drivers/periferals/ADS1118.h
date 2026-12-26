#ifndef _ADS1118_H
#define _ADS1118_H

#include "stdint.h"
#include "freeRTOS.h"

#define ADC_1 0 // ref
#define ADC_2 4 // cell 1
#define ADC_3 6 // cell 2
#define ADC_4 7 // cell 3
#define ADC_5 3 // cell 4
#define ADC_6 2 // cell 5
#define ADC_7 1 // cell 6
#define ADC_8 5 // External

#define MAX_ADC_INPUT 8

typedef void (*f_ptr_t)( unsigned int );

int32_t release_AD1118(void);
void registor_ADS1118_resultCallback(unsigned int channel_id, f_ptr_t fp );
void vADS1118_scanTask( void *pvParameters );

#endif  // end of _ADS1118_H
