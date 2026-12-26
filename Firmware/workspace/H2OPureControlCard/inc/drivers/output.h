/*****************************************************************************
*Module name                     :   output.h

*Module ID                       :

*Purpose of the module           :  Header file for output.c 

*Author/s                        :   Rahul Mhatre

*Date written                    :   14/04/2017

*Modification History
    >   Revision                :
    >   Purpose of Modification :
    >   Modification details    :
    >   Modified date           :
    >   Modified by             :

*****************************************************************************/
#ifndef __OUTPUT_H__
#define __OUTPUT_H__

#include "stdint.h"

#define HIGH 1
#define LOW 0

// LED-----------------------
#define MAX_LED_PINS 6
int32_t	Out_status_LED_Initialise(void);
int32_t set_LED(int32_t num, int32_t status);
// LED-----------------------

// UV2 UV3 ----------------------
#define MAX_UV2_UV3_PINS 2
int32_t	Out_UV2_UV3_Initialise(void);
int32_t set_UV2_UV3(int32_t num, int32_t status);
// MCZ33996 ----------------------

// MCZ33996 ----------------------
#define MAX_MCZ33996_PINS 2
int32_t	Out_MCZ33996_Initialise(void);
int32_t set_MCZ33996(int32_t num, int32_t status);
// MCZ33996 ----------------------

// AD1118 ----------------------
#define MAX_AD1118_PINS 2
int32_t	Out_AD1118_Initialise(void);
int32_t set_AD1118(int32_t num, int32_t status);
// AD1118 ----------------------

// DG409 ----------------------
#define MAX_DG409_PINS 5
int32_t	Out_DG409_Initialise(void);
int32_t set_DG409(int32_t num, int32_t status);
// DG409 ----------------------

// L7987L---------------------
int32_t	Out_L7987L_Initialise(void);
int32_t set_L7987L(int32_t num, int32_t status);
// L7987L---------------------

#endif  // __OUTPUT_H__
