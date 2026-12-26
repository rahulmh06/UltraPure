/*****************************************************************************
*Module name                     :   command_interface.h

*Module ID                       :

*Purpose of the module           :  Header file for command_interface.c 

*Author/s                        :   Rahul Mhatre

*Date written                    :   02/23/2019

*Modification History
    >   Revision                :
    >   Purpose of Modification :
    >   Modification details    :
    >   Modified date           :
    >   Modified by             :

*****************************************************************************/
#ifndef __COMMAND_INTERFACE_H__
#define __COMMAND_INTERFACE_H__

#include "stdint.h"

#define MAX_MESSAGE_SIZE	15
// Type 2 stops if no valid message arrives from the PC for this long.
// The PC answers every LIVE message, which the card sends each 1.5 s.
#define PC_LINK_TIMEOUT_MS 10000

void vTaskCmdInterface(void* pvParameters );
uint8_t is_pc_link_lost(void);

#endif
