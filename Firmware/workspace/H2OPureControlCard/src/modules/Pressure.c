/*
 * Pressure.c
 *
 *  Created on: 31-Jan-2025
 *      Author: rahul
 */

#include "Pressure.h"
#include "ADS1118.h"

#define SYS_PRESSURE_M 1066.66
#define SYS_PRESSURE_C 2666.66

float system_pressure=0.0;
uint8_t enable_pressure=0;
//***********************************************************************
void enable_pressureMeter(int flowId)
{
	enable_pressure =1;
}
void disable_pressureMeter(int flowId)
{
	enable_pressure =0;
}

float get_pressure()
{
	return system_pressure;
}
//***********************************************************************
void update_ADC8_readings(unsigned int adc_count){
	if(enable_pressure){
		system_pressure=(adc_count-SYS_PRESSURE_C)/SYS_PRESSURE_M;
	}else{
		system_pressure=0.0;
	}
}
//***********************************************************************

void init_pressure(){
	registor_ADS1118_resultCallback(ADC_8, update_ADC8_readings);
}
//***********************************************************************


