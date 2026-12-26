/*****************************************************************************
*Module name                     :   AT24C512.c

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
#include "AT24C512.h"
#include "i2c.h"

int32_t write_parameter(uint32_t address, uint32_t *data);
int32_t read_parameter(uint32_t address, uint32_t *data);

uint8_t buf[6];
const uint8_t eepromAddr = 0xA0>>1;

int32_t read_parameter(uint32_t address, uint32_t* data)
{
		uint32_t stat;
		int i;

		// wait for i2c2 access
		xSemaphoreTake(xMutex_i2c2, portMAX_DELAY);
		
		buf[0] = address & 0xFF00 >> 8; //address msbyte
		buf[1] = address & 0xFF; 				//address lsbyte
		
	
		stat = i2c2_receive(eepromAddr, buf, 4, 1);

		for(i = 0; i < 4; ++i)
		{
			*data <<= 8;
			*data |= buf[i];
		}
		
		// release i2c2 access
		xSemaphoreGive(xMutex_i2c2);
	
		return stat;
}

int32_t write_parameter(uint32_t address, uint32_t* data)
{
		int i,j;
	
		buf[0] = address & 0xFF00 >> 8; //address msbyte
		buf[1] = address & 0xFF; 				//address lsbyte
		
		j=5;
		for(i = 0; i < 4 ; ++i)
		{
			buf[j--] = *data & 0xff;
			*data >>= 8;
		}		

		return i2c2_send(eepromAddr, buf, 6);
}

int32_t read_data(uint32_t address , uint32_t* data)
{
	return read_parameter(address*4, data);
}

int32_t write_data(uint32_t address , uint32_t* data)
{
	return write_parameter(address*4, data);
}
