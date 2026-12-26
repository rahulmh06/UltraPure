/*****************************************************************************
 *Module name                     :   leak.c

 *Module ID                       :

 *Purpose of the module           :

 *Author/s                        :   Rahul Mhatre

 *Date written                    :   27/03/2021

 *Modification History
    >   Revision                :
    >   Purpose of Modification :
    >   Modification details    :
    >   Modified date           :
    >   Modified by             :
 *****************************************************************************/
#include "status_indicator.h"
#include "leak.h"
#include "input.h"
#include "uart.h"

//#define LEAK_1 SENSOR8
//#define LEAK_2 SENSOR7

#define LEAK_1 DI_1 // fixed location
#define LEAK_2 DI_2 // fixed location

#define LEAK_DECT_1 '1'
#define LEAK_DECT_2 '2'

void leak_1_handler(unsigned int edge)
{
	//set error in global 1
	set_error(LEAK_1_ERROR);
	// report error to pc
	sendMsgToPC((uint8_t*)"AL01", 4, 15);
}

void leak_2_handler(unsigned int edge)
{
	//set error in global 2
	set_error(LEAK_2_ERROR);
	// report error to pc
	sendMsgToPC((uint8_t*)"AL02", 4, 15);
}

void enable_leakDetector(int leakId)
{
	switch(leakId){
	case LEAK_DECT_1:
		// enable falling edge interrupt + register fp
		registor_sensor(LEAK_1, FALLING_EDGE, leak_1_handler);
 		break;
	case LEAK_DECT_2:
		// enable falling edge interrupt + register fp
		registor_sensor(LEAK_2, FALLING_EDGE, leak_2_handler);
 		break;
	}
}

void disable_leakDetector(int leakId)
{
	switch(leakId){
	case LEAK_DECT_1:
		// disable interrupt + remove fp
		deRegistor_sensor(LEAK_1);
		// clear global error flag
		clear_error(LEAK_1_ERROR);
 		break;
	case LEAK_DECT_2:
		// disable interrupt + remove fp
		deRegistor_sensor(LEAK_2);
		// clear global error flag
		clear_error(LEAK_2_ERROR);
 		break;
	}
}

void clear_leak_error(int leakId)
{
	switch(leakId){
	case LEAK_DECT_1:
		clear_error(LEAK_1_ERROR);
 		//if not healthy report error
		if(!lSENSOR_Read_internal(LEAK_1)){
			leak_1_handler(0);
		}
		break;
	case LEAK_DECT_2:
		clear_error(LEAK_2_ERROR);
 		//if not healthy report error
		if(!lSENSOR_Read_internal(LEAK_2)){
			leak_2_handler(0);
		}
		break;
	}
}
