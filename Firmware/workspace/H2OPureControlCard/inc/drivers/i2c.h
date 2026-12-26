/******************************************************************************
Information:
File Name : i2c.h
Author(s) : Nic McDonald
Project : Quadrotor
Hardware : LPCXpresso LPC1768
Purpose : I2C Driver
******************************************************************************
Modification History:
Revision Date Author Description of Revision
1.00 03/04/2011 NGM initial
******************************************************************************
Warning:
This I2C implementation is only for master mode. It also only
gives one transfer per transaction. This means that this driver
only does 'send' or 'receive' per function call. The user
functions 'receive' and 'send' are NOT thread safe.
*****************************************************************************/
#ifndef _I2C_H_
#define _I2C_H_

#include "FreeRTOS.h"
#include "semphr.h"

#include "LPC17xx.h"
 
/* defines */
#define MODE_25kbps 25000
#define MODE_100kbps 100000
#define MODE_400kbps 400000
#define MODE_1Mbps 1000000

extern volatile SemaphoreHandle_t xMutex_i2c1, xMutex_i2c2;

// Initialize the I2C hardware.
void i2c1_init(uint32_t i2c_freq, uint8_t int_pri);
void i2c2_init(uint32_t i2c_freq, uint8_t int_pri);
 
// Performs a I2C master send function.
// Returns the number of bytes sent successfully.
// Returns 0xFFFFFFFF if slave did not response on bus.
// This is NOT thread safe.
uint32_t i2c1_send(uint8_t address, uint8_t* buffer, uint32_t length);
uint32_t i2c2_send(uint8_t address, uint8_t* buffer, uint32_t length);
 
// Performs a I2C master receive function.
// Returns the number of bytes received successfully.
// Returns 0xFFFFFFFF if slave did not response on bus.
// This is NOT thread safe.
uint32_t i2c1_receive(uint8_t address, uint8_t* buffer, uint32_t length, uint8_t startaswrite);
uint32_t i2c2_receive(uint8_t address, uint8_t* buffer, uint32_t length, uint8_t startaswrite);
 
/*** DEBUG ***/uint8_t* i2c1_stat_buf(void);
/*** DEBUG ***/uint32_t i2c1_stat_pos(void);
/*** DEBUG ***/uint8_t* i2c2_stat_buf(void);
/*** DEBUG ***/uint32_t i2c2_stat_pos(void);
 
#endif /* _I2C_H_ */
