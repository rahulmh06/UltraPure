/*****************************************************************************
 *Module name                     :   output.c

 *Module ID                       :

 *Purpose of the module           :  port for output pin control.

 *Author/s                        :   Rahul Mhatre

 *Date written                    :   14/04/2017
 *Date Modified                   :   09/07/2017

 *Modification History
    >   Revision                :
    >   Purpose of Modification :
    >   Modification details    :
    >   Modified date           :
    >   Modified by             :
 *****************************************************************************/
#include "output.h"
#include "GPIO_LPC17xx.h"
#include "LPC17xx.h"

#include "freeRTOS.h"
#include "task.h"

// output devices-------------------------
//LED--------------
const int32_t LED_PORT[MAX_LED_PINS]={1, 1, 1, 1, 1 ,1};
const int32_t LED_PIN[MAX_LED_PINS]={0, 1, 4, 8, 9, 10};
//LED--------------

//UV2-UV3--------------
const int32_t UV2_UV3_PORT[MAX_UV2_UV3_PINS]={4, 0};
const int32_t UV2_UV3_PIN[MAX_UV2_UV3_PINS]={28, 4};
//UV2-UV3--------------

// MCZ33996 --------------------
const int32_t MCZ33996_PORT[MAX_MCZ33996_PINS]={2, 2};
const int32_t MCZ33996_PIN[MAX_MCZ33996_PINS]={13, 12};
// MCZ33996 --------------------

// AD1118---------------------
const int32_t AD1118_PORT[MAX_AD1118_PINS]={2, 2};
const int32_t AD1118_PIN[MAX_AD1118_PINS]={5, 4};
// AD1118---------------------

// DG409---------------------
//const int32_t DG409_PORT[MAX_DG409_PINS]={0,  0,  3,  1,  1};
//const int32_t DG409_PIN[MAX_DG409_PINS]={28, 27, 26, 22, 25};
const int32_t DG409_PORT[MAX_DG409_PINS]={0,  1,  3,  1,  1};
const int32_t DG409_PIN[MAX_DG409_PINS]={28, 30, 26, 22, 25};
// DG409---------------------

#define MAX_L7987L_PINS 4
// L7987L---------------------
//const int32_t L7987L_PORT[MAX_L7987L_PINS]={1, 1,  1,  0};
//const int32_t L7987L_PIN[MAX_L7987L_PINS]={27, 28, 29, 0};
const int32_t L7987L_PORT[MAX_L7987L_PINS]={2, 1,  1,  0};
const int32_t L7987L_PIN[MAX_L7987L_PINS]={6, 28, 29, 0};
// L7987L---------------------
/***********************************************************************/
int32_t	Out_status_LED_Initialise(void)
{
	int32_t count;
	for(count=0;count<MAX_LED_PINS;count++){
		GPIO_PinWrite (LED_PORT[count], LED_PIN[count], LOW);
		GPIO_SetDir (LED_PORT[count], LED_PIN[count], GPIO_DIR_OUTPUT);
	}
	return 0;
}
/***********************************************************************/
int32_t set_LED(int32_t num, int32_t status)
{
	if(num >= MAX_LED_PINS) {
		return 1;
	}
	if(status){	
		GPIO_PinWrite (LED_PORT[num], LED_PIN[num], HIGH);
	}else{
		GPIO_PinWrite (LED_PORT[num], LED_PIN[num], LOW);
	}
	return 0;
}
/***********************************************************************/
int32_t Out_UV2_UV3_Initialise(void)
{
	int32_t count;
	for(count=0;count<MAX_UV2_UV3_PINS;count++){
		GPIO_PinWrite (UV2_UV3_PORT[count], UV2_UV3_PIN[count], LOW);
		GPIO_SetDir (UV2_UV3_PORT[count], UV2_UV3_PIN[count], GPIO_DIR_OUTPUT);
	}
	return 0;
}
/***********************************************************************/
int32_t set_UV2_UV3(int32_t num, int32_t status)
{
	if(num >= MAX_UV2_UV3_PINS) {
		return 1;
	}
	if(status){
		GPIO_PinWrite (UV2_UV3_PORT[num], UV2_UV3_PIN[num], HIGH);
	}else{
		GPIO_PinWrite (UV2_UV3_PORT[num], UV2_UV3_PIN[num], LOW);
	}
	return 0;
}

/***********************************************************************/
int32_t	Out_MCZ33996_Initialise(void)
{
	int32_t count;
	for(count=0;count<MAX_MCZ33996_PINS;count++){
		GPIO_PinWrite (MCZ33996_PORT[count], MCZ33996_PIN[count], LOW);
		GPIO_SetDir (MCZ33996_PORT[count], MCZ33996_PIN[count], GPIO_DIR_OUTPUT);
	}
	return 0;
}
/***********************************************************************/
int32_t set_MCZ33996(int32_t num, int32_t status)
{
	if(num >= MAX_MCZ33996_PINS) {
		return 1;
	}
	if(status){	
		GPIO_PinWrite (MCZ33996_PORT[num], MCZ33996_PIN[num], HIGH);
	}else{
		GPIO_PinWrite (MCZ33996_PORT[num], MCZ33996_PIN[num], LOW);
	}
	return 0;
}
/***********************************************************************/

/*****************************************************************************/
int32_t	Out_AD1118_Initialise(void)
{
	int32_t count;
	for(count=0;count<MAX_AD1118_PINS;count++){
		GPIO_PinWrite (AD1118_PORT[count], AD1118_PIN[count], LOW);	
		GPIO_SetDir (AD1118_PORT[count], AD1118_PIN[count], GPIO_DIR_OUTPUT);
	}
	return 0;
}
/*****************************************************************************/
int32_t set_AD1118(int32_t num, int32_t status)
{
	if(num >= MAX_AD1118_PINS) {
		return 1;
	}
	if(status){	
		GPIO_PinWrite (AD1118_PORT[num], AD1118_PIN[num], HIGH);
	}else{
		GPIO_PinWrite (AD1118_PORT[num], AD1118_PIN[num], LOW);
	}
	return 0;
}
/*****************************************************************************/

/*****************************************************************************/
int32_t	Out_DG409_Initialise(void)
{
	int32_t count;
	for(count=0;count<MAX_DG409_PINS;count++){
		GPIO_PinWrite (DG409_PORT[count], DG409_PIN[count], LOW);
		GPIO_SetDir (DG409_PORT[count], DG409_PIN[count], GPIO_DIR_OUTPUT);
	}
	return 0;
}
/*****************************************************************************/
int32_t set_DG409(int32_t num, int32_t status)
{
	if(num >= MAX_DG409_PINS) {
		return 1;
	}
	if(status){	
		GPIO_PinWrite (DG409_PORT[num], DG409_PIN[num], HIGH);
	}else{
		GPIO_PinWrite (DG409_PORT[num], DG409_PIN[num], LOW);
	}
	return 0;
}
/*****************************************************************************/

/*****************************************************************************/
int32_t	Out_L7987L_Initialise(void)
{
	int32_t count;
	for(count=0;count<MAX_L7987L_PINS;count++){
		GPIO_PinWrite (L7987L_PORT[count], L7987L_PIN[count], LOW);	
		GPIO_SetDir (L7987L_PORT[count], L7987L_PIN[count], GPIO_DIR_OUTPUT);
	}
	return 0;
}
/*****************************************************************************/
int32_t set_L7987L(int32_t num, int32_t status)
{
	if(num >= MAX_L7987L_PINS) {
		return 1;
	}
	if(status){	
		GPIO_PinWrite (L7987L_PORT[num], L7987L_PIN[num], HIGH);
	}else{
		GPIO_PinWrite (L7987L_PORT[num], L7987L_PIN[num], LOW);
	}
	return 0;
}
/*****************************************************************************/
