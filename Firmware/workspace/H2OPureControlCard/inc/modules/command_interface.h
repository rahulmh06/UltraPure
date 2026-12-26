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
void vTaskCmdInterface(void* pvParameters );

#endif
