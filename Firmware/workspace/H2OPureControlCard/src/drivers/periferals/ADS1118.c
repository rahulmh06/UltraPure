#include "ADS1118.h"
#include "ssp.h"
#include "output.h"
#include "status_indicator.h"
 
#include "task.h"

#define AD1118_1_SELECT 0
#define AD1118_2_SELECT 1

#define ADS1118_SCAN_RATE 500

const unsigned int Config_reg[MAX_ADC_INPUT]={0x540B, 0x640B, 0x740B, 0x440B, 0x540B, 0x640B, 0x740B, 0x440B};
																						// ADC1-3	 ADC1-2	ADC1-1  ADC1-0  ADC2-3	 ADC2-2	ADC2-1  ADC2-0		

unsigned int seleced_input=0;
f_ptr_t report_ADS1118_result[MAX_ADC_INPUT]={NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL};;

void get_next_ADS1118_input(void);

/*****************************************************************************/
int32_t select_AD1118_1(void)
{
	set_AD1118 (AD1118_1_SELECT, 0);
	set_AD1118 (AD1118_2_SELECT, 1);
	return 0;
}
/*****************************************************************************/
int32_t select_AD1118_2(void)
{
	set_AD1118 (AD1118_1_SELECT, 1);
	set_AD1118 (AD1118_2_SELECT, 0);
	return 0;
}
/*****************************************************************************/
int32_t release_AD1118(void)
{
	set_AD1118 (AD1118_1_SELECT, 1);
	set_AD1118 (AD1118_2_SELECT, 1);
	return 0;
}
/*****************************************************************************/
void registor_ADS1118_resultCallback(unsigned int channel_id, f_ptr_t fp )
{
	report_ADS1118_result[channel_id]=fp;
}

/*****************************************************************************/
void vADS1118_scanTask( void *pvParameters )
{
	for( ;; ){
		vTaskDelay(ADS1118_SCAN_RATE/portTICK_PERIOD_MS);
		get_next_ADS1118_input();
	}
}

/*****************************************************************************/
void get_next_ADS1118_input(void)
{
	unsigned int result, status_adc=1;  
	uint8_t txdata[6], limit;
	
	// wait for ssp access
	xSemaphoreTake(xMutex_ssp, portMAX_DELAY);

  if (seleced_input < MAX_ADC_INPUT/2){
		select_AD1118_1();
	}else{
		select_AD1118_2();
	}
	
	txdata[0] = Config_reg[seleced_input]>>0x08;
	txdata[1] = Config_reg[seleced_input] & 0x00FF;
	txdata[2] = Config_reg[seleced_input]>>0x08;
	txdata[3] = Config_reg[seleced_input] & 0x00FF;
	
	ssp_send(txdata, 4);
	result = txdata[1] ;
	result |= txdata[0]<< 8;
	
  release_AD1118();
	
	// release ssp access
	xSemaphoreGive(xMutex_ssp);
	
	report_ADS1118_result[seleced_input](result);
	
	status_adc ^= 0x01;
	(status_adc)? lLED_ON(LED2): lLED_OFF(LED2); 

	// next input
	for(limit=0;limit<MAX_ADC_INPUT;limit++) 
	{
		if(++seleced_input >= MAX_ADC_INPUT){
 			seleced_input = 0;
		} 
		
		if(report_ADS1118_result[seleced_input] != NULL){
			break;
		}
	}
}

/*****************************************************************************/
