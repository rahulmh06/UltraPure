/*****************************************************************************
*Module name                     :   pwm.c

*Module ID                       :

*Purpose of the module           :  

*Author/s                        :   Rahul Mhatre

*Date written                    :   22/06/2019
*Modified on 										 :   

*Modification History
		>   Revision                :
		>   Purpose of Modification :
		>   Modification details    :
		>   Modified date           :
		>   Modified by             :
*****************************************************************************/
#include "lpc17xx.h"
#include "pwm.h"

#define PWMPRESCALE (250-1) //25 PCLK cycles to increment TC by 1 i.e. 10 Micro-second

void initPWM(void)
{
	
	/*Assuming that PLL0 has been setup with CCLK = 100Mhz and PCLK = 25Mhz.*/
	//Pin 2.3, 3.25, 1.18, 1.21, 1.26
	//PINSEL3 5:4 P1.18 GPIO Port 1.18 USB_UP_LED PWM1.1 -> 10
	LPC_PINCON->PINSEL3 |= (1<<5); //Select PWM1.1 output for Pin1.18
	//PINSEL7 19:18 P3.25[1] GPIO Port 3.25 Reserved MAT0.0 PWM1.2 -> 11
	LPC_PINCON->PINSEL7 |= (1<<18)|(1<<19); //Select PWM1.2 output for Pin3.25
	//PINSEL3 11:10 P1.21[1] GPIO Port 1.21 MCABORT PWM1.3 -> 10
	LPC_PINCON->PINSEL3 |= (1<<11); //Select PWM1.3 output for Pin1.21
	//PINSEL4 7:6 P2.3 GPIO Port 2.3 PWM1.4 -> 01
	LPC_PINCON->PINSEL4 |= (1<<6); //Select PWM1.4 output for Pin2.3
	//PINSEL3 21:20 P1.26 GPIO Port 1.26 MCOB1 PWM1.6 -> 10
	LPC_PINCON->PINSEL3 |= (1<<21); //Select PWM1.6 output for Pin1.26

	LPC_PWM1->PCR = 0x0; //Select Single Edge PWM - by default its single Edged so this line can be removed
	LPC_PWM1->PR = PWMPRESCALE; //10 micro-second resolution
	//LPC_PWM1->MR0 = 10000; //100000us = 100ms period duration
	LPC_PWM1->MR0 = 1000; //10000us = 10ms period duration
	
	LPC_PWM1->MR1 = 0; // default on time is 0 
	LPC_PWM1->MR2 = 0; // default on time is 0 
	LPC_PWM1->MR3 = 0; // default on time is 0 
	LPC_PWM1->MR4 = 0; // default on time is 0 
	LPC_PWM1->MR5 = 0; // default on time is 0 
	LPC_PWM1->MR6 = 0; // default on time is 0 
	
	LPC_PWM1->MCR = (1<<1); //Reset PWM TC on PWM1MR0 match
	
	LPC_PWM1->LER = (1<<6)|(1<<5)|(1<<4)|(1<<3)|(1<<2)|(1<<1)|(1<<0); //update values in MR0, MR1, MR2, MR3, MR4, MR5, MR6
	
	LPC_PWM1->PCR = (1<<14)|(1<<12)|(1<<11)|(1<<10)|(1<<9); //enable PWM output
	
	LPC_PWM1->TCR = (1<<1); //Reset PWM TC & PR

	LPC_SC->PCONP |= (1<<5); // pwm power on
	
	LPC_PWM1->TCR = (1<<0) | (1<<3); //enable counters and PWM Mode

	//PWM Generation goes active now!
}

void updatePulseWidth(unsigned int pwmId, unsigned int persent_pulseWidth)
{
	switch(pwmId){
		case PWM1:
				LPC_PWM1->MR2 = persent_pulseWidth; //Update MR2 with new value			
				LPC_PWM1->LER |= (1<<2); 
			break;
		case PWM2:
				LPC_PWM1->MR1 = persent_pulseWidth; //Update MR1 with new value			
				LPC_PWM1->LER |= (1<<1); 
			break;
		case PWM3:
				LPC_PWM1->MR3 = persent_pulseWidth; //Update MR3 with new value			
				LPC_PWM1->LER |= (1<<3); 
			break;
		case PWM4:
				LPC_PWM1->MR6 = persent_pulseWidth; //Update MR6 with new value			
				LPC_PWM1->LER |= (1<<6); 
			break;
		case PWM5:
				LPC_PWM1->MR4 = persent_pulseWidth; //Update MR4 with new value			
				LPC_PWM1->LER |= (1<<4); 
			break;
		case PWM6:
				LPC_PWM1->MR5 = persent_pulseWidth; //Update MR5 with new value			
				LPC_PWM1->LER |= (1<<5); 
			break;
		
		default:
			break;
		}
}


/*****************************************************************************
**                            End Of File
******************************************************************************/
