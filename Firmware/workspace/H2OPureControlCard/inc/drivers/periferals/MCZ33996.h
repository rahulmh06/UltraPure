/*****************************************************************************
*Module name                     :   MC3396.h

*Module ID                       :

*Purpose of the module           :  Header file for MCZ33996.c 

*Author/s                        :   Rahul Mhatre

*Date written                    :   15/08/2017

*Modification History
    >   Revision                :
    >   Purpose of Modification :
    >   Modification details    :
    >   Modified date           :
    >   Modified by             :

*****************************************************************************/
#ifndef __MCZ33996_H__
#define __MCZ33996_H__

#include "stdint.h"

enum {ON_OFF=0x00, OPEN_LOAD=0x04, SHUTDOWN_RETRY=0x80, SFPD=0xC0, PWM=0x10, AND_OR=0x14, RESET=0x18};

int32_t MCZ33996_control(uint8_t command, uint32_t data);
int32_t MCZ33996_control_speed(uint32_t id, uint32_t speed);
int32_t reset_MCZ33996(void);


#endif  // __MCZ33996_H__
