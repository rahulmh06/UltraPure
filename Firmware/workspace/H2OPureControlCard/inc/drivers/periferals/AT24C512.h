/*****************************************************************************
*Module name                     :   AT24C512.h

*Module ID                       :

*Purpose of the module           :  Header file for AT24C512.c 

*Author/s                        :   Rahul Mhatre

*Date written                    :   15/08/2017

*Modification History
    >   Revision                :
    >   Purpose of Modification :
    >   Modification details    :
    >   Modified date           :
    >   Modified by             :

*****************************************************************************/
#ifndef __AT24C512_H__
#define __AT24C512_H__

#include "stdint.h"
//#include "eeprom_address_map.h"

#define WORD_WRITE_DELAY 20/portTICK_PERIOD_MS

int32_t read_data(uint32_t address , uint32_t* data);
int32_t write_data(uint32_t address , uint32_t* data);

//int32_t read_function_parameter(uint32_t functionID, uint32_t veriableID, uint32_t* data);
//int32_t write_function_parameter(uint32_t functionID, uint32_t veriableID, uint32_t* data);
#endif  // __AT24C512_H__
