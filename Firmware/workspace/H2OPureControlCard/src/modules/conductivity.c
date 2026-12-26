/*****************************************************************************
 *Module name                     :   conductivity.c

 *Module ID                       :

 *Purpose of the module           :

 *Author/s                        :   Rahul Mhatre

 *Date written                    :   14/04/2017

 *Modification History
    >   Revision                :
    >   Purpose of Modification :
    >   Modification details    :
    >   Modified date           :
    >   Modified by             :
 *****************************************************************************/
#include "conductivity.h"
#include "LPC17xx.h"
#include "tim.h" 
#include "DG409.h"
#include "ADS1118.h"
#include "uart.h"
#include <math.h>

#include "output.h"
#include "status_indicator.h"
#include "utility.h"

const unsigned int  ENABLE_CONDCT=0x01;
const unsigned int  ENABLE_TMP_COMP=0x02;
const unsigned int  ENABLE_DISPLAY=0x04;
const unsigned int  DISABLE=0x00;

const float MAX_RESISTANCE=18200000.0;
const float MAX_TEMPERATURE=999.0;

void vTaskConductivityMonitor(void *pvConductivityParamaters);
void bubble_sort(unsigned int elements[], int count);
void swap_node(unsigned int *x, unsigned int *y);
unsigned int get_average(unsigned int sample_data[], int count, int offset);
void switch_next_channel(void);
float get_resistance(unsigned int count);
void update_result(unsigned int sampID);
float temp_compensation(float value, float temperature);
void update_ADC_result_callback(void);

uint8_t is_ch_enabled[MAX_INPUT_CHNL]={ENABLE_CONDCT, ENABLE_CONDCT, ENABLE_CONDCT, ENABLE_CONDCT, ENABLE_CONDCT, ENABLE_CONDCT, DISABLE, DISABLE, DISABLE, DISABLE, DISABLE, DISABLE};

//uint8_t is_ch_enabled[MAX_INPUT_CHNL]={ENABLE_CONDCT, ENABLE_CONDCT, ENABLE_CONDCT, ENABLE_CONDCT, ENABLE_CONDCT, ENABLE_CONDCT, ENABLE_CONDCT, ENABLE_CONDCT, ENABLE_CONDCT, ENABLE_CONDCT, ENABLE_CONDCT, ENABLE_CONDCT};

unsigned int cell_constant[MAX_INPUT_CHNL]={10000, 10000, 10000, 10000, 10000, 10000, 10000, 10000, 10000, 10000, 10000, 10000};
float cell_resistivity[MAX_INPUT_CHNL]={MAX_RESISTANCE, MAX_RESISTANCE, MAX_RESISTANCE, MAX_RESISTANCE, MAX_RESISTANCE, MAX_RESISTANCE, MAX_RESISTANCE, MAX_RESISTANCE, MAX_RESISTANCE, MAX_RESISTANCE, MAX_RESISTANCE, MAX_RESISTANCE};

float temperature[MAX_INPUT_CHNL]={25.0, 25.0, 25.0, 25.0, 25.0, 25.0, 25.0, 25.0, 25.0, 25.0, 25.0, 25.0};
float temperature_offset[MAX_INPUT_CHNL]={0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0};

uint8_t vrResultBuffer[]={'P','R', '0', '0', '|', '2', '5', '0','|', '1', '8', '2', '0', '0', '0', '0', '0', '0','|'};
// 2 digit id, '|', 3 digit temp*10, '|', 9 digit resistivity, '|'

// one timer to count the pulses 
#define SAMPLING_BFR_SIZE 20
#define AVRAGE_OFFSET 5
unsigned int sample_data[SAMPLING_BFR_SIZE];
unsigned int latchptr=0;
unsigned int sampID=CRES_1;

SemaphoreHandle_t xSemaphoreSampleDataReady = NULL;

unsigned int time_count[MAX_INPUT_CHNL];

#define CAL_RES_MAX 6
uint32_t cal_res[CAL_RES_MAX]={100, 270, 2000, 20000, 100000, 220000};

//#define R0 1000
uint32_t temperature_referance_res = 1000;
unsigned int calibration_res_count=1; // dummy count 1 to avoid device by zero

#define PT100_NOMINAL 100.0
#define iCVD_A 3.9083e-3
#define iCVD_B -5.775e-7
#define M_FACTOR 10000.0

/******************************************************************************/
int32_t enable_conductivity_cell(unsigned int cellId)
{
	if(cellId >= MAX_INPUT_CHNL){return 0;}

	is_ch_enabled[cellId] |= ENABLE_CONDCT;

	update_ADC_result_callback();

	return 0;
}

int32_t disable_conductivity_cell(unsigned int cellId)
{
	if(cellId >= MAX_INPUT_CHNL){return 0;}
	if(cellId < CAL_RES_MAX){return 0;}

	is_ch_enabled[cellId] &= ~ENABLE_CONDCT;

	update_ADC_result_callback();

	return 0;
}

int32_t enable_temperature_comp(unsigned int cellId)
{
	if(cellId >= MAX_INPUT_CHNL){return 0;}
	if(cellId < CAL_RES_MAX){return 0;}

	is_ch_enabled[cellId] |= ENABLE_TMP_COMP;

	return 0;
}

int32_t disable_temperature_comp(unsigned int cellId)
{
	if(cellId >= MAX_INPUT_CHNL){return 0;}

	is_ch_enabled[cellId] &= ~ENABLE_TMP_COMP;

	return 0;
}

int32_t enable_display_conductivity_temperature(unsigned int cellId)
{
	if(cellId >= MAX_INPUT_CHNL){return 0;}

	is_ch_enabled[cellId] |= ENABLE_DISPLAY;

	return 0;
}

int32_t disable_display_conductivity_temperature(unsigned int cellId)
{
	if(cellId >= MAX_INPUT_CHNL){return 0;}

	is_ch_enabled[cellId] &= ~ENABLE_DISPLAY;

	return 0;
}
//----------------------------------------------------------------------------------

int32_t calibrate_conductivity_constant(unsigned int cellId, unsigned int value)
{
	if(cellId >= MAX_INPUT_CHNL){return 0;}
	if(cellId < CAL_RES_MAX){return 0;}

	cell_constant[cellId] = value;

	return 0;
}

int32_t set_cell_ref_resistance(unsigned int refResId, unsigned int value)
{
	if(refResId >= CAL_RES_MAX){return 0;}

	cal_res[refResId] = value;

	return 0;
}

int32_t set_temperature_ref_resistance(unsigned int refResId, unsigned int value)
{
	if(refResId >= 1){return 0;}

	temperature_referance_res = value;

	return 0;
}

/***********************************************************************/
float celsius_cvd(float R_ohms)
{
	float Z1, Z2, Z3, Z4, temp;

	Z1 = -iCVD_A;
	Z2 = iCVD_A * iCVD_A - (4 * iCVD_B);
	Z3 = (4 * iCVD_B) / PT100_NOMINAL;
	Z4 = 2 * iCVD_B;

	temp = Z2 + (Z3 * R_ohms);
	temp = (sqrt(temp) + Z1) / Z4;

	return (temp );
}

float get_temperature(unsigned int adc_count)
{

	float res = adc_count * temperature_referance_res*1.0/calibration_res_count;
	return celsius_cvd(res/10.0);
	//	return res;

	//		return (
	//				(-R0 * 3.9083E-3) +
	//				(sqrt (R0 * R0 * + 3.9083E-3 * 3.9083E-3 - 4 * R0 * -5.775E-7 * (R0 - res)) /
	//				(2 * R0 * -5.775E-7))
	//				);
}	

/***********************************************************************/

void	update_ADC1_readings(unsigned int adc_count){
	calibration_res_count=adc_count;
}
void	update_ADC2_readings(unsigned int adc_count){
	temperature[TEMP_1]=get_temperature(adc_count);
}
void	update_ADC3_readings(unsigned int adc_count){
	temperature[TEMP_2]=get_temperature(adc_count);
}
void	update_ADC4_readings(unsigned int adc_count){
	temperature[TEMP_3]=get_temperature(adc_count);
}
void	update_ADC5_readings(unsigned int adc_count){
	temperature[TEMP_4]=get_temperature(adc_count);
}
void	update_ADC6_readings(unsigned int adc_count){
	temperature[TEMP_5]=get_temperature(adc_count);
}
void	update_ADC7_readings(unsigned int adc_count){
	temperature[TEMP_6]=get_temperature(adc_count);
}

void update_ADC_result_callback(void)
{
	registor_ADS1118_resultCallback(ADC_1, update_ADC1_readings); // calibration register

	if(is_ch_enabled[CELL_1])registor_ADS1118_resultCallback(ADC_2, update_ADC2_readings);
	else registor_ADS1118_resultCallback(ADC_2, NULL);
	if(is_ch_enabled[CELL_2])registor_ADS1118_resultCallback(ADC_3, update_ADC3_readings);
	else registor_ADS1118_resultCallback(ADC_3, NULL);
	if(is_ch_enabled[CELL_3])registor_ADS1118_resultCallback(ADC_4, update_ADC4_readings);
	else registor_ADS1118_resultCallback(ADC_4, NULL);
	if(is_ch_enabled[CELL_4])registor_ADS1118_resultCallback(ADC_5, update_ADC5_readings);
	else registor_ADS1118_resultCallback(ADC_5, NULL);
	if(is_ch_enabled[CELL_5])registor_ADS1118_resultCallback(ADC_6, update_ADC6_readings);
	else registor_ADS1118_resultCallback(ADC_6, NULL);
	if(is_ch_enabled[CELL_6])registor_ADS1118_resultCallback(ADC_7, update_ADC7_readings);
	else registor_ADS1118_resultCallback(ADC_7, NULL);

}
/***********************************************************************/
uint32_t ulconductivity_initialise(void)
{
	portBASE_TYPE state;

	xSemaphoreSampleDataReady = xSemaphoreCreateBinary();

	Out_DG409_Initialise();
	set_channel(sampID);

	Out_AD1118_Initialise();
	release_AD1118();

	state = xTaskCreate( vADS1118_scanTask, (const char *)"", configMINIMAL_STACK_SIZE, NULL, tskIDLE_PRIORITY, NULL );
	if(state == errCOULD_NOT_ALLOCATE_REQUIRED_MEMORY){
		//TASKNOTCREATED;
		set_error(CONFIGURATION_ERROR);
		return 0;
	}

	update_ADC_result_callback();

	state = xTaskCreate(vTaskConductivityMonitor,(const char *)"",configMINIMAL_STACK_SIZE,NULL,1,NULL);
	if(state == errCOULD_NOT_ALLOCATE_REQUIRED_MEMORY){
		//TASKNOTCREATED;
		return 1;
	}

	tim_TIM1_init();		

	return 0;
}

/***********************************************************************/
void TIMER1_IRQHandler(void)
{
	static unsigned int old_sample_data;
	static BaseType_t xHigherPriorityTaskWoken;
	unsigned int new_sample_data, isrMask;

	isrMask = LPC_TIM1->IR; 
	LPC_TIM1->IR = isrMask; /* Clear the Interrupt Bit */

	new_sample_data = LPC_TIM1->CR1;
	sample_data[latchptr++] = new_sample_data - old_sample_data;
	old_sample_data = new_sample_data;

	xHigherPriorityTaskWoken = pdFALSE;

	if(latchptr>=SAMPLING_BFR_SIZE){
		LPC_TIM1->CCR &=~(1<<5); // stop pulse counting.
		xSemaphoreGiveFromISR( xSemaphoreSampleDataReady, &xHigherPriorityTaskWoken );
		latchptr=0;
	}
	portYIELD_FROM_ISR( xHigherPriorityTaskWoken );
}
/***********************************************************************/

void vTaskConductivityMonitor(void *pvConductivityParamaters)
{
	int32_t status_condutivity=1;
	const TickType_t xDelay = 1000 / portTICK_PERIOD_MS;

	while(1)
	{

		//		//Block waiting for the semaphore to become available. */
		if( xSemaphoreTake( xSemaphoreSampleDataReady, xDelay ) == pdTRUE ) {
			/* It is time to execute. */
			//sort the data in buffer
			sample_data[0]=0; // ignore 1st reading
			bubble_sort(sample_data, SAMPLING_BFR_SIZE);
			// average
			time_count[sampID]=get_average(sample_data, SAMPLING_BFR_SIZE, AVRAGE_OFFSET);

			// calculate resistance
			//			cell_resistivity[sampID] = get_resistance(time_count[sampID]) / cell_constant[sampID];
			if(is_ch_enabled[sampID] & ENABLE_TMP_COMP){
				cell_resistivity[sampID] = temp_compensation(get_resistance(time_count[sampID])*M_FACTOR / cell_constant[sampID], temperature[sampID]);
			}else{
				cell_resistivity[sampID] = get_resistance(time_count[sampID])*M_FACTOR / cell_constant[sampID];
			}

			//minimum switching delay
			vTaskDelay(250/portTICK_PERIOD_MS);
		}
		else
		{
			time_count[sampID]=0;
			cell_resistivity[sampID]=MAX_RESISTANCE;
		}

		LPC_TIM1->CCR &=~(1<<5); // stop pulse counting.

		// report result to PC with channel id
		if((is_ch_enabled[sampID] & ENABLE_DISPLAY) && com_count){
			update_result(sampID);
		}

		// switch to next conductivity input
		switch_next_channel();

		if(!com_count){
			lLED_OFF(LED4);
		}else{
			status_condutivity ^= 0x01;
			(status_condutivity)? lLED_ON(LED4): lLED_OFF(LED4);
		}

		// start sampling
		for(latchptr=0;latchptr<SAMPLING_BFR_SIZE;latchptr++){
			sample_data[latchptr]=0;
		}
		latchptr=0;

		// enable interrupt to count pulse.
		LPC_TIM1->CCR |=(1<<5);
	}
}
/***********************************************************************/
void update_result(unsigned int sampID)
{
	unsigned int temp,ptr;

	ptr = 2;

	temp = temperature[sampID]*10;
	if(temp>MAX_TEMPERATURE){temp = MAX_TEMPERATURE;}

	// 2 digit id, '|'
	ptr += intToStr(sampID,(char*)&vrResultBuffer[ptr], 2);
	vrResultBuffer[ptr++] ='|';

	// 3 digit temp*10, '|'
	ptr += intToStr((int)(temp),(char*)&vrResultBuffer[ptr], 3);
	vrResultBuffer[ptr++] ='|';

	// 8 digit resistivity, '|'
	if(cell_resistivity[sampID] > MAX_RESISTANCE){cell_resistivity[sampID] = MAX_RESISTANCE;}
	ptr += intToStr((int)(cell_resistivity[sampID]),(char*)&vrResultBuffer[ptr], 8);
	vrResultBuffer[ptr++] ='|';

	if(com_count){
		sendMsgToPC((uint8_t*)&vrResultBuffer[0], ptr, 15);
	}
}

void switch_next_channel(void)
{
	int chID=0;
	for(;chID<MAX_INPUT_CHNL;chID++)
	{
		if(++sampID >= MAX_INPUT_CHNL){
			sampID = 0;
		} 

		if(is_ch_enabled[sampID] & ENABLE_CONDCT){
			break;
		}
	}

	set_channel(sampID); // set next channel
}
/***********************************************************************/
float get_resistance(unsigned int count)
{
	int i;
	float resistance,temp1,temp2,temp3,temp4;
	for(i=0;i<CAL_RES_MAX;i++)
	{
		if(count < time_count[i])
		{	
			break;
		}
	}
	if(!i){
		i++;
	}
	//	if(!i)
	//	{
	//		temp1 = cal_res[CRES_1];temp2 = time_count[CRES_1];
	//		resistance = (temp1/temp2)*count;
	//	}
	//	else
	{
		temp1 = cal_res[i-1];temp2 = time_count[i-1];
		temp3 = cal_res[i];temp4 = time_count[i];
		resistance = temp1 + (count - temp2)*((temp3 - temp1)/(temp4 - temp2));
	}
	return resistance;
}
/***********************************************************************/
void swap_node(unsigned int *x, unsigned int *y)
{
	unsigned int tmp;
	tmp = *x;
	*x = *y;
	*y = tmp;
}
/***********************************************************************/
unsigned int get_average(unsigned int sample_data[], int count, int offset)
{
	int i;
	unsigned int avg = sample_data[offset];
	for (i=offset+1;i<=count-offset;i++)
	{
		avg +=sample_data[i];
		avg>>=1;
	}
	return avg;
}
/***********************************************************************/
void bubble_sort(unsigned int elements[], int count)
{
	int step, index;
	for (step = 0; step < count - 1; step++)
	{
		for(index = 0; index < (count - step - 1); index++)
		{
			if (elements[index] > elements[index + 1])
			{
				swap_node(&elements[index], &elements[index + 1]);
			}
		}
	}
}
/***********************************************************************/	 
float temp_compensation(float value, float temperature){
	float temp_diff = 25.0 - temperature;
	float  promille = value * (0.02 * temp_diff);
	float compensated_value = value + promille;
	return compensated_value;
}
/***********************************************************************/

//uint16_t cunductivity_unit[TOTAL_CELLS]={MOHM_PER_CM, MOHM_PER_CM, MOHM_PER_CM, MOHM_PER_CM};
//float temperature[TOTAL_CELLS]={1.0, 2.0, 3.0, 4.0, 5.0, 6.0};
//float temperature_offset[TOTAL_CELLS]={0.0, 0.0, 0.0, 0.0, 0.0};
//uint16_t temp_comp[TOTAL_CELLS]={DISABLED, DISABLED, DISABLED, DISABLED, DISABLED, DISABLED}; 

// to do 9/2/18
// get calibration data from eeprom @power on
// add function to calibrat and save parameters.
// remove calibration mode at power on.
// add function to set range for conductive cell.
// release semaphore for resistor cell after resistance calculation.


//	adc_count[seleced_input]=result;
//	res = adc_count[seleced_input] * calibration_res/adc_count[CAL_RES_POS];

//temperature[seleced_input] = res;
//	temperature[seleced_input]=(-R0 * 3.9083E-3 +
//                      sqrt (R0 * R0 * + 3.9083E-3 * 3.9083E-3 - 4 * R0 * -5.775E-7 * (R0 - res))) /
//                      (2 * R0 * -5.775E-7);

//	if(++seleced_input>MAX_ADC_INPUT){
//		seleced_input=0;
//	}
//float temperature[MAX_ADC_INPUT]={0, 0, 0, 0, 0, 0, 0, 0};
//unsigned int temperature[MAX_ADC_INPUT]={1, 2, 3, 4, 5, 6, 7, 8};

//#define CAL_RES_POS 0
//float calibration_res = 1029.0;
//unsigned int adc_count[MAX_ADC_INPUT];
//unsigned int is_adc_ch_enabled[MAX_ADC_INPUT]={1, 1, 1, 1, 1, 1, 1, 1};

//
// switch to next RTD input
//				if(((xTaskGetTickCount()-xTimeBefore)/portTICK_PERIOD_MS) >= xDelay){
//					xTimeBefore = xTaskGetTickCount();
////					switch_next_ADS1118_input();
//					status_adc ^= 0x01;
//					(status_adc)? lLED_ON(LED2): lLED_OFF(LED2); 
//				}


