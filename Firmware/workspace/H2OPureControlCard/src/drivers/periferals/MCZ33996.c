/*****************************************************************************
*Module name                     :   MCZ33996.c

*Module ID                       :

*Purpose of the module           :  

*Author/s                        :   Rahul Mhatre

*Date written                    :   14/08/2017
*Modified on 										 :   

*Modification History
		>   Revision                :
		>   Purpose of Modification :
		>   Modification details    :
		>   Modified date           :
		>   Modified by             :
*****************************************************************************/
#include "MCZ33996.h"
#include "output.h"
#include "ssp.h"
#include "pwm.h"

#define MCZ33996_SELECT 0
#define MCZ33996_RESET 1
#define MCZ33996_PWM_CHANNEL PWM5

/***********************************************************************/
int32_t select_MCZ33996(void)
{
	set_MCZ33996(MCZ33996_SELECT, 0);
	return 0;
}
/***********************************************************************/
int32_t release_MCZ33996(void)
{
	set_MCZ33996(MCZ33996_SELECT, 1);
	return 0;
}
/***********************************************************************/
int32_t reset_MCZ33996(void)
{
	set_MCZ33996(MCZ33996_RESET, 0);
	set_MCZ33996(MCZ33996_RESET, 1);
	return 0;
}
/***********************************************************************/
int32_t MCZ33996_control(uint8_t command, uint32_t data)
{
	uint8_t txdata[6];
	
	// wait for ssp access
	xSemaphoreTake(xMutex_ssp, portMAX_DELAY);
	
	select_MCZ33996();
	
	txdata[0]=command;
	txdata[1]=(data&0xff00)>>8;
	txdata[2]=(data&0xff);
	txdata[3]=command;
	txdata[4]=txdata[1];
	txdata[5]=txdata[2];
	ssp_send(txdata, 6);

	release_MCZ33996();
	
	// release ssp access
	xSemaphoreGive(xMutex_ssp);

	return 0;
}

/***********************************************************************/
int32_t MCZ33996_control_speed(uint32_t id, uint32_t speed)
{
	updatePulseWidth(MCZ33996_PWM_CHANNEL, speed); // set pwm width
	if(speed){
		MCZ33996_control(AND_OR, id);  //or logic
		MCZ33996_control(PWM, id); // assign to channel
	}else{
		MCZ33996_control(PWM, 0); // no channel assigned
	}
	return 0;
}

/***********************************************************************/
