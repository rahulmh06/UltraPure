/*****************************************************************************
 Information:
   File Name  :  i2c.c
   Author(s)  :  Nic McDonald
   Project    :  Quadrotor
   Hardware   :  LPC1768
   Purpose    :  I2C Driver

 ******************************************************************************
 Modification History:
   Revision   Date         Author    Description of Revision
   1.00       03/04/2011   NGM       initial

 *****************************************************************************/
#include "i2c.h"
#include "status_indicator.h"

// I2C control bits
#define AA      (1 << 2)
#define SI      (1 << 3)
#define STO     (1 << 4)
#define STA     (1 << 5)
#define I2EN    (1 << 6)
#define I2SCLH_SCLH			0x00000080  /* I2C SCL Duty Cycle High Reg */
#define I2SCLL_SCLL			0x00000080  /* I2C SCL Duty Cycle Low Reg */

// pointers setup by users functions
static volatile uint8_t  i2c1_slave_address,i2c2_slave_address; 
static volatile uint8_t  *i2c1_buf, *i2c2_buf;
static volatile uint32_t i2c1_buf_len, i2c2_buf_len;
static volatile uint32_t i2c1_num_transferred, i2c2_num_transferred;
static volatile uint32_t i2c1_busy, i2c2_busy;
static volatile uint32_t i2c1_readwrite, i2c2_readwrite;
static volatile uint8_t  i2c1_start_as_write, i2c2_start_as_write; 

//semaphore 
volatile SemaphoreHandle_t xSemaphore_i2c1_DataReady=NULL, xSemaphore_i2c2_DataReady=NULL;
volatile SemaphoreHandle_t xMutex_i2c1, xMutex_i2c2;

static uint8_t to_i2c1_read_address(uint8_t address);
static uint8_t to_i2c1_write_address(uint8_t address);
static uint8_t to_i2c2_read_address(uint8_t address);
static uint8_t to_i2c2_write_address(uint8_t address);

/*************DEBUG**************************************************************************************/
uint8_t i2c1_status_buf[100], i2c2_status_buf[100];
uint32_t i2c1_status_pos=0, i2c2_status_pos=0;
uint8_t* i2c1_stat_buf(void) {return i2c1_status_buf;}
uint32_t i2c1_stat_pos(void) {return i2c1_status_pos;}
uint8_t* i2c2_stat_buf(void) {return i2c2_status_buf;}
uint32_t i2c2_stat_pos(void) {return i2c2_status_pos;}
/*************DEBUG**************************************************************************************/

LPC_I2C_TypeDef		*i2c1_regs, *i2c2_regs;
IRQn_Type         i2c1_irqn, i2c2_irqn;
//uint32_t i2c2_ignore_data_nack = 0;

void i2c1_init(uint32_t i2c_freq, uint8_t int_pri) {
	uint32_t pclk, fdiv;

	/* Create a mutex type semaphore to guard i2c1. */
	xMutex_i2c1 = xSemaphoreCreateMutex();

	// setup initial state
	i2c1_busy = 0;

	xSemaphore_i2c1_DataReady = xSemaphoreCreateBinary();
	if( xSemaphore_i2c1_DataReady != NULL )
	{
		/* The semaphore was created successfully and
		 can be used. */
	}

	i2c1_buf = 0;
	i2c1_buf_len = 0;
	i2c1_num_transferred = 0;

	i2c1_regs = LPC_I2C1;
	i2c1_irqn = I2C1_IRQn;

	// give power to the I2C1 hardware
	LPC_SC->PCONP |= (1 << 19);

	// set PIO0.19 and PIO0.20 to I2C1 SDA and SCK
	LPC_PINCON->PINSEL1 |= (1 << 7)|(1 << 6);
	LPC_PINCON->PINSEL1 |= (1 << 9)|(1 << 8);

	// set peripheral clock selection for I2C1
	//LPC_SC->PCLKSEL1 &= ~(3 << 7); // clear bits 00 (/4)
	//LPC_SC->PCLKSEL1 |=  (1 << 6); // set to "01" (full speed)
	pclk = SystemCoreClock;

	// clear all flags
	i2c1_regs->I2CONCLR = AA | SI | STO | STA | I2EN;
	i2c1_regs->I2CONCLR = SI;

	// determine the frequency divider and set corresponding registers
	// this makes a 50% duty cycle
	fdiv = pclk / i2c_freq;
	i2c1_regs->I2SCLL = fdiv >> 1; // fdiv / 2
	i2c1_regs->I2SCLH = fdiv - (fdiv >> 1); // compensate for odd dividers

	// install interrupt handler
	NVIC_SetPriority(i2c1_irqn, configAPP_INTERRUPT_PRIORITY);
	NVIC_EnableIRQ(i2c1_irqn);

	// set the priority of the interrupt
	//NVIC_SetPriority(i2c1_irqn, int_pri); // '0' is highest

	// enable the I2C (master only)
	i2c1_regs->I2CONSET = I2EN;

}

void i2c2_init(uint32_t i2c_freq, uint8_t int_pri) {
	uint32_t pclk, fdiv;

	/* Create a mutex type semaphore to guard i2c2. */
	xMutex_i2c2 = xSemaphoreCreateMutex();

	// setup initial state
	i2c2_busy = 0;

	xSemaphore_i2c2_DataReady = xSemaphoreCreateBinary();
	if( xSemaphore_i2c2_DataReady != NULL )
	{
		/* The semaphore was created successfully and
		 can be used. */
	}

	i2c2_buf = 0;
	i2c2_buf_len = 0;
	i2c2_num_transferred = 0;

	i2c2_regs = LPC_I2C2;
	i2c2_irqn = I2C2_IRQn;

	// give power to the I2C2 hardware
	LPC_SC->PCONP |= (1 << 26);

	// set PIO0.10 and PIO0.11 to I2C2 SDA and SCK
	LPC_PINCON->PINSEL0 |= (1 << 21);
	LPC_PINCON->PINSEL0 |= (1 << 23);

	// set peripheral clock selection for I2C2
	//LPC_SC->PCLKSEL1 &= ~(3 << 21); // clear bits 00 (/4)
	LPC_SC->PCLKSEL1 |=  (1 << 20); // set to "01" (full speed)
	pclk = SystemCoreClock;

	// clear all flags
	i2c2_regs->I2CONCLR = AA | SI | STO | STA | I2EN;
	i2c2_regs->I2CONCLR = SI;

	// determine the frequency divider and set corresponding registers
	// this makes a 50% duty cycle
	fdiv = pclk / i2c_freq;
	i2c2_regs->I2SCLL = fdiv >> 1; // fdiv / 2
	i2c2_regs->I2SCLH = fdiv - (fdiv >> 1); // compensate for odd dividers

	// install interrupt handler
	NVIC_SetPriority(i2c2_irqn, configAPP_INTERRUPT_PRIORITY);
	NVIC_EnableIRQ(i2c2_irqn);

	// set the priority of the interrupt
	//NVIC_SetPriority(i2c2_irqn, int_pri); // '0' is highest

	// enable the I2C (master only)
	i2c2_regs->I2CONSET = I2EN;

}

uint32_t i2c1_send(uint8_t address, uint8_t* buffer, uint32_t length) {

	// check software FSM
	if (i2c1_busy)
		//error_led_trap(0x11000001, i2c0_busy, 0, 0, 0, 0, 0, 0, 0);
		return 0;

	xSemaphoreTake(xSemaphore_i2c1_DataReady, 0); // clear pending

	// set to status to 'busy'
	i2c1_busy = 1;
	i2c1_readwrite = 0x1;

	// setup pointers
	//slave_address = to_write_address(address);
	i2c1_start_as_write =1;
	i2c1_slave_address = address;
	i2c1_buf = buffer;
	i2c1_buf_len = length;
	i2c1_num_transferred = 0;

	// trigger a start condition
	i2c1_regs->I2CONSET = STA;

	xSemaphoreTake(xSemaphore_i2c1_DataReady, portMAX_DELAY);

	// wait for completion
	while (i2c1_busy);

	// get how many bytes were transferred
	return i2c1_num_transferred;
}

uint32_t i2c2_send(uint8_t address, uint8_t* buffer, uint32_t length) {

	// check software FSM
	if (i2c2_busy)
		//error_led_trap(0x11000001, i2c0_busy, 0, 0, 0, 0, 0, 0, 0);
		return 0;

	xSemaphoreTake(xSemaphore_i2c2_DataReady, 0); // clear pending
	// set to status to 'busy'
	i2c2_busy = 1;
	i2c2_readwrite = 0x1;

	// setup pointers
	//slave_address = to_write_address(address);
	i2c2_start_as_write =1;
	i2c2_slave_address = address;
	i2c2_buf = buffer;
	i2c2_buf_len = length;
	i2c2_num_transferred = 0;

	// trigger a start condition
	i2c2_regs->I2CONSET = STA;

	xSemaphoreTake(xSemaphore_i2c2_DataReady, portMAX_DELAY);

	// wait for completion
	while (i2c2_busy);

	// get how many bytes were transferred
	return i2c2_num_transferred;
}

uint32_t i2c1_receive(uint8_t address, uint8_t* buffer, uint32_t length, uint8_t startaswrite) {
	// check software FSM
	if (i2c1_busy)
		//error_led_trap(0x11000002, i2c0_busy, 0, 0, 0, 0, 0, 0, 0);
		return 0;

	xSemaphoreTake(xSemaphore_i2c1_DataReady, 0); // clear pending

	// set to status to 'busy'
	i2c1_busy = 1;
	i2c1_readwrite = 0;

	// setup pointers
	//slave_address = to_read_address(address);
	i2c1_start_as_write =startaswrite;
	i2c1_slave_address = address;
	i2c1_buf = buffer;
	i2c1_buf_len = length;
	i2c1_num_transferred = 0;

	// trigger a start condition
	i2c1_regs->I2CONSET = STA;

	xSemaphoreTake(xSemaphore_i2c1_DataReady, portMAX_DELAY);

	// wait for completion
	while (i2c1_busy);

	// get how many bytes were transferred
	return i2c1_num_transferred;
}

uint32_t i2c2_receive(uint8_t address, uint8_t* buffer, uint32_t length, uint8_t startaswrite) {
	// check software FSM
	if (i2c2_busy)
		//error_led_trap(0x11000002, i2c0_busy, 0, 0, 0, 0, 0, 0, 0);
		return 0;

	xSemaphoreTake(xSemaphore_i2c2_DataReady, 0); // clear pending
	// set to status to 'busy'
	i2c2_busy = 1;
	i2c2_readwrite = 0;

	// setup pointers
	//slave_address = to_read_address(address);
	i2c2_start_as_write =startaswrite;
	i2c2_slave_address = address;
	i2c2_buf = buffer;
	i2c2_buf_len = length;
	i2c2_num_transferred = 0;

	// trigger a start condition
	i2c2_regs->I2CONSET = STA;

	xSemaphoreTake(xSemaphore_i2c2_DataReady, portMAX_DELAY);

	// wait for completion
	while (i2c2_busy);

	// get how many bytes were transferred
	return i2c2_num_transferred;
}

void I2C1_IRQHandler(void) {
	// get reason for interrupt
	uint8_t status;
	static portBASE_TYPE xHigherPriorityTaskWoken;
	xHigherPriorityTaskWoken = pdFALSE;

	status = i2c1_regs->I2STAT;

	// ignore data nack when control is true
	//if ((status == 0x30) && (ignore_data_nack))
	//        status = 0x28;

	// LPC17xx User Manual page 443:
	//      "...read and write to [I2DAT] only while ... the SI bit is set"
	//      "Data in I2DAT remains stable as long as the SI bit is set."

	/**************************************DEBUG************************************************************/
	i2c1_status_buf[i2c1_status_pos] = status;
	i2c1_status_pos++;
	if (i2c1_status_pos > 99)
		i2c1_status_pos = 0;
	/**************************************DEBUG************************************************************/
	switch(status) {
	// Int: start condition has been transmitted
	// Do:  send SLA+R or SLA+W
	case 0x08:
		//regs->I2DAT = slave_address; // formatted by send or receive
		if(i2c1_start_as_write){
			i2c1_regs->I2DAT = to_i2c1_write_address(i2c1_slave_address); // send.
		}else{
			i2c1_regs->I2DAT = to_i2c1_read_address(i2c1_slave_address); // send.
		}
		i2c1_regs->I2CONCLR = STA | SI;
		break;

		// Int: repeated start condition has been transmitted
		// Do:  send SLA+R or SLA+W
	case 0x10:
		//regs->I2DAT = slave_address;
		i2c1_regs->I2DAT = to_i2c1_read_address(i2c1_slave_address); // receive.
		i2c1_regs->I2CONCLR = STA | SI;
		break;

		// Int: SLA+W has been transmitted, ACK received
		// Do:  send first byte of buffer if available
	case 0x18:
		if (i2c1_num_transferred < i2c1_buf_len) {
			i2c1_regs->I2DAT = i2c1_buf[0];
			i2c1_regs->I2CONCLR = STO | STA | SI;
		}
		else {
			i2c1_regs->I2CONCLR = STA | SI;
			i2c1_regs->I2CONSET = STO;
		}
		break;

		// Int: SLA+W has been transmitted, NACK received
		// Do:  stop!
	case 0x20:
		i2c1_regs->I2CONCLR = STA | SI;
		i2c1_regs->I2CONSET = STO;
		i2c1_num_transferred = 0xFFFFFFFF;
		i2c1_busy = 0;
		xSemaphoreGiveFromISR(xSemaphore_i2c1_DataReady, &xHigherPriorityTaskWoken);
		break;

		// Int: data byte has been transmitted, ACK received
		// Do:  load next byte if available, else stop
	case 0x28:
		i2c1_num_transferred++;
		if (!i2c1_readwrite && i2c1_num_transferred==2){
			i2c1_num_transferred=0;
			// repeted start to read
			i2c1_regs->I2CONCLR = STO | STA | SI;
			i2c1_regs->I2CONSET = STA;
		}
		else if (i2c1_num_transferred < i2c1_buf_len) {
			i2c1_regs->I2DAT = i2c1_buf[i2c1_num_transferred];
			i2c1_regs->I2CONCLR = STO | STA | SI;
		}
		else {
			i2c1_regs->I2CONCLR = STA | SI;
			i2c1_regs->I2CONSET = STO;
			i2c1_busy = 0;
			xSemaphoreGiveFromISR(xSemaphore_i2c1_DataReady, &xHigherPriorityTaskWoken);
		}
		break;

		// Int: data byte has been transmitted, NACK received
		// Do:  stop!
	case 0x30:
		i2c1_regs->I2CONCLR = STA | SI;
		i2c1_regs->I2CONSET = STO;
		i2c1_busy = 0;
		xSemaphoreGiveFromISR(xSemaphore_i2c1_DataReady, &xHigherPriorityTaskWoken);
		break;

		// Int: arbitration lost in SLA+R/W or Data bytes
		// Do:  release bus
	case 0x38:
		i2c1_regs->I2CONCLR = STO | STA | SI;
		i2c1_busy = 0;
		xSemaphoreGiveFromISR(xSemaphore_i2c1_DataReady, &xHigherPriorityTaskWoken);
		break;

		// Int: SLA+R has been transmitted, ACK received
		// Do:  determine if byte is to be received
	case 0x40:
		if (i2c1_num_transferred < i2c1_buf_len) {
			i2c1_regs->I2CONCLR = STO | STA | SI;
			i2c1_regs->I2CONSET = AA;
		}
		else {
			i2c1_regs->I2CONCLR = AA | STO | STA | SI;
		}
		break;

		// Int: SLA+R has been transmitted, NACK received
		// Do:  stop!
	case 0x48:
		i2c1_regs->I2CONCLR = STA | SI;
		i2c1_regs->I2CONSET = STO;
		i2c1_num_transferred = 0xFFFFFFFF;
		i2c1_busy = 0;
		xSemaphoreGiveFromISR(xSemaphore_i2c1_DataReady, &xHigherPriorityTaskWoken);
		break;

		// Int: data byte has been received, ACK has been returned
		// Do:  read byte, determine if another byte is needed
	case 0x50:
		i2c1_buf[i2c1_num_transferred] = i2c1_regs->I2DAT;
		i2c1_num_transferred++;
		if (i2c1_num_transferred < i2c1_buf_len) {
			i2c1_regs->I2CONCLR = STO | STA | SI;
			i2c1_regs->I2CONSET = AA;
		}
		else {
			i2c1_regs->I2CONCLR = AA | STO | STA | SI;
		}
		break;

		// Int: data byte has been received, NACK has been returned
		// Do:  transfer is done, stop.
	case 0x58:
		i2c1_regs->I2CONCLR = STA | SI;
		i2c1_regs->I2CONSET = STO;
		i2c1_busy = 0;
		xSemaphoreGiveFromISR(xSemaphore_i2c1_DataReady, &xHigherPriorityTaskWoken);
		break;

	case 0xF8:
		//No I2CON action Wait or proceed current transfer.
		break;
		// something went wrong, trap error
	default:
		set_error(EEPROM_ERROR);
		//for (;;){}; // flash a LED or something <img draggable="false" class="emoji" alt="??" src="https://s0.wp.com/wp-content/mu-plugins/wpcom-smileys/twemoji/2/svg/1f626.svg">
		break;

	}

	if (xHigherPriorityTaskWoken != pdFALSE) {
		portEND_SWITCHING_ISR(xHigherPriorityTaskWoken);
	}

}

void I2C2_IRQHandler(void) {
	// get reason for interrupt
	uint8_t status;
	static portBASE_TYPE xHigherPriorityTaskWoken;
	xHigherPriorityTaskWoken = pdFALSE;

	status = i2c2_regs->I2STAT;

	// ignore data nack when control is true
	//if ((status == 0x30) && (ignore_data_nack))
	//        status = 0x28;

	// LPC17xx User Manual page 443:
	//      "...read and write to [I2DAT] only while ... the SI bit is set"
	//      "Data in I2DAT remains stable as long as the SI bit is set."

	/**************************************DEBUG************************************************************/
	i2c2_status_buf[i2c2_status_pos] = status;
	i2c2_status_pos++;
	if (i2c2_status_pos > 99)
		i2c2_status_pos = 0;
	/**************************************DEBUG************************************************************/
	switch(status) {
	// Int: start condition has been transmitted
	// Do:  send SLA+R or SLA+W
	case 0x08:
		//regs->I2DAT = slave_address; // formatted by send or receive
		if(i2c2_start_as_write){
			i2c2_regs->I2DAT = to_i2c2_write_address(i2c2_slave_address); // send.
		}else{
			i2c2_regs->I2DAT = to_i2c2_read_address(i2c2_slave_address); // send.
		}
		i2c2_regs->I2CONCLR = STA | SI;
		break;

		// Int: repeated start condition has been transmitted
		// Do:  send SLA+R or SLA+W
	case 0x10:
		//regs->I2DAT = slave_address;
		i2c2_regs->I2DAT = to_i2c2_read_address(i2c2_slave_address); // receive.
		i2c2_regs->I2CONCLR = STA | SI;
		break;

		// Int: SLA+W has been transmitted, ACK received
		// Do:  send first byte of buffer if available
	case 0x18:
		if (i2c2_num_transferred < i2c2_buf_len) {
			i2c2_regs->I2DAT = i2c2_buf[0];
			i2c2_regs->I2CONCLR = STO | STA | SI;
		}
		else {
			i2c2_regs->I2CONCLR = STA | SI;
			i2c2_regs->I2CONSET = STO;
		}
		break;

		// Int: SLA+W has been transmitted, NACK received
		// Do:  stop!
	case 0x20:
		i2c2_regs->I2CONCLR = STA | SI;
		i2c2_regs->I2CONSET = STO;
		i2c2_num_transferred = 0xFFFFFFFF;
		i2c2_busy = 0;
		xSemaphoreGiveFromISR(xSemaphore_i2c2_DataReady, &xHigherPriorityTaskWoken);
		break;

		// Int: data byte has been transmitted, ACK received
		// Do:  load next byte if available, else stop
	case 0x28:
		i2c2_num_transferred++;
		if (!i2c2_readwrite && i2c2_num_transferred==2){
			i2c2_num_transferred=0;
			// repeted start to read
			i2c2_regs->I2CONCLR = STO | STA | SI;
			i2c2_regs->I2CONSET = STA;
		}
		else if (i2c2_num_transferred < i2c2_buf_len) {
			i2c2_regs->I2DAT = i2c2_buf[i2c2_num_transferred];
			i2c2_regs->I2CONCLR = STO | STA | SI;
		}
		else {
			i2c2_regs->I2CONCLR = STA | SI;
			i2c2_regs->I2CONSET = STO;
			i2c2_busy = 0;
			xSemaphoreGiveFromISR(xSemaphore_i2c2_DataReady, &xHigherPriorityTaskWoken);
		}
		break;

		// Int: data byte has been transmitted, NACK received
		// Do:  stop!
	case 0x30:
		i2c2_regs->I2CONCLR = STA | SI;
		i2c2_regs->I2CONSET = STO;
		i2c2_busy = 0;
		xSemaphoreGiveFromISR(xSemaphore_i2c2_DataReady, &xHigherPriorityTaskWoken);
		break;

		// Int: arbitration lost in SLA+R/W or Data bytes
		// Do:  release bus
	case 0x38:
		i2c2_regs->I2CONCLR = STO | STA | SI;
		i2c2_busy = 0;
		xSemaphoreGiveFromISR(xSemaphore_i2c2_DataReady, &xHigherPriorityTaskWoken);
		break;

		// Int: SLA+R has been transmitted, ACK received
		// Do:  determine if byte is to be received
	case 0x40:
		if (i2c2_num_transferred < i2c2_buf_len) {
			i2c2_regs->I2CONCLR = STO | STA | SI;
			i2c2_regs->I2CONSET = AA;
		}
		else {
			i2c2_regs->I2CONCLR = AA | STO | STA | SI;
		}
		break;

		// Int: SLA+R has been transmitted, NACK received
		// Do:  stop!
	case 0x48:
		i2c2_regs->I2CONCLR = STA | SI;
		i2c2_regs->I2CONSET = STO;
		i2c2_num_transferred = 0xFFFFFFFF;
		i2c2_busy = 0;
		xSemaphoreGiveFromISR(xSemaphore_i2c2_DataReady, &xHigherPriorityTaskWoken);
		break;

		// Int: data byte has been received, ACK has been returned
		// Do:  read byte, determine if another byte is needed
	case 0x50:
		i2c2_buf[i2c2_num_transferred] = i2c2_regs->I2DAT;
		i2c2_num_transferred++;
		if (i2c2_num_transferred < i2c2_buf_len) {
			i2c2_regs->I2CONCLR = STO | STA | SI;
			i2c2_regs->I2CONSET = AA;
		}
		else {
			i2c2_regs->I2CONCLR = AA | STO | STA | SI;
		}
		break;

		// Int: data byte has been received, NACK has been returned
		// Do:  transfer is done, stop.
	case 0x58:
		i2c2_regs->I2CONCLR = STA | SI;
		i2c2_regs->I2CONSET = STO;
		i2c2_busy = 0;
		xSemaphoreGiveFromISR(xSemaphore_i2c2_DataReady, &xHigherPriorityTaskWoken);
		break;

	case 0xF8:
		//No I2CON action Wait or proceed current transfer.
		break;
		// something went wrong, trap error
	default:
		set_error(EEPROM_ERROR);
		//for (;;){}; // flash a LED or something <img draggable="false" class="emoji" alt="??" src="https://s0.wp.com/wp-content/mu-plugins/wpcom-smileys/twemoji/2/svg/1f626.svg">
		break;

	}

	if (xHigherPriorityTaskWoken != pdFALSE) {
		portEND_SWITCHING_ISR(xHigherPriorityTaskWoken);
	}
}

static uint8_t to_i2c1_read_address(uint8_t address) {
	return (address << 1) | 0x01;
}
static uint8_t to_i2c1_write_address(uint8_t address) {
	return (address << 1);
}

static uint8_t to_i2c2_read_address(uint8_t address) {
	return (address << 1) | 0x01;
}
static uint8_t to_i2c2_write_address(uint8_t address) {
	return (address << 1);
}
//***************************************************************************
