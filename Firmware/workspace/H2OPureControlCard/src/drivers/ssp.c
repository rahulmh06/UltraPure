/*----------------------------------------------------------------------------
 *      RL-ARM - FlashFS
 *----------------------------------------------------------------------------
 *      Name:    spi.c 
 *      Purpose: Serial Peripheral Interface Driver  
  *----------------------------------------------------------------------------
 *      This code is part of the RealView Run-Time Library.
 *      Copyright (c) 2004-2009 KEIL - An ARM Company. All rights reserved.
 *---------------------------------------------------------------------------*/

#include <LPC17xx.H>                          /* LPC17xx definitions         */
#include "ssp.h"

/* SSPxSR - bit definitions. */
#define TFE     0x01
#define TNF     0x02
#define RNE     0x04
#define RFF     0x08
#define BSY     0x10

volatile SemaphoreHandle_t xMutex_ssp=NULL;
volatile SemaphoreHandle_t xSemaphore_ssp_DataReady=NULL;
volatile uint8_t recved_data;
volatile uint8_t dataready;

void ssp_hi_speed (unsigned short on);
/*----------------------------------------------------------------------------
 *      SPI Driver Functions
 *----------------------------------------------------------------------------
 *  Required functions for SPI driver module:
 *   - void spi_init ()
 *   - U8   spi_send (U8 outb)
 *   - void spi_hi_speed (BOOL on)
 *---------------------------------------------------------------------------*/

/*--------------------------- spi_init --------------------------------------*/

void SSP_Init (void) {
		uint8_t dummy;

		/* Create a mutex type semaphore to guard ssp. */
		xMutex_ssp = xSemaphoreCreateMutex();

		if( xMutex_ssp != NULL )
		{
		 /* The semaphore was created successfully and
		 can be used. */
		}
		xSemaphore_ssp_DataReady = xSemaphoreCreateBinary();
		if( xSemaphore_ssp_DataReady != NULL )
		{
		 /* The semaphore was created successfully and
		 can be used. */
		}
	 
		/* Initialize and enable the SSP Interface module. */
		LPC_SC->PCLKSEL1 |= (0x3<<10);							// clock select for periferal
		ssp_hi_speed(0);
	
		/* Pin as SSP0 */
		/* Configure the Pinfunctions for SPI */
		LPC_PINCON->PINSEL3 |= (0x3 << 8);					//(SCK_PIN,SPI_FUNCTION)
		LPC_PINCON->PINSEL3 |= (0x3 << 14);					//(MISO_PIN,SPI_FUNCTION)
		LPC_PINCON->PINSEL3 |= (0x3 << 16);					//(MOSI_PIN,SPI_FUNCTION)
		/* Configure the SSEL pin as GPIO */

		//LPC_SSP0->CR0  = 0x0000007;              /* 8Bit, CPOL=0, CPHA=0        */
		LPC_SSP0->CR0  = 0x0000087;              /* 8Bit, CPOL=0, CPHA=1   changed for AD1118 (read data problem)      */
		
		LPC_SSP0->CR1  = 0x0002;                 /* SSP0 enable, master         */
		LPC_SSP0->DMACR = 0;											//dissable DMA
	  dummy=LPC_SSP0->DR;
		
		NVIC_SetPriority(SSP0_IRQn, configAPP_INTERRUPT_PRIORITY);
		NVIC_EnableIRQ(SSP0_IRQn); /* Enable the SSP Interrupt */
		
		/* Set SSPINMS registers to enable interrupts */
		/* enable  interrupts */
		LPC_SSP0->IMSC =  (1<<0)|(1<<1); // no has not been read for a "time-out period".
		
		LPC_SC->PCONP       |= (1 << 21);           /* The SSP0 interface power/clock control bit. */
		if (dummy){} // to ignore warnig of unused veriable.
}

/*--------------------------- IRQ handler --------------------------------------*/
void SSP0_IRQHandler(void)
{
	unsigned int isrMask;
	static portBASE_TYPE xHigherPriorityTaskWoken;
	
	isrMask = LPC_SSP0->MIS; //(cause of interrupt)	
	LPC_SSP0->ICR = isrMask; // clear interrupt	
	
	xSemaphoreGiveFromISR(xSemaphore_ssp_DataReady, &xHigherPriorityTaskWoken);
	if (xHigherPriorityTaskWoken != pdFALSE) {
		portEND_SWITCHING_ISR(xHigherPriorityTaskWoken);
	}
}
/*--------------------------- spi_hi_speed ----------------------------------*/

void ssp_hi_speed (unsigned short on) {
  /* Set a SPI clock speed to desired value. */

  if (on) {
    /* Max. 12 MBit used for Data Transfer. */
    LPC_SSP0->CPSR = 10;                      /* 100MHz / 10 = 10MBit        */
  }
  else {
    /* Max. 400 kBit used in Card Initialization. */
    LPC_SSP0->CPSR = 250;                     /* 100MHz / 250 = 400kBit      */
  }
}

/*--------------------------- spi_send --------------------------------------*/

void ssp_send (uint8_t* out_data, uint8_t nBytes) {
  /* Write and Read a bytes on SPI interface. */
  uint8_t count; 
	
//	if(mode == 1){
//		LPC_SSP0->CR0  = 0x0000087;              /* 8Bit, CPOL=0, CPHA=1   changed for AD1118 (read data problem)      */
//	}else{
//		LPC_SSP0->CR0  = 0x0000007;              /* 8Bit, CPOL=0, CPHA=0        */
//	}
	
	xSemaphoreTake(xSemaphore_ssp_DataReady, 0); // clear pending 
	for(count=0;count<nBytes;count++){
		LPC_SSP0->DR = out_data[count];
		xSemaphoreTake(xSemaphore_ssp_DataReady, portMAX_DELAY);	
		out_data[count] = LPC_SSP0->DR;
	}
}

/*----------------------------------------------------------------------------
 * end of file
 *---------------------------------------------------------------------------*/
