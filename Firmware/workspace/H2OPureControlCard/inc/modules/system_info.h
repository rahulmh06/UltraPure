/*****************************************************************************
*Module name                     :   system_info.h

*Module ID                       :

*Purpose of the module           :  Header file for system_info.c 

*Author/s                        :   Rahul Mhatre

*Date written                    :   02/23/2019

*Modification History
    >   Revision                :
    >   Purpose of Modification :
    >   Modification details    :
    >   Modified date           :
    >   Modified by             :

*****************************************************************************/
#ifndef __SYSTEM_INFO_H__
#define __SYSTEM_INFO_H__

////B16	Hardware Version No.
//#define REG_INPUT_START_HW_VER 1000
//#define REG_INPUT_NREGS_HW_VER 8
//extern unsigned char usHW_Ver[REG_INPUT_NREGS_HW_VER*2];
//
////B16	Firmware Version No.
//#define REG_INPUT_START_SW_VER 1008
//#define REG_INPUT_NREGS_SW_VER 8
//extern unsigned char usSW_Ver[REG_INPUT_NREGS_SW_VER*2];
//
////B16	Model No.
//#define REG_INPUT_START_MODEL 1016
//#define REG_INPUT_NREGS_MODEL 8
//extern unsigned char usModel_No[REG_INPUT_NREGS_MODEL*2];
//
////B16	Serial NO
//#define REG_INPUT_START_SERIAL_NO 1024
//#define REG_INPUT_NREGS_SERIAL_NO 8
//extern unsigned char usSerial_No[REG_INPUT_NREGS_SERIAL_NO*2];

extern void report_HW_version();
extern void report_SW_version();
extern void report_model_version();
extern void report_serial_version();

#endif
