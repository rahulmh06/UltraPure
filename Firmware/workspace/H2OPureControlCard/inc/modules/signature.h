/*****************************************************************************
*Module name                     :   signature.h

*Module ID                       :

*Purpose of the module           :  Header file for status_indicator.c 

*Author/s                        :   Rahul Mhatre

*Date written                    :   14/04/2017

*Modification History
    >   Revision                :
    >   Purpose of Modification :
    >   Modification details    :
    >   Modified date           :
    >   Modified by             :

*****************************************************************************/
#ifndef __DIG_SIGNATURE_h__
#define __DIG_SIGNATURE_h__

#include "stdint.h"

uint32_t validate_signature(void);
uint32_t write_signature(void);

#endif
