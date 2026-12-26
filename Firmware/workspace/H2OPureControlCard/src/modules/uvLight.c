/*
 * uvLight.c
 *
 *  Created on: 02-Apr-2021
 *      Author: Rahul
 */

#include "uvLight.h"
#include "uart.h"
#include "status_indicator.h"
#include "input.h"
#include "output_controller.h"


enum UV_FB_ENABLE{UVFBDISABLED=0, UVFBENABLED};
unsigned char UV_FB_STAT[UV_MAX]={UVFBDISABLED, UVFBDISABLED, UVFBDISABLED};

unsigned char UVFB_ERR_COUNT[UV_MAX]={0, 0, 0};

enum UV_STAT{UVOFF=0, UVON};
unsigned char UV_STAT[UV_MAX]={UVOFF, UVOFF, UVOFF};


// this is called periodically to update the status to pc
void vMonitorUVFeedbackCallback( TimerHandle_t xTimer)
{
	int32_t errorflg;

	/* Optionally do something if the pxTimer parameter is NULL. */
	configASSERT( pxTimer );

	errorflg = get_error();
	// 1. check uv 1 fb enabled -> ok
	// 2. check uv 1 light on -> ok
	// 3. check uv 1 error flag is not set
	// 4. continuous error for retry count raise error
	if((UV_FB_STAT[UV_1] == UVFBENABLED) && (UV_STAT[UV_1] == UVON) && !(errorflg & UV1_FB_ERROR)) {
		// check feedback pin
		if(lSENSOR_Read_internal(DI_3) == 0){
			if(++UVFB_ERR_COUNT[UV_1]>=UVFB_1_RETRY_COUNT){
				lDO_OFF(DO_15);
				set_error(UV1_FB_ERROR);
				sendMsgToPC((uint8_t*)"AU01", 4, 15);
			}
		}else{
			UVFB_ERR_COUNT[UV_1]=0;
		}
	}

	if((UV_FB_STAT[UV_2] == UVFBENABLED) && (UV_STAT[UV_2] == UVON) && !(errorflg & UV2_FB_ERROR)) {
		// check feedback pin
		if(lSENSOR_Read_internal(DI_4) == 0){
			if(++UVFB_ERR_COUNT[UV_2]>=UVFB_2_RETRY_COUNT){
				lDO_OFF(DO_17);
				set_error(UV2_FB_ERROR);
				sendMsgToPC((uint8_t*)"AU02", 4, 15);
			}
		}else{
			UVFB_ERR_COUNT[UV_2]=0;
		}
	}

	if((UV_FB_STAT[UV_3] == UVFBENABLED) && (UV_STAT[UV_3] == UVON) && !(errorflg & UV3_FB_ERROR)) {
		// check feedback pin
		if(lSENSOR_Read_internal(DI_5) == 0){
			if(++UVFB_ERR_COUNT[UV_3]>=UVFB_3_RETRY_COUNT){
				lDO_OFF(DO_18);
				set_error(UV3_FB_ERROR);
				sendMsgToPC((uint8_t*)"AU03", 4, 15);
			}
		}else{
			UVFB_ERR_COUNT[UV_3]=0;
		}
	}

	//	if((UV_FB_STAT[UV_1] == UVFBENABLED) && (UV_STAT[UV_1] == UVON) && (!errorflg & ~UV1_FB_ERROR)) {
	// check feedback pin
	//lSENSOR_Read(SENSOR9);
	//	set_error(UV2_FB_ERROR);
	//	sendMsgToPC((uint8_t*)"AU02", 4, 15);
	//	}

	//	if((UV_FB_STAT[UV_1] == UVFBENABLED) && (UV_STAT[UV_1] == UVON) && (!errorflg & ~UV1_FB_ERROR)) {
	// check feedback pin
	//lSENSOR_Read(SENSOR11);
	//	set_error(UV3_FB_ERROR);
	//	sendMsgToPC((uint8_t*)"AU03", 4, 15);
	//	}
}

int32_t enable_uv_feedbak(int uvfbId)
{
	if(uvfbId >= UV_MAX){return 0;}

	switch(uvfbId){
	case UV_1:
		UV_FB_STAT[UV_1] = UVFBENABLED;
		clear_error(UV1_FB_ERROR);
		UVFB_ERR_COUNT[UV_1]=0;
		registor_sensor(DI_3, CHK_INPUT, NULL);
		break;
	case UV_2:
		UV_FB_STAT[UV_2] = UVFBENABLED;
		clear_error(UV2_FB_ERROR);
		UVFB_ERR_COUNT[UV_2]=0;
		registor_sensor(DI_4, CHK_INPUT, NULL);
		break;
	case UV_3:
		UV_FB_STAT[UV_3] = UVFBENABLED;
		clear_error(UV3_FB_ERROR);
		UVFB_ERR_COUNT[UV_3]=0;
		registor_sensor(DI_5, CHK_INPUT, NULL);
		break;
	default:
		break;
	}
	return 0;
}

int32_t disable_uv_feedbak(int uvfbId)
{
	if(uvfbId >= UV_MAX){return 0;}

	switch(uvfbId){
	case UV_1:
		UV_FB_STAT[UV_1] = UVFBDISABLED;
		break;
	case UV_2:
		UV_FB_STAT[UV_2] = UVFBDISABLED;
		break;
	case UV_3:
		UV_FB_STAT[UV_3] = UVFBDISABLED;
		break;
	default:
		break;
	}
	return 0;
}

void clear_uvfb_error(int uvfbId)
{
	if(uvfbId >= UV_MAX){return ;}

	switch(uvfbId){
	case UV_1:
		clear_error(UV1_FB_ERROR);
		UVFB_ERR_COUNT[UV_1]=0;
		break;
	case UV_2:
		clear_error(UV2_FB_ERROR);
		UVFB_ERR_COUNT[UV_2]=0;
		break;
	case UV_3:
		clear_error(UV3_FB_ERROR);
		UVFB_ERR_COUNT[UV_3]=0;
		break;
	default:
		break;
	}
	return ;
}

int32_t uv_on(int uvId)
{
	if(uvId >= UV_MAX){return 0;}

	//uv on
	switch(uvId){
	case UV_1:
		UV_STAT[UV_1] = UVON;
		break;
	case UV_2:
		UV_STAT[UV_2] = UVON;
		break;
	case UV_3:
		UV_STAT[UV_3] = UVON;
		break;
	default:
		break;
	}
	return 0;
}

int32_t uv_off(int uvId)
{
	if(uvId >= UV_MAX){return 0;}

	//uv off
	switch(uvId){
	case UV_1:
		UV_STAT[UV_1] = UVOFF;
		break;
	case UV_2:
		UV_STAT[UV_2] = UVOFF;
		break;
	case UV_3:
		UV_STAT[UV_3] = UVOFF;
		break;
	default:
		break;
	}
	return 0;
}
