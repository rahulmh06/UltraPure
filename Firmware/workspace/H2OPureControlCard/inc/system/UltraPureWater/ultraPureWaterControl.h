#ifndef _SM_ULTRA_PUREWATERCONTROL_H
#define _SM_ULTRA_PUREWATERCONTROL_H

#include "FreeRTOS.h"

void ultra_pureWater_event(uint8_t eventId);
void ultra_pureWater_enable(uint8_t func, uint8_t en);
void vUpdateType_1_StatusCallback();
//
void configure_type1_output(uint8_t fnId, int relayId);
void configure_type1_input(uint8_t fnId, int DIId);
void configure_type1_timing(uint8_t fnId, int relayId);
//
void initialize_type1_system(void);



#endif // _SM_PUREWATERCONTROL_H

