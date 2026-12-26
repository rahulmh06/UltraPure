/*****************************************************************************
 *Module name                     :   system_info.c

 *Module ID                       :

 *Purpose of the module           :

 *Author/s                        :   Rahul Mhatre

 *Date written                    :   02/23/2019

 *Modification History
    >   Revision                :
    >   Purpose of Modification :
    >   Modification details    :
    >   Modified date           :
    >   Modified by             :
 *****************************************************************************/
#include "system_info.h"
#include "uart.h"
#include <string.h>

const char usHW_Ver[]="VHHW V 1.0.0.0";
const char usSW_Ver[]="VSSW V 1.0.0.0";
const char usModel_No[]="VMModel No 1234";
const char usSerial_No[]="VN1234567891234";

void report_HW_version(){
	sendMsgToPC((uint8_t*)&usHW_Ver[0], strlen(usHW_Ver), 0);
}

void report_SW_version(){
	sendMsgToPC((uint8_t*)&usSW_Ver[0], strlen(usSW_Ver), 0);
}

void report_model_version()
{
	sendMsgToPC((uint8_t*)&usModel_No[0], strlen(usModel_No), 0);

}
void report_serial_version()
{
	sendMsgToPC((uint8_t*)&usSerial_No[0], strlen(usSerial_No), 0);

}
//***************************************************************************/

