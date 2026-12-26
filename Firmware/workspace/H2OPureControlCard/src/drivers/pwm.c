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
#include "output.h"

#define PWMPRESCALE (250-1) //250 PCLK cycles to increment TC by 1 i.e. 100 Micro-second

//pin 27 - P3.25 - PWM1.2 -> SMPS PWM EDI
//pin 43 - P1.27 Enable -1 disable -0

//pin 32 - P1.18 - PWM1.1 -> SMPS PWM PUMP 1
//pin 44 - P1.28 Enable -1 disable -0

//pin 35 - P1.21 - PWM1.3 -> SMPS PWM PUMP 2
//pin 45 - P1.29 Enable -1 disable -0

//pin 40 - P1.26 - PWM1.6 -> SMPS PWM RO
//pin 46 - P0.0 Enable -1 disable -0

//pin 70 - P2.3  - PWM1.4 ->  mcz33996 (PWM)


/*Assuming that PLL0 has been setup with CCLK = 100Mhz and PCLK = 25Mhz.*/

#define PWMENA1 9
#define PWMENA2 10
#define PWMENA3 11
//#define PWMENA4 12
//#define PWMENA5 13
#define PWMENA6 14


void initPWM(void)
{
	LPC_SC->PCONP |= (1<<6); // pwm power on

	// PWM pin configuration ---------------------------------------------------------
	// PWM_1
	//PINSEL7 19:18 P3.25[1] GPIO Port 3.25 Reserved MAT0.0 PWM1.2 -> 11
	LPC_PINCON->PINSEL7 |= ((1<<18)|(1<<19)); //Select PWM1.2 output for Pin3.25

	// PWM_2
	//PINSEL3 5:4 P1.18 GPIO Port 1.18 USB_UP_LED PWM1.1 -> 10
	LPC_PINCON->PINSEL3 |= (1<<5); //Select PWM1.1 output for Pin1.18

	// PWM_3
	//PINSEL3 11:10 P1.21[1] GPIO Port 1.21 MCABORT PWM1.3 -> 10
	LPC_PINCON->PINSEL3 |= (1<<11); //Select PWM1.3 output for Pin1.21

	// PWM_4
	//PINSEL3 21:20 P1.26 GPIO Port 1.26 MCOB1 PWM1.6 -> 10
	LPC_PINCON->PINSEL3 |= (1<<21); //Select PWM1.6 output for Pin1.26

	//PWM 5
	//PINSEL4 7:6 P2.3 GPIO Port 2.3 PWM1.4 -> 01
//	LPC_PINCON->PINSEL4 |= (1<<6); //Select PWM1.4 output for Pin2.3

	//-------------------------------------------------------------

	LPC_PWM1->PCR = 0x0; //Select Single Edge PWM - by default its single Edged so this line can be removed

	LPC_PWM1->PR = PWMPRESCALE; //10 micro-second resolution

	//	updatePulseWidth(PWM_PERIOD,1000); //10000us = 10ms period duration
	LPC_PWM1->MR0 = 1000; //set pulse period

	LPC_PWM1->MCR = (1<<1); //Reset PWM TC on PWM1MR0 match

	//-------------------------------------------------------------

	//	updatePulseWidth(PWM1, 500);
	LPC_PWM1->PCR |= (1<<PWMENA2);

	//	updatePulseWidth(PWM2, 500);
	LPC_PWM1->PCR |= (1<<PWMENA1);

	//	updatePulseWidth(PWM3, 500);
	LPC_PWM1->PCR |= (1<<PWMENA3);

//		updatePulseWidth(PWM4, 500);
	LPC_PWM1->PCR |= (1<<PWMENA6);

//		updatePulseWidth(PWM5, 500);
//	LPC_PWM1->PCR |= (1<<PWMENA4);

	//------------------------------------------------------------------
	LPC_PWM1->TCR = (1<<1); //Reset PWM TC & PR

	LPC_PWM1->TCR = ((1<<0) | (1<<2)); //enable counters and PWM Mode

	//PWM Generation goes active now!
}

void updatePulseWidth(unsigned int pwmId, unsigned int persent_pulseWidth)
{

	persent_pulseWidth = 1000-persent_pulseWidth;

	if(persent_pulseWidth > 950){
		persent_pulseWidth=950;
	}else if(persent_pulseWidth < 50){
		persent_pulseWidth=50;
	}

	switch(pwmId){
	case PWM1:
		LPC_PWM1->MR2 = persent_pulseWidth; //Update MR2 with new value
//				LPC_PWM1->LER |= (1<<2);
		break;
	case PWM2:
		LPC_PWM1->MR1 = persent_pulseWidth; //Update MR1 with new value
//				LPC_PWM1->LER |= (1<<1);
		break;
	case PWM3:
		LPC_PWM1->MR3 = persent_pulseWidth; //Update MR3 with new value
//				LPC_PWM1->LER |= (1<<3);
		break;
	case PWM4:
		LPC_PWM1->MR6 = persent_pulseWidth; //Update MR6 with new value
//				LPC_PWM1->LER |= (1<<6);
		break;
//	case PWM5:
//		LPC_PWM1->MR4 = persent_pulseWidth; //Update MR4 with new value
//				LPC_PWM1->LER |= (1<<4);
//		break;
//	case PWM6:
//		LPC_PWM1->MR5 = persent_pulseWidth; //Update MR5 with new value
////				LPC_PWM1->LER |= (1<<5);
//		break;
	default:
		break;
	}
	LPC_PWM1->LER = (1<<0)|(1<<1)|(1<<2)|(1<<3)|(1<<6);//|(1<<4)|(1<<5)|(1<<6);

}


/*****************************************************************************
 **                            End Of File
 ******************************************************************************/
