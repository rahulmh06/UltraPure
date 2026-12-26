/*****************************************************************************
 *Module name                     :   InputControl.c

 *Module ID                       :

 *Purpose of the module           :

 *Author/s                        :   Rahul Mhatre

 *Date written                    :   14/04/2017
 *Modified on 										 :   27/03/2021

 *Modification History
    >   Revision                :
    >   Purpose of Modification :
    >   Modification details    :
    >   Modified date           :
    >   Modified by             :
 *****************************************************************************/
#include "input.h"
#include "GPIO_LPC17xx.h"

//const int32_t SENSOR_PORT[MAXINPUTS]={ 2,  0,  0,  0,  0,  0, 2,  0, 2, 2, 2};
//const int32_t SENSOR_PIN[MAXINPUTS]= {11, 22, 18, 21, 15, 17, 8, 16, 7, 6, 2};

const int32_t SENSOR_PORT[MAXINPUTS]={  0, 2,  0, 2, 2,  2,  0,  0,  0,  0 };
const int32_t SENSOR_PIN[MAXINPUTS]= { 16, 8, 21, 7, 2, 11, 22, 18, 15, 17 };

//f_ptr_t report_sensor_state_changed[MAXINPUTS]={NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL};
f_ptr_t report_sensor_state_changed[MAXINPUTS]={NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL};

void init_input(void)
{
	// clear interrupt source
	LPC_GPIOINT->IO0IntEnF = 0x0;
	LPC_GPIOINT->IO2IntEnF = 0x0;
	LPC_GPIOINT->IO0IntEnR = 0x0;
	LPC_GPIOINT->IO2IntEnR = 0x0;

	//clear interrupt
	LPC_GPIOINT->IO0IntClr=0xFFFFFFFF;
	LPC_GPIOINT->IO2IntClr=0xFFFFFFFF;
	NVIC_DisableIRQ(EINT3_IRQn);
}

int32_t lDI_enable(int DI_Id)
{
	if(DI_Id >= SENSOR_MAX){return 0;}

	switch(DI_Id){
	case SENSOR_1:
		registor_sensor(DI_6, CHK_INPUT, NULL);
		break;
	case SENSOR_2:
		registor_sensor(DI_7, CHK_INPUT, NULL);
		break;
	case SENSOR_3:
		registor_sensor(DI_8, CHK_INPUT, NULL);
		break;
	case SENSOR_4:
		registor_sensor(DI_9, CHK_INPUT, NULL);
		break;
	case SENSOR_5:
		registor_sensor(DI_10, CHK_INPUT, NULL);
		break;
	default:
		break;
	}
	return 0;
}

int32_t lDI_disable(int DI_Id)
{
	if(DI_Id >= SENSOR_MAX){return 0;}

	//	switch(DI_Id){
	//	case SENSOR_1:
	//		registor_sensor(DI_6, CHK_INPUT, NULL);
	//		break;
	//	case SENSOR_2:
	//		registor_sensor(DI_7, CHK_INPUT, NULL);
	//		break;
	//	case SENSOR_3:
	//		registor_sensor(DI_8, CHK_INPUT, NULL);
	//		break;
	//	case SENSOR_4:
	////		registor_sensor(DI_9, CHK_INPUT, NULL);
	//		break;
	//	case SENSOR_5:
	////		registor_sensor(DI_10, CHK_INPUT, NULL);
	//		break;
	//	default:
	//		break;
	//	}
		return 0;
}
//portBASE_TYPE registor_sensor_input(int32_t sensorID)
//{
//	if(sensorID >=MAXINPUTS){
//		return pdFAIL;
//	}
//	//port pin as input
//	GPIO_SetDir (SENSOR_PORT[sensorID], SENSOR_PIN[sensorID], GPIO_DIR_INPUT);
//
//	return pdPASS;
//}

portBASE_TYPE registor_sensor(int32_t sensorID, int32_t edge, f_ptr_t fp)
{
	if(sensorID >=MAXINPUTS){
		return pdFAIL;
	}

	//port pin as input
	GPIO_SetDir (SENSOR_PORT[sensorID], SENSOR_PIN[sensorID], GPIO_DIR_INPUT);	 

	if((edge == FALLING_EDGE)||(edge == FALLING_RISING_EDGE)){
		// enable falling edge intr
		if(SENSOR_PORT[sensorID]==0){
			LPC_GPIOINT->IO0IntClr |= (1<<SENSOR_PIN[sensorID]);
			LPC_GPIOINT->IO0IntEnF |= (1<<SENSOR_PIN[sensorID]);
		}else{
			LPC_GPIOINT->IO2IntClr |= (1<<SENSOR_PIN[sensorID]);
			LPC_GPIOINT->IO2IntEnF |= (1<<SENSOR_PIN[sensorID]);
		}
		report_sensor_state_changed[sensorID]=fp;
	}

	if ((edge == RISING_EDGE)||(edge == FALLING_RISING_EDGE)){
		// enable rising edge intr
		if(SENSOR_PORT[sensorID]==0){
			LPC_GPIOINT->IO0IntClr |= (1<<SENSOR_PIN[sensorID]);
			LPC_GPIOINT->IO0IntEnR |= (1<<SENSOR_PIN[sensorID]);
		}else{
			LPC_GPIOINT->IO2IntClr |= (1<<SENSOR_PIN[sensorID]);
			LPC_GPIOINT->IO2IntEnR |= (1<<SENSOR_PIN[sensorID]);
		}
		report_sensor_state_changed[sensorID]=fp;
	}

	//enable interrupt
	NVIC_SetPriority(EINT3_IRQn, configAPP_INTERRUPT_PRIORITY);
	NVIC_EnableIRQ(EINT3_IRQn);

	return pdPASS;
}

portBASE_TYPE deRegistor_sensor(int32_t sensorID)
{
	if(sensorID >=MAXINPUTS){
		return pdFAIL;
	}

	if(SENSOR_PORT[sensorID]==0){
		LPC_GPIOINT->IO0IntEnR &= ~(1<<SENSOR_PIN[sensorID]);
		LPC_GPIOINT->IO0IntEnF &= ~(1<<SENSOR_PIN[sensorID]);
	}else{
		LPC_GPIOINT->IO2IntEnR &= ~(1<<SENSOR_PIN[sensorID]);
		LPC_GPIOINT->IO2IntEnF &= ~(1<<SENSOR_PIN[sensorID]);
	}
	report_sensor_state_changed[sensorID]=NULL;

	return pdPASS;
}


// 1st five inputs
int32_t lSENSOR_Read_internal(int32_t sensorID)
{
	int32_t	status=0 ;

	if(sensorID >= SENSOR_MAX_INTERNAL){return 0;}

	status = GPIO_PinRead(SENSOR_PORT[sensorID], SENSOR_PIN[sensorID]);

	return status;
}

// next five inputs
int32_t lSENSOR_Read(int32_t sensorID)
{
	int32_t	status=0 ;

	if(sensorID >= SENSOR_MAX){return 0;}

	switch(sensorID){
	case SENSOR_1:
		sensorID = DI_6;
		break;
	case SENSOR_2:
		sensorID = DI_7;
		break;
	case SENSOR_3:
		sensorID = DI_8;
		break;
	case SENSOR_4:
		sensorID = DI_9;
		break;
	case SENSOR_5:
		sensorID = DI_10;
		break;
	default:
		break;
	}

	status = GPIO_PinRead(SENSOR_PORT[sensorID], SENSOR_PIN[sensorID]);

	return status;
}

//-----------------------------------------------------------------------------
void EINT3_IRQHandler(void) {

	//	portBASE_TYPE xHigherPriorityTaskWoken = pdFALSE;
	uint32_t p0intR, p2intR, p0intF, p2intF, mask;
	NVIC_ClearPendingIRQ(EINT3_IRQn);
	//In the exception handler you must not forget to clear the interrupt flags in IO0IntClear and IO2IntClear

	p0intR = LPC_GPIOINT->IO0IntStatR;
	p2intR = LPC_GPIOINT->IO2IntStatR;
	p0intF = LPC_GPIOINT->IO0IntStatF;
	p2intF = LPC_GPIOINT->IO2IntStatF;

	LPC_GPIOINT->IO0IntClr = (p0intR | p0intF);
	LPC_GPIOINT->IO2IntClr = (p2intR | p2intF);

	for(int sensorid=DI_1;sensorid<MAXINPUTS;sensorid++){
		mask = 1<<SENSOR_PIN[sensorid];
		if(SENSOR_PORT[sensorid]==0){
			if(p0intR & mask){
				report_sensor_state_changed[sensorid](RISING_EDGE);
			}else if(p0intF & mask){
				report_sensor_state_changed[sensorid](FALLING_EDGE);
			}
		}else{
			if(p2intR & mask){
				report_sensor_state_changed[sensorid](RISING_EDGE);
			}else if(p2intF & mask){
				report_sensor_state_changed[sensorid](FALLING_EDGE);
			}
		}
	}
}


//This GPIO interrupt is only available to PORT 0 & PORT 2 of LPC1768 Microcontroller.

//Falling Edge Interrupt
//Register LPC_GPIOINT�>IOxIntEnF is used to enable falling edge detected interrupt, in which �x� is the group number, either 0 or 2. To turn on falling edge interrupt of pin,
//set the corresponding pin to �1�.
//Example: 
//To enable Pin 0.3 falling edge interrupt
//LPC_GPIOINT �> IO0IntEnF |= (1<<3);
//Rising Edge Interrupt
//Register LPC_GPIOINT �> IOxIntEnR is used to enable rising edge detected interrupt. In which �x� is the group number to turn on rising edge interrupt of a pins set the corresponding pin to �1�.
//Example:
//To enable Pin 0.3 and 0.5 rising edge interrupt
//LPC_GPIOINT �> IO0IntEnR |= ((1<<3) | (1<<5));
//All GPIO interrupt are connected to EINT3 interrupt source. You need to turn EINT3_IRQn ON in order to use GPIO interrupt. NVIC_EnableIRQ(EINT3_IRQn);

//This is it !!! for this tutorial. I believe now you have good understanding about how to configure GPIO in Cortex-M3 LPC1768 Microcontroller. 
//In next tutorial we�ll be dealing with some interesting projects to get more deeper understanding about GPIO.
//I hope you will find this tutorial educational and entertaining�.Thank�s�.!!!!


//Intialise MAXINPUTS number of input semaphores to NULL
/**Semaphore for jumping from the EINT Handler for Falling edge on input to corresponding input mechanism*/
//xSemaphoreHandle xSemaphoreFromInterruptFalling[] = {NULL,NULL,NULL,NULL,NULL,NULL,NULL};
/**Semaphore for jumping from the EINT Handler for Rising edge on input to corresponding input mechanism*/
//xSemaphoreHandle xSemaphoreFromInterruptRising[] = {NULL,NULL,NULL,NULL,NULL,NULL,NULL};

// power bad interrupt
// uv feedback interrupt
// pressure good interrupt
// input/input2
//int32_t lInputControl_Initialise(void)
//{
//lSENSOR_Initialise();
//vGPIO_intr_init();
//	return 0;
//}

//int32_t	lSENSOR_Initialise(void)
//{
//		GPIO_SetDir (SENSOR_PORT[SENSOR1], SENSOR_PIN[SENSOR1], GPIO_DIR_INPUT);	 //SENSOR1
//		GPIO_SetDir (SENSOR_PORT[SENSOR2], SENSOR_PIN[SENSOR2], GPIO_DIR_INPUT);	 //SENSOR2
//		GPIO_SetDir (SENSOR_PORT[SENSOR3], SENSOR_PIN[SENSOR3], GPIO_DIR_INPUT);	 //SENSOR3
//		GPIO_SetDir (SENSOR_PORT[SENSOR4], SENSOR_PIN[SENSOR4], GPIO_DIR_INPUT);	 //SENSOR4
//		GPIO_SetDir (SENSOR_PORT[SENSOR5], SENSOR_PIN[SENSOR5], GPIO_DIR_INPUT);	 //SENSOR5
//		GPIO_SetDir (SENSOR_PORT[SENSOR6], SENSOR_PIN[SENSOR6], GPIO_DIR_INPUT);	 //SENSOR6
//		GPIO_SetDir (SENSOR_PORT[SENSOR7], SENSOR_PIN[SENSOR7], GPIO_DIR_INPUT);	 //SENSOR7
//		GPIO_SetDir (SENSOR_PORT[SENSOR8], SENSOR_PIN[SENSOR8], GPIO_DIR_INPUT);	 //SENSOR8
//		GPIO_SetDir (SENSOR_PORT[SENSOR9], SENSOR_PIN[SENSOR9], GPIO_DIR_INPUT);	 //SENSOR9
//		GPIO_SetDir (SENSOR_PORT[SENSOR10], SENSOR_PIN[SENSOR10], GPIO_DIR_INPUT);	 //SENSOR10
//		GPIO_SetDir (SENSOR_PORT[SENSOR11], SENSOR_PIN[SENSOR11], GPIO_DIR_INPUT);	 //SENSOR11
//		GPIO_SetDir (SENSOR_PORT[SENSOR12], SENSOR_PIN[SENSOR12], GPIO_DIR_INPUT);	 //SENSOR12
//		return 0;
//}
//void vGPIO_intr_init(void)
//{
//		//To enable port2 falling edge interrupt
//		// port2 IO2IntEnF / port0 IO0IntEnF
//		LPC_GPIOINT->IO2IntEnF |= (1<<SENSOR_PIN[SENSOR1]);
//		LPC_GPIOINT->IO2IntEnF |= (1<<SENSOR_PIN[SENSOR2]);
//		LPC_GPIOINT->IO2IntEnF |= (1<<SENSOR_PIN[SENSOR3]);	
//		LPC_GPIOINT->IO2IntEnF |= (1<<SENSOR_PIN[SENSOR4]);
//		LPC_GPIOINT->IO2IntEnF |= (1<<SENSOR_PIN[SENSOR5]);
//		LPC_GPIOINT->IO2IntEnF |= (1<<SENSOR_PIN[SENSOR6]);
//	
//		//To enable port2 rising edge interrupt
//		// port2 IO2IntEnR / port0 IO0IntEnR
//		LPC_GPIOINT->IO2IntEnR |= (1<<SENSOR_PIN[SENSOR1]);
//		LPC_GPIOINT->IO2IntEnR |= (1<<SENSOR_PIN[SENSOR2]);
//		LPC_GPIOINT->IO2IntEnR |= (1<<SENSOR_PIN[SENSOR3]);
//		LPC_GPIOINT->IO2IntEnR |= (1<<SENSOR_PIN[SENSOR4]);
//		LPC_GPIOINT->IO2IntEnR |= (1<<SENSOR_PIN[SENSOR5]);
//		LPC_GPIOINT->IO2IntEnR |= (1<<SENSOR_PIN[SENSOR6]);

//		NVIC_EnableIRQ(EINT3_IRQn);
//}
