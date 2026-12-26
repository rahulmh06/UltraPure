/*****************************************************************************
*Module name                     :   eeprom_address_map.h

*Module ID                       :

*Purpose of the module           :  Header file for EEPROM address MAP

*Author/s                        :   Rahul Mhatre

*Date written                    :   31/12/2017

*Modification History
    >   Revision                :
    >   Purpose of Modification :
    >   Modification details    :
    >   Modified date           :
    >   Modified by             :

*****************************************************************************/
#ifndef __EEPROM_ADDRESS_MAP_h__
#define __EEPROM_ADDRESS_MAP_h__

	
//1	eeprom 24c256
//2	page size 64 bytes
//3	page word size 16
//3	page address boundry 0-3f
//4	total no of pages 512
//5	total address 0-7FFF

//*************************
//PAGE 0 -> application information address range  0-15
//*************************
//bytes 0,1,2,3 -> LPC1768 ID
#define	DIG_SIGNATURE_0	0  	
#define	DIG_SIGNATURE_1	1  	
#define	DIG_SIGNATURE_2	2  	
#define	DIG_SIGNATURE_3	3  	

//#define	DIG_SIGNATURE_4	4  		//not used
//#define	DIG_SIGNATURE_5	5  	//not used
//#define	DIG_SIGNATURE_6	6  	//not used
//#define	DIG_SIGNATURE_7	7  	//not used
//#define	DIG_SIGNATURE_8	8  	//not used
//#define	DIG_SIGNATURE_9	9  	//not used
//#define	DIG_SIGNATURE_10	10  	//not used
//#define	DIG_SIGNATURE_11	11  	//not used
//#define	DIG_SIGNATURE_12	12  	//not used
//#define	DIG_SIGNATURE_13	13  	//not used
//#define	DIG_SIGNATURE_14	14  	//not used
//#define	DIG_SIGNATURE_15	15  	//not used

//*************************
//PAGE 1 -> tank liquid level control address range  16-31
//*************************
#define	APPLICATION_LEVEL_STATUS	16
#define	LEVEL_SETPOINT_EMPTY   		17
#define	LEVEL_SETPOINT_FULL				18
#define	LEVEL_SETPOINT_START			19
#define	LEVEL_SETPOINT_MAX				20
#define	LEVEL_SETPOINT_MIN				21

//#define HYSTERYSIS				22
//#define LEVEL_CAL_1				23
//#define LEVEL_CAL_2				24
//#define LEVEL_CAL_3				25
//#define LEVEL_CAL_4				26
//#define LEVEL_CAL_5				27
//*************************
//PAGE 2 -> 32-47
//*************************
#define	APPLICATION_LEAK_STATUS	32
//*************************
//PAGE 3 -> 48-63
//*************************
#define	APPLICATION_FLOW_STATUS 48

//*************************

//#define CALIBRATION_PAGE(1) address range  16-31
//#define FEED_WATER_1_CONDUCTIVITY_FACTOR 	16
//#define RO_PERMEATE_CONDUCTIVITY_FACTOR		17
//#define EDI_DI__CONDUCTIVITY_FACTOR				18
//#define TOC_1_CONDUCTIVITY_FACTOR					19
//#define FEED_WATER_2_CONDUCTIVITY_FACTOR 	20
//#define ULTRA_PURE_CONDUCTIVITY_FACTOR		21
//#define TEMPERATURE_FACTOR								22
//#define TOC_2_CONDUCTIVITY_FACTOR					23
//#define VOLUME_DISPENCING_FACTOR					24
//#define SYSTEM_TYPE												25
//-----------------------------------------------

#endif
