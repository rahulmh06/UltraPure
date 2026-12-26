/*****************************************************************************
 *Module name                     :   AMS5915.c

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
#include "AMS5915.h"
#include "i2c.h"

const uint8_t pressureSensorAddr = 0x28;

unsigned short read_pressure(void)
{
	uint8_t bufer[6];
	unsigned short uiLevel_pv;
	// called only from periodic task
	//uint32_t stat;

	// wait for i2c1 access
	xSemaphoreTake(xMutex_i2c1, portMAX_DELAY);

	bufer[0]=0; //address msbyte
	bufer[1]=0; //address lsbyte

	//stat = 
	i2c1_receive(pressureSensorAddr, bufer, 4, 0);

	//update pressure count
	uiLevel_pv = bufer[0];
	uiLevel_pv <<=8;
	uiLevel_pv |= bufer[1];

	// release i2c1 access
	xSemaphoreGive(xMutex_i2c1);

	return uiLevel_pv;
}
