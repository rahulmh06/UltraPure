/****************************************************************************
 *   $Id:: uart.h 5751 2010-11-30 23:56:11Z usb00423                        $
 *   Project: NXP LPC17xx UART example
 *
 *   Description:
 *     This file contains UART code header definition.
 *
 ****************************************************************************
 * Software that is described herein is for illustrative purposes only
 * which provides customers with programming information regarding the
 * products. This software is supplied "AS IS" without any warranties.
 * NXP Semiconductors assumes no responsibility or liability for the
 * use of the software, conveys no license or title under any patent,
 * copyright, or mask work right to the product. NXP Semiconductors
 * reserves the right to make changes in the software without
 * notification. NXP Semiconductors also make no representation or
 * warranty that such application will be suitable for the specified
 * use without further testing or modification.
****************************************************************************/
#ifndef __UART_H 
#define __UART_H

#include "FreeRTOS.h"
#include "semphr.h"
#include "task.h"
//#include "timers.h"

#define RX_BUFSIZE 100 //20
#define TX_BUFSIZE 100 //25
#define MSG_END '\n'

typedef enum
{
    UART_NO_PARITY,                		/*!< No parity. */
    UART_ODD_PARITY,                 	/*!< Odd parity. */
    UART_EVEN_PARITY                 	/*!< Even parity. */
} UARTParity_TypeDef;

#define IER_RBR		0x01
#define IER_THRE	0x02
#define IER_RLS		0x04

#define IIR_PEND	0x01
#define IIR_RLS		0x03
#define IIR_RDA		0x02
#define IIR_CTI		0x06
#define IIR_THRE	0x01

#define LSR_RDR		0x01
#define LSR_OE		0x02
#define LSR_PE		0x04
#define LSR_FE		0x08
#define LSR_BI		0x10
#define LSR_THRE	0x20
#define LSR_TEMT	0x40
#define LSR_RXFE	0x80

uint32_t UARTInit( uint32_t PortNum, uint32_t baudrate, uint32_t ucDataBits, UARTParity_TypeDef parity);
uint32_t sendMsgToPC(uint8_t* TxBfr, uint32_t pktSize, uint32_t waitTime);

extern xQueueHandle xQueueUARTRxBuffer, xQueueUARTTxBuffer, xQueueUARTTxBuffer2;
extern xSemaphoreHandle xSemaphoreRxUART;
extern xSemaphoreHandle xMutexTxUART;

#endif /* end __UART_H */
/*****************************************************************************
**                            End Of File
******************************************************************************/
