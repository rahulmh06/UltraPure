#ifndef _SM_PUREWATERCONTROL_H
#define _SM_PUREWATERCONTROL_H

#include "FreeRTOS.h"


void pureWater_event(uint8_t eventId);
void pureWater_enable(uint8_t en);
void recirculation_enable(uint8_t en);
void vUpdateType_2_StatusCallback();

void configure_type2_output(uint8_t fnId, int relayId);
void configure_type2_variable_output(uint8_t fnId, int AOId, unsigned int value);

void configure_type2_input(uint8_t fnId, int DIId);
void configure_type2_timing(uint8_t fnId, int relayId);

void initialize_type2_system(void);



#endif // _SM_PUREWATERCONTROL_H

