#ifndef _ADS1118_H
#define _ADS1118_H

#include "stdint.h"
#include "freeRTOS.h"

#define ADC_1 0
#define ADC_2 1
#define ADC_3 2
#define ADC_4 3
#define ADC_5 4
#define ADC_6 5
#define ADC_7 6
#define ADC_8 7
#define MAX_ADC_INPUT 8

typedef void (*f_ptr_t)( unsigned int );

int32_t release_AD1118(void);
void registor_ADS1118_resultCallback(unsigned int channel_id, f_ptr_t fp );
void vADS1118_scanTask( void *pvParameters );

#endif  // end of _ADS1118_H
