/*****************************************************************************
 *Module name                     : output_controller.c
 *Module ID                       :
 *Purpose of the module           :
 *Author/s                        :   Rahul Mhatre
 *Date written                    :   01/01/2018
 *Modified on 										 :
 *Modification History
		>   Revision                :
		>   Purpose of Modification :
		>   Modification details    :
		>   Modified date           :
		>   Modified by             :
 *****************************************************************************/

/*****************************************************************************/
//include 
/*****************************************************************************/
#include "freertos.h"
#include "task.h"
#include "output.h"
#include "output_controller.h"
#include "MCZ33996.h"
#include "uvLight.h"
//#include "port.h"
//#include "mbutils.h"
#include "L7987L.h"
#include "pwm.h"

#define UV2	0
#define UV3	1

uint32_t uiRegRelayBuf=0;
int32_t RELAY_START_TIME[MAX_DO];
int32_t RELAY_WORKING_TIME[MAX_DO];

const unsigned int DO_POSITION[MAX_DO]={5, 7, 8, 10, 12, 14, 4, 6, 9, 11, 13, 0, 1, 2, 3, 15, 16, 17};

enum DO_STATUS_INFO{DODISABLED=0, DOENABLED};
unsigned char DO_STAT[MAX_DO]={DODISABLED, DODISABLED, DODISABLED, DODISABLED, DODISABLED, DODISABLED, DODISABLED, DODISABLED, DODISABLED, DODISABLED, DODISABLED, DODISABLED, DODISABLED, DODISABLED, DODISABLED, DODISABLED, DODISABLED, DODISABLED};

// set / read  parameters speed for 4 channels
unsigned short int uiveriable_speed_output[MAX_VERIABLE_SPEED_CHANNELS]={-1, -1, -1, -1};
int32_t VERIABLE_OUT_START_TIME[MAX_VERIABLE_SPEED_CHANNELS];
int32_t VERIABLE_OUT_WORKING_TIME[MAX_VERIABLE_SPEED_CHANNELS];

enum AO_STATUS_INFO{AODISABLED=0, AOENABLED};
unsigned char AO_STAT[MAX_VERIABLE_SPEED_CHANNELS]={AODISABLED, AODISABLED, AODISABLED, AODISABLED};



// set speed for given relay
enum SPEED_RELAY_INFO{RELAY_ID=0, RELAY_SPEED, RELAY_INFO_MAX};
unsigned short int veriable_speed_relay[RELAY_INFO_MAX]= {0, 0};
/***********************************************************************/
int32_t lDO_enable(unsigned int id)
{
	if(id >= MAX_DO){return 0;}

	switch(id){
	case DO_12:
	case DO_13:
	case DO_14:
	case DO_15:
		DO_STAT[DO_12] = DOENABLED;
		DO_STAT[DO_13] = DOENABLED;
		DO_STAT[DO_14] = DOENABLED;
		DO_STAT[DO_15] = DOENABLED;
		break;
	case DO_1:
	case DO_2:
	case DO_3:
	case DO_4:
	case DO_5:
	case DO_6:
	case DO_7:
	case DO_8:
	case DO_9:
	case DO_10:
	case DO_11:
	case DO_16:
	case DO_17:
	case DO_18:
		DO_STAT[id] = DOENABLED;
		break;
	default:
		break;
	}

	return 0;
}

/***********************************************************************/
int32_t lDO_disable(unsigned int id)
{
	if(id >= MAX_DO){return 0;}

	lDO_OFF(id);

	switch(id){
	case DO_12:
	case DO_13:
	case DO_14:
	case DO_15:
		DO_STAT[DO_12] = DODISABLED;
		DO_STAT[DO_13] = DODISABLED;
		DO_STAT[DO_14] = DODISABLED;
		DO_STAT[DO_15] = DODISABLED;
		break;
	case DO_1:
	case DO_2:
	case DO_3:
	case DO_4:
	case DO_5:
	case DO_6:
	case DO_7:
	case DO_8:
	case DO_9:
	case DO_10:
	case DO_11:
	case DO_16:
	case DO_17:
	case DO_18:
		DO_STAT[id] = DODISABLED;
		break;
	default:
		break;
	}

	return 0;
}

/***********************************************************************/
int32_t lDO_ON(int32_t num)
{
	if(num >= MAX_DO){return 0;}

	if(DO_STAT[num] != DOENABLED){return 0;}

	switch(num){
	case DO_12:
	case DO_13:
	case DO_14:
	case DO_15:
		uiRegRelayBuf |= (1<<DO_POSITION[DO_12]);
		uiRegRelayBuf |= (1<<DO_POSITION[DO_13]);
		uiRegRelayBuf |= (1<<DO_POSITION[DO_14]);
		uiRegRelayBuf |= (1<<DO_POSITION[DO_15]);
		MCZ33996_control(ON_OFF, uiRegRelayBuf);
		uv_on(UV_1);
		break;
	case DO_1:
	case DO_2:
	case DO_3:
	case DO_4:
	case DO_5:
	case DO_6:
	case DO_7:
	case DO_8:
	case DO_9:
	case DO_10:
	case DO_11:
	case DO_16:
		uiRegRelayBuf |= (1<<DO_POSITION[num]);
		MCZ33996_control(ON_OFF, uiRegRelayBuf);
		break;
	case DO_17:
		set_UV2_UV3(UV2,1);
		uv_on(UV_2);
		break;
	case DO_18:
		set_UV2_UV3(UV3,1);
		uv_on(UV_3);
		break;
	default:
		break;
	}

	RELAY_START_TIME[num] = xTaskGetTickCount();

	return 0;
}

/***********************************************************************/
int32_t lDO_OFF(int32_t num)
{
	if(num >= MAX_DO){return 0;}

	if(DO_STAT[num] != DOENABLED){return 0;}

	switch(num){
	case DO_12:
	case DO_13:
	case DO_14:
	case DO_15:
		uiRegRelayBuf &= ~(1<<DO_POSITION[DO_12]);
		uiRegRelayBuf &= ~(1<<DO_POSITION[DO_13]);
		uiRegRelayBuf &= ~(1<<DO_POSITION[DO_14]);
		uiRegRelayBuf &= ~(1<<DO_POSITION[DO_15]);
		MCZ33996_control(ON_OFF, uiRegRelayBuf);
		uv_off(UV_1);
		break;
	case DO_1:
	case DO_2:
	case DO_3:
	case DO_4:
	case DO_5:
	case DO_6:
	case DO_7:
	case DO_8:
	case DO_9:
	case DO_10:
	case DO_11:
	case DO_16:
		uiRegRelayBuf &= ~(1<<DO_POSITION[num]);
		MCZ33996_control(ON_OFF, uiRegRelayBuf);
		break;
	case DO_17:
		set_UV2_UV3(UV2,0);
		uv_off(UV_2);
		break;
	case DO_18:
		set_UV2_UV3(UV3,0);
		uv_off(UV_3);
		break;
	default:
		break;
	}

	RELAY_WORKING_TIME[num] += xTaskGetTickCount() - RELAY_START_TIME[num];

	return 0;
}
/***********************************************************************/

/***********************************************************************/
// only one output channel can be in PWM mode as speed can not be set independently 
int32_t lSET_RELAY_SPEED(uint32_t id, uint32_t speed)
{
	if(speed > 1000){return 0;}

	veriable_speed_relay[RELAY_ID]=id;
	veriable_speed_relay[RELAY_SPEED]=speed;

	MCZ33996_control_speed((1<<DO_POSITION[id]), speed); // set pwm to output pin

	return 0;
}

/***********************************************************************/

/***********************************************************************/
// Variable speed output control
/***********************************************************************/
/***********************************************************************/
int32_t lAO_enable(unsigned int id)
{
	if(id >= MAX_VERIABLE_SPEED_CHANNELS){return 0;}

	switch(id){
	case VARIABLE_SPEED_OUT_1:
	case VARIABLE_SPEED_OUT_2:
	case VARIABLE_SPEED_OUT_3:
	case VARIABLE_SPEED_OUT_4:
		AO_STAT[id] = AOENABLED;
		break;
	default:
		break;
	}

	return 0;
}

/***********************************************************************/
int32_t lAO_disable(unsigned int id)
{
	if(id >= MAX_VERIABLE_SPEED_CHANNELS){return 0;}

	lSET_VEROABLE_OUT_SPEED(id, 0);

	switch(id){
	case VARIABLE_SPEED_OUT_1:
	case VARIABLE_SPEED_OUT_2:
	case VARIABLE_SPEED_OUT_3:
	case VARIABLE_SPEED_OUT_4:
		AO_STAT[id] = AODISABLED;
		break;
	default:
		break;
	}

	return 0;
}

/***********************************************************************/
int32_t lSET_VEROABLE_OUT_SPEED(int32_t num, uint32_t speed)
{
	if(num >= MAX_VERIABLE_SPEED_CHANNELS){return 0;}

	if(speed > 1000){return 0;}

	if(AO_STAT[num] != AOENABLED){return 0;}

	if(uiveriable_speed_output[num] == speed){
		return 0;
	}
	uiveriable_speed_output[num]=speed;

	if(speed){
		VERIABLE_OUT_START_TIME[num] = xTaskGetTickCount(); // operation time
	}else{
		VERIABLE_OUT_WORKING_TIME[num] += xTaskGetTickCount() - VERIABLE_OUT_START_TIME[num];
	}

	set_L7987L_output(num, speed);

	return 0;
}

//***********************************************************************/
int32_t update_veriable_output_speed()
{
	int i;
	for(i=0;i<MAX_VERIABLE_SPEED_CHANNELS;i++)
	{
		lSET_VEROABLE_OUT_SPEED(i, uiveriable_speed_output[i]);
	}
	return 0;
}

//***********************************************************************/
