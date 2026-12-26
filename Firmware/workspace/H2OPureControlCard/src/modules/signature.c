/*****************************************************************************
*Module name                     :   signature.c

*Module ID                       :

*Purpose of the module           :  

*Author/s                        :   Rahul Mhatre

*Date written                    :   14/04/2017

*Modification History
    >   Revision                :
    >   Purpose of Modification :
    >   Modification details    :
    >   Modified date           :
    >   Modified by             :
*****************************************************************************/
#include "signature.h"
#include "AT24C512.h"
#include "status_indicator.h"
#include "task.h"
#include "AT24C512_address_map.h"

uint32_t validate_part(void);
void clear_signature_page(void); 
	
#define IAP_LOCATION 0x1FFF1FF1
typedef void (*IAP)(uint32_t [], uint32_t[] );
IAP iap_entry = (IAP) IAP_LOCATION;

uint32_t validate_signature(void)
{
		uint32_t i;
    uint32_t command[5] = {0,0,0,0,0};
    uint32_t result[5] = {0,0,0,0,0};
		uint32_t eeprom[4] = {0,0,0,0};
		
		if(validate_part()==1){
			return 1;
		}
	
		// get signaturefrom eeprom
		read_data(DIG_SIGNATURE_0, &eeprom[0]);
		read_data(DIG_SIGNATURE_1, &eeprom[1]);
		read_data(DIG_SIGNATURE_2, &eeprom[2]);
		read_data(DIG_SIGNATURE_3, &eeprom[3]);
		
		command[0] = 58;  // read device serial number
		iap_entry(command, result);
		
		if (result[0] == 0){
			for(i = 1; i < 5; i++) {
				if(result[i] != eeprom[i-1]){
					set_error(EEPROM_ERROR);
					return 1;
				}
			}
		}else{
			set_error(EEPROM_ERROR);
			return 1;
		}
		
		return 0;
}

uint32_t write_signature(void)
{
    uint32_t command[5] = {0,0,0,0,0};
    uint32_t result[5]  = {0,0,0,0,0};
		
		if(validate_part()==1){
			return 1;
		}

		command[0] = 58;  // read device serial number
		iap_entry(command, result);
		
		clear_signature_page();
		
		if (result[0] == 0) {
			// write signaturefrom eeprom
			write_data(DIG_SIGNATURE_0, &result[1]);
			vTaskDelay(WORD_WRITE_DELAY);
			write_data(DIG_SIGNATURE_1, &result[2]);
			vTaskDelay(WORD_WRITE_DELAY);
			write_data(DIG_SIGNATURE_2, &result[3]);
			vTaskDelay(WORD_WRITE_DELAY);
			write_data(DIG_SIGNATURE_3, &result[4]);
			vTaskDelay(WORD_WRITE_DELAY);
		}else{
			set_error(EEPROM_ERROR);
			return 1;
		}

		return validate_signature();
}

uint32_t validate_part(void)
{
	uint32_t command[5] = {0,0,0,0,0};
  uint32_t result[5]  = {0,0,0,0,0};
	const uint32_t PART_ID = 0x26013F37;
		command[0] = 54;    // partID
		iap_entry(command, result);
		if ((result[0] != 0)||( result[1] != PART_ID)){
				set_error(LPC1768_ERROR);
				return 1;
			}
	return 0;
}

void clear_signature_page(void)
{
//	uint32_t data=0xFFFFFFFF;	
	
//	write_data(DIG_SIGNATURE_0, &data);
//	vTaskDelay(WORD_WRITE_DELAY);
//	write_data(DIG_SIGNATURE_1, &data);
//	vTaskDelay(WORD_WRITE_DELAY);
//	write_data(DIG_SIGNATURE_2, &data);
//	vTaskDelay(WORD_WRITE_DELAY);
//	write_data(DIG_SIGNATURE_3, &data);
//	vTaskDelay(WORD_WRITE_DELAY);
//	write_data(DIG_SIGNATURE_4, &data);
//	vTaskDelay(WORD_WRITE_DELAY);
//	write_data(DIG_SIGNATURE_5, &data);
//	vTaskDelay(WORD_WRITE_DELAY);
//	write_data(DIG_SIGNATURE_6, &data);
//	vTaskDelay(WORD_WRITE_DELAY);
//	write_data(DIG_SIGNATURE_7, &data);
//	vTaskDelay(WORD_WRITE_DELAY);
//	write_data(DIG_SIGNATURE_8, &data);
//	vTaskDelay(WORD_WRITE_DELAY);
//	write_data(DIG_SIGNATURE_9, &data);
//	vTaskDelay(WORD_WRITE_DELAY);
//	write_data(DIG_SIGNATURE_10, &data);
//	vTaskDelay(WORD_WRITE_DELAY);
//	write_data(DIG_SIGNATURE_11, &data);
//	vTaskDelay(WORD_WRITE_DELAY);
//	write_data(DIG_SIGNATURE_12, &data);
//	vTaskDelay(WORD_WRITE_DELAY);
//	write_data(DIG_SIGNATURE_13, &data);
//	vTaskDelay(WORD_WRITE_DELAY);
//	write_data(DIG_SIGNATURE_14, &data);
//	vTaskDelay(WORD_WRITE_DELAY);
//	write_data(DIG_SIGNATURE_15, &data);
//	vTaskDelay(WORD_WRITE_DELAY);
	
}
