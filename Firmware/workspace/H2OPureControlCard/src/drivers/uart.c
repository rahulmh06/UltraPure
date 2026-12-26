/*****************************************************************************
 *Module name                     :   uart.c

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
#include "uart.h"

#define XTAL        (100000000UL)        /* Oscillator frequency               */

///**Queue for UART serial receive transmit buffer*/
xQueueHandle xQueueUARTRxBuffer = NULL;
xQueueHandle xQueueUARTTxBuffer = NULL;
//xQueueHandle xQueueUARTTxBuffer2 = NULL;


///** semaphore for UART transmit/receive */
//xSemaphoreHandle xSemaphoreTxForUART = NULL;

xSemaphoreHandle xSemaphoreRxUART = NULL;
xSemaphoreHandle xMutexTxUART = NULL;

volatile uint32_t UART0Status;
volatile uint8_t UART0TxEmpty = 1;

/*****************************************************************************
 ** Function name:		UART0_IRQHandler
 **
 ** Descriptions:		UART0 interrupt handler
 **
 ** parameters:			None
 ** Returned value:		None
 **
 *****************************************************************************/
void UART0_IRQHandler (void)
{
	uint8_t IIRValue, LSRValue;
	uint8_t uiDummy ,uiTx;
	portBASE_TYPE xHigherPriorityTaskWoken = pdFALSE;

	IIRValue = LPC_UART0->IIR;

	IIRValue >>= 1;			/* skip pending bit in IIR */
	IIRValue &= 0x07;			/* check bit 1~3, interrupt identification */
	if ( IIRValue == IIR_RLS )		/* Receive Line Status */
	{
		LSRValue = LPC_UART0->LSR;
		/* Receive Line Status */
		if ( LSRValue & (LSR_OE|LSR_PE|LSR_FE|LSR_RXFE|LSR_BI) )
		{
			/* There are errors or break interrupt */
			/* Read LSR will clear the interrupt */
			UART0Status = LSRValue;
			uiDummy = LPC_UART0->RBR;		/* Dummy read on RX to clear
								interrupt, then bail out */
			return;
		}
		if ( LSRValue & LSR_RDR )	/* Receive Data Ready */
		{
			/* If no error on RLS, normal ready, save into the data buffer. */
			/* Note: read RBR will clear the interrupt */
			uiDummy = LPC_UART0->RBR;
		}
	}
	else if ( IIRValue == IIR_RDA )	/* Receive Data Available */
	{
		/* Receive Data Available */

		//need to check buffer overflow

		uiDummy = LPC_UART0->RBR;
		if(xQueueUARTRxBuffer != NULL){
			xQueueSendToBackFromISR(xQueueUARTRxBuffer,&uiDummy,0);
		}

		/*As soon as end character received release the semaphore and switch the tasks*/
		if(uiDummy == MSG_END){
			xSemaphoreGiveFromISR(xSemaphoreRxUART, &xHigherPriorityTaskWoken);
		}
	}
	else if ( IIRValue == IIR_CTI )	/* Character timeout indicator */
	{
		/* Character Time-out indicator */
		UART0Status |= 0x100;		/* Bit 9 as the CTI error */
	}
	else if ( IIRValue == IIR_THRE )	/* THRE, transmit holding register empty */
	{
		/* THRE interrupt */
		LSRValue = LPC_UART0->LSR;

		if ( LSRValue & LSR_THRE ) /* Check status in the LSR to see if valid data in U0THR or not */
		{
			if(UART0TxEmpty==0){
				if(xQueueReceiveFromISR(xQueueUARTTxBuffer, &uiTx, NULL) == pdTRUE){
					LPC_UART0->THR = uiTx;
				}else{
					UART0TxEmpty = 1;
				}
			}
		}
		else
		{
			UART0TxEmpty = 1;
		}
	}
}

/*****************************************************************************/

uint32_t sendMsgToPC(uint8_t* TxBfr, uint32_t pktSize, uint32_t waitTime)
{
	uint32_t	count, chkSm;
	uint8_t ucTxbyte, chksum_lo, chksum_hi, availSize;

	count=0;
	chkSm=0;

	if(xSemaphoreTake(xMutexTxUART,waitTime) != pdTRUE){ // to fill multiple messages in sequence
		return pdFAIL;
	}

	availSize = uxQueueSpacesAvailable(xQueueUARTTxBuffer);
	if(availSize < TX_BUFSIZE/4 ){ //(pktSize+6)

		//start transmission if not in progress
		if(UART0TxEmpty==1){
			if(xQueueReceive(xQueueUARTTxBuffer, &ucTxbyte, 0) == pdTRUE){
				UART0TxEmpty=0;
				LPC_UART0->THR = ucTxbyte;
			}
		}

		//vTaskDelay(pktSize+6+5/portTICK_PERIOD_MS);
		vTaskDelay((TX_BUFSIZE/2)/portTICK_PERIOD_MS);
	}
	if(availSize==TX_BUFSIZE){xQueueReset(xQueueUARTTxBuffer);}

	//stx
	ucTxbyte = '<';
	if(xQueueSendToBack(xQueueUARTTxBuffer, &ucTxbyte, 0) != pdPASS){
		xSemaphoreGive(xMutexTxUART);
		return pdFAIL;
	}
	chkSm +='<';

	// fill buffer
	for(count=0;count<pktSize;count++){
		if(xQueueSendToBack(xQueueUARTTxBuffer,&TxBfr[count],0) != pdPASS){
			xSemaphoreGive(xMutexTxUART);
			return pdFAIL;
		}
		chkSm += TxBfr[count];
	}

	//etx
	ucTxbyte = '>';
	if(xQueueSendToBack(xQueueUARTTxBuffer, &ucTxbyte, 0) != pdPASS){
		xSemaphoreGive(xMutexTxUART);
		return pdFAIL;
	}
	chkSm +='>';

	chksum_hi = (chkSm >> 4) & 0x0F;
	chksum_lo = chkSm & 0x0F;

	chksum_hi += (chksum_hi > 9) ?  '7' : '0';
	if(xQueueSendToBack(xQueueUARTTxBuffer, &chksum_hi, 0) != pdPASS){
		xSemaphoreGive(xMutexTxUART);
		return pdFAIL;
	}

	chksum_lo += (chksum_lo > 9) ?  '7' : '0';
	if(xQueueSendToBack(xQueueUARTTxBuffer, &chksum_lo, 0) != pdPASS){
		xSemaphoreGive(xMutexTxUART);
		return pdFAIL;
	}

	ucTxbyte = MSG_END;
	if(xQueueSendToBack(xQueueUARTTxBuffer, &ucTxbyte, 0) != pdPASS){
		xSemaphoreGive(xMutexTxUART);
		return pdFAIL;
	}

	//start transmission if not in progress
	if(UART0TxEmpty==1){
		if(xQueueReceive(xQueueUARTTxBuffer, &ucTxbyte, 0) == pdTRUE){
			UART0TxEmpty=0;
			LPC_UART0->THR = ucTxbyte;
		}
	}

	xSemaphoreGive(xMutexTxUART);
	return pdPASS;
}

/*****************************************************************************
 ** Function name:		UARTInit
 **
 ** Descriptions:		Initialize UART port, setup pin select,
 **						clock, parity, stop bits, FIFO, etc.
 **
 ** parameters:			portNum(0/1/2/3) and UART baudrate
 ** Returned value:		true or false
 **
 *****************************************************************************/
uint32_t UARTInit( uint32_t PortNum, uint32_t baudrate, uint32_t ucDataBits, UARTParity_TypeDef parity)
{
	uint32_t Fdiv;
	uint32_t pclkdiv, pclk, pclcr;

	if ( PortNum == 0 ){
		LPC_SC->PCONP |= (1<<3); // UART0 power/clock control bit.
		//		LPC_SC->PCLKSEL0 &= ~0x0000C000; // Peripheral clock selection for UART0. -> 00 -> 1/4 of the SystemFrequency.

		pclkdiv = (LPC_SC->PCLKSEL0 >> 6) & 0x03;
		switch ( pclkdiv ){
		case 0x00:
		default:
			pclk = XTAL/4; 
			break;
		case 0x01:
			pclk = XTAL;
			break; 
		case 0x02:
			pclk = XTAL/2;
			break; 
		case 0x03:
			pclk = XTAL/8;
			break;
		}

		switch (ucDataBits){
		case 0x08:
		default:
			pclcr = 0x03; 
			break;
		case 0x07:
			pclcr = 0x02; 
			break; 
		case 0x06:
			pclcr = 0x01; 
			break; 
		case 0x05:
			pclcr = 0x00; 
			break;
		}

		// 1 stop bit only. (pclcr)

		switch(parity){
		case UART_NO_PARITY:										/*!< No parity. */
		default:
			// no action
			break; 				
		case UART_ODD_PARITY:
			pclcr |= 0x08;												/*!< enable parity + Odd parity. */
			break; 				
		case UART_EVEN_PARITY:
			pclcr |= 0x18;												/*!< enable parity + Even parity. */
			break; 				
		}

		LPC_UART0->LCR = pclcr;		

		LPC_UART0->LCR |=0x80;
		Fdiv = ( pclk / 16 ) / baudrate ;	/*baud rate */
		LPC_UART0->DLM = Fdiv / 256;							
		LPC_UART0->DLL = Fdiv % 256;
		LPC_UART0->LCR &=~0x80;		/* DLAB = 0 */

		LPC_UART0->FCR = 0x07;		/* Enable and reset TX and RX FIFO. (depth interrupt on 1)*/

		LPC_PINCON->PINSEL0 &= ~0x000000F0;
		LPC_PINCON->PINSEL0 |= 0x00000050;  /* RxD0 is P0.3 and TxD0 is P0.2 */

		NVIC_SetPriority(UART0_IRQn, configAPP_INTERRUPT_PRIORITY);
		NVIC_EnableIRQ(UART0_IRQn);

		LPC_UART0->IER = IER_RBR | IER_THRE | IER_RLS;	/* Enable UART0 interrupt */
		//		LPC_UART0->IER = IER_RLS;	/* Enable UART0 interrupt */
		//		LPC_UART0->IER = IER_THRE;

		return( pdPASS );
	}
	return( pdFAIL ); 
}

/*****************************************************************************
 **                            End Of File
 ******************************************************************************/
