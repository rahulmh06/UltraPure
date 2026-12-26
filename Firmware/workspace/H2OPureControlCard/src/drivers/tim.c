/*****************************************************************************
*Module name                     :   tim.c

*Module ID                       :

*Purpose of the module           :  

*Author/s                        :   Rahul Mhatre

*Date written                    :   31/12/2017
*Modified on 										 :   

*Modification History
		>   Revision                :
		>   Purpose of Modification :
		>   Modification details    :
		>   Modified date           :
		>   Modified by             :
*****************************************************************************/
#include "lpc17xx.h"
#include "tim.h"

/*****************************************************************************
**          RIT timer used for MODBUS communication tout 
******************************************************************************/

/******************************************************************************
** Function name:        	tim_RIT_init(uint32_t  uSecTout)
**
** Descriptions:        	initialize RIT timer
**
** parameters:            uSecTout time out count in micro-sec. 
** Returned value:        None
** 
******************************************************************************/
uint32_t tim_RIT_init(uint32_t  uSecTout)
{
	
  LPC_SC->PCONP |= (1 << 16);
	LPC_RIT->RICOUNTER = 0;               //set counter to zero
  tim_RIT_disable();
  LPC_RIT->RICOMPVAL = uSecTout* (configCPU_CLOCK_HZ/4000000);   //25 pulses = 1uSec
  NVIC_EnableIRQ(RIT_IRQn);
	return 0;
}

/******************************************************************************
** Function name:        	tim_RIT_enable()
**
** Descriptions:        	Enable RIT timer
**
** parameters:            None
** Returned value:        None
** 
******************************************************************************/
uint32_t tim_RIT_enable(void)
{
		tim_RIT_disable();	
		LPC_RIT->RICOUNTER = 0;               //set counter to zero
		LPC_RIT->RICTRL |= ((0x1<<0)|(0x1<<1)|(0x1<<3));
		return 0;
}

/******************************************************************************
** Function name:        tim_RIT_disable();
**
** Descriptions:        Disable RIT timer
**
** parameters:            None
** Returned value:        None
** 
******************************************************************************/
uint32_t tim_RIT_disable(void)
{
		LPC_RIT->RICTRL = ( LPC_RIT->RICTRL & (~((0x1<<1)|(0x1<<3))) ) | (0x1<<0) ; // remove possibly interrupt
		return 0;
}

/*****************************************************************************
**          RIT timer used for MODBUS communication tout 
******************************************************************************/

/*****************************************************************************
**                  Timer2 / Timer0 as counter for flow.
******************************************************************************/
void tim_TIM0_init(void)
{
	LPC_SC->PCONP |= (1<<1); //Power up Timer0
	LPC_TIM0->CTCR |= (1<< 0); // COUNT_ON_RISING
	LPC_TIM0->CTCR |= (1 << 2); // CAP0.1 is the input pin for which the input signal needs to be connected. (3:2  ==> 00 > pin 1.27 , 01 > pin1.27)
	LPC_PINCON->PINSEL3 |= ((1 << 22)| (1 << 23)); // Make P1.27 as CAP0.1
	LPC_TIM0->TC=0;
	LPC_TIM0->TCR = 0x00; // timer disable
}

void tim_TIM0_start(void)
{
	LPC_TIM0->TCR = 0x01; // timer start
}
void tim_TIM0_stop(void)
{
	LPC_TIM0->TCR = 0x00;  // timer stop
}
//----------------------------------------------------------------
void tim_TIM2_init(void)
{
	LPC_SC->PCONP |= (1<<22); //Power up Timer2
	LPC_TIM2->CTCR |= (1<< 0); // COUNT_ON_RISING
	LPC_TIM2->CTCR |= (1 << 2); // CAP2.1 is the input pin for which the input signal needs to be connected. (3:2  ==> 00 > pin 2.0 , 01 > pin2.1)
	LPC_PINCON->PINSEL0 |= ((1 << 10)| (1 << 11)); // Make P0.5 as CAP2.1
	LPC_TIM2->TC=0;
	LPC_TIM2->TCR = 0x00; // timer disable
}	
void tim_TIM2_start(void)
{
	LPC_TIM2->TCR = 0x01; // timer start
}
void tim_TIM2_stop(void)
{
	LPC_TIM2->TCR = 0x00;  // timer stop
}
/*****************************************************************************
**                  Timer 1 as counter for conductivity.
******************************************************************************/
void tim_TIM1_init(void)
{
	LPC_PINCON->PINSEL3 |= ((1 << 7)| (1 << 6)); // Make P1.19 as CAP1.1
	
	// capture timer 1
	LPC_TIM1->PR   = 0; 			/* Prescalar for 0.00000004 */
	LPC_TIM1->CTCR &= ~0x03; 	// bit 0,1  -> 0 timer mode
	LPC_TIM1->CCR |=(1<<3); 	// capture on rising edge.
	LPC_TIM1->CCR |=(1<<5); // enable interrupt.
	
	NVIC_SetPriority(TIMER1_IRQn, configAPP_INTERRUPT_PRIORITY);
	NVIC_EnableIRQ(TIMER1_IRQn);           /* Enable Timer1 Interrupt */  
	LPC_TIM1->TCR = (1<<0);      /* Start timer by setting the Counter Enable*/
}	
/******************************************************************************/

//	LPC_SC->PCONP |= (1<<SBIT_TIMER1); //Power up Timer1
//	LPC_TIM1->CTCR |= (1<<SBIT_COUNT_ON_RISING) ;//| (1<<SBIT_COUNT_ON_FALLING); // Count on both edges
//	LPC_TIM1->CTCR |= (1 << 2); // CAP1.1 is the input pin for which the input signal needs to be connected. (3:2  ==> 00 > pin 1.0 , 01 > pin1.1)


//void initialize_timer(void);


///*-----------------------------------------------------------*/
//void initialize_timer(void)
//{
//		//initialize gatekeeper timer2
//		LPC_SC->PCONP |= (1<<SBIT_TIMER2); /* Power ON Timer2 */
//		LPC_TIM2->MCR  = (1<<SBIT_MR2I) | (1<<SBIT_MR2R) ;//| (1<<SBIT_MR0S);     /* Clear TC on MR match, stop timer and Generate Interrupt */
//		LPC_TIM2->PR   = getPrescalarForUs(PCLK_TIMER);      /* Prescalar for 1us */
//		LPC_TIM2->MR2  = MiliToMicroSec(INITIAL_TIME);        /* Load timer value to generate delay*/
//		NVIC_EnableIRQ(TIMER2_IRQn);                          /* Enable Timer2 Interrupt */  
//		LPC_TIM2->TCR  = (1 <<SBIT_CNTEN);                    /* Start timer by setting the Counter Enable*/
//		
//	return;
//}

///******************************************************************************/
//unsigned int getPrescalarForUs(uint8_t timerPclkBit)
//{
//    unsigned int pclk,prescalarForUs;
//    pclk = (LPC_SC->PCLKSEL0 >> timerPclkBit) & 0x03;  /* get the pclk info for required timer */

//    switch ( pclk )                                    /* Decode the bits to determine the pclk*/
//    {
//    case 0x00:
//        pclk = SystemCoreClock/4;
//        break;

//    case 0x01:
//        pclk = SystemCoreClock;
//        break; 

//    case 0x02:
//        pclk = SystemCoreClock/2;
//        break; 

//    case 0x03:
//        pclk = SystemCoreClock/8;
//        break;

//    default:
//        pclk = SystemCoreClock/4;
//        break;  
//    }

//    prescalarForUs =pclk/1000000 - 1;                    /* Prescalar for 1us (1000000Counts/sec) */

//    return prescalarForUs;
//}

/*****************************************************************************
**                            End Of File
******************************************************************************/
