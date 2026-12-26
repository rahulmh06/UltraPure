#include "ADS1118.h"
#include "ssp.h"
#include "output.h"
#include "status_indicator.h"

#include "task.h"

#define AD1118_1_SELECT 0
#define AD1118_2_SELECT 1

#define ADS1118_SCAN_RATE 500 //500

//const unsigned int Config_reg[MAX_ADC_INPUT]={0x540B, 0x640B, 0x740B, 0x440B, 0x540B, 0x640B, 0x740B, 0x440B};
// ADC1-3	 ADC1-2	ADC1-1  ADC1-0  ADC2-3	 ADC2-2	ADC2-1  ADC2-0
//const unsigned int Config_reg[MAX_ADC_INPUT]={
//											  0x540B, // set ADC1-1 -> result ADC1-0 - ref reg
//											  0x640B, // set ADC1-2 -> result ADC1-1 - cell 6
//											  0x740B, // set ADC1-3 -> result ADC1-2 - cell 5
//											  0x440B, // set ADC1-0 -> result ADC1-3 - cell 4
//
//											  0x540B, // set ADC2-1 -> result ADC2-0 - Cell 1
//											  0x640B, // set ADC2-2 -> result ADC2-1 ext
//											  0x740B, // set ADC2-3 -> result ADC2-2 - cell 2
//											  0x440B  // set ADC2-0 -> result ADC2-3 - cell 3
//											  };

//const unsigned int Config_reg[MAX_ADC_INPUT]={
//											  0x540B, // set ADC1-1 -> result ADC1-0 - ref reg
//											  0x640B, // set ADC1-2 -> result ADC1-1 - cell 6
//											  0x740B, // set ADC1-3 -> result ADC1-2 - cell 5
//											  0x440B, // set ADC1-0 -> result ADC1-3 - cell 4
//
//											  0x500B, // set ADC2-1 -> result ADC2-0 - Cell 1
//											  0x640B, // set ADC2-2 -> result ADC2-1 ext pressure 0.5 to 4.5v
//											  0x740B, // set ADC2-3 -> result ADC2-2 - cell 2
//											  0x440B  // set ADC2-0 -> result ADC2-3 - cell 3
//											  };

const unsigned int Config_reg[MAX_ADC_INPUT]={
											  0x5A0B, // set ADC1-1 -> result ADC1-0 - ref reg
											  0x6A0B, // set ADC1-2 -> result ADC1-1 - cell 6
											  0x7A0B, // set ADC1-3 -> result ADC1-2 - cell 5
											  0x4A0B, // set ADC1-0 -> result ADC1-3 - cell 4

											  0x500B, // set ADC2-1 -> result ADC2-0 - Cell 1
											  0x6A0B, // set ADC2-2 -> result ADC2-1 ext pressure 0.5 to 4.5v
											  0x7A0B, // set ADC2-3 -> result ADC2-2 - cell 2
											  0x4A0B  // set ADC2-0 -> result ADC2-3 - cell 3
											  };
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

	if(report_ADS1118_result[seleced_input] != NULL){
		report_ADS1118_result[seleced_input](result);
	}
	status_adc ^= 0x01;
	(status_adc)? lLED_ON(LED3): lLED_OFF(LED3);

	// next input
	//	for(limit=0;limit<MAX_ADC_INPUT;limit++)
	//	{
	if(++seleced_input >= MAX_ADC_INPUT){
		seleced_input = 0;
	}

	//		if(report_ADS1118_result[seleced_input] != NULL){
	//			break;
	//		}
	//	}
}

/*****************************************************************************/
