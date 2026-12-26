/*
 * command_interface.c
 *
 *  Created on: 24-Mar-2021
 *      Author: Rahul
 */

#include "Flow.h"
#include "command_interface.h"
#include "uart.h"
#include "leak.h"
#include "uvLight.h"
#include "conductivity.h"
#include "level.h"
#include "PureWaterControl.h"
#include "UltraPureWater/ultraPureWaterControl.h"
#include "output_controller.h"
#include "utility.h"
#include "system_info.h"
#include "SM_PureWater.h"
#include "input.h"

//#include "PureWaterControl.h"

volatile uint8_t vrProcessBuffer[MAX_MESSAGE_SIZE];

static volatile uint32_t ulLastPcMessage = 0; // tick of the last valid message

uint8_t is_pc_link_lost(void)
{
	// read this before the clock, so that a message arriving in between
	// can't make the difference negative
	uint32_t last = ulLastPcMessage;

	return (xTaskGetTickCount() - last) > pdMS_TO_TICKS(PC_LINK_TIMEOUT_MS);
}

// Read one message, '<' to MSG_END, into vrProcessBuffer.
// Returns its length, or 0 if it is damaged, too long or incomplete. Such a
// message must not be processed.
static unsigned int uiReadMessage(void)
{
	unsigned int uiMsgIndex = 0, i;
	unsigned char ucRxChar, started = 0, closed = 0, valid = 1;

	// clear the old message, so that a short one can't pick up its digits
	for(i=0;i<MAX_MESSAGE_SIZE;i++) vrProcessBuffer[i] = 0;

	while(pdPASS == xQueueReceive(xQueueUARTRxBuffer,&ucRxChar,50))
	{
		if(ucRxChar == '<'){ // always the start of a message, drop anything before it
			uiMsgIndex = 0;
			started = 1;
			closed = 0;
			valid = 1;
		}else if(ucRxChar == '>'){
			closed = 1;
		}

		if(uiMsgIndex < MAX_MESSAGE_SIZE){
			vrProcessBuffer[uiMsgIndex++] = ucRxChar;
		}else{
			valid = 0; // too long
		}

		if(ucRxChar == MSG_END){
			return (started && closed && valid) ? uiMsgIndex : 0;
		}
	}

	return 0; // timeout, the end of the message was lost
}


void vTaskCmdInterface(void* pvParameters )
{
	unsigned char ascii_ptr[5];
	unsigned int hex_val,hex_val2;

	//Take the semaphore initially to ensure that the semaphore is empty
	xSemaphoreTake(xSemaphoreRxUART,0);

	while(1)
	{
		//Take the counting semaphore from the UART Handler and process command one by one
		xSemaphoreTake(xSemaphoreRxUART,portMAX_DELAY);

		if(uiReadMessage() == 0) continue; // ignore bad message
		ulLastPcMessage = xTaskGetTickCount();

		hex_val = 0;
		ascii_ptr[0]='0';ascii_ptr[1]='0';ascii_ptr[2]='0';ascii_ptr[3]='0';ascii_ptr[4]='0';

		/* Switch Structure for interpreting command given by PC*/
		switch(vrProcessBuffer[1])
		{
		// heartbeat answer from PC, no reply-----------
		case 'L':
			break;

		// alarm generated-----------
		case 'A':

			break;
			// result report-----------
		case 'P':

			break;
			/**************************************************/
		case 'C':

			if(vrProcessBuffer[2] == 'G'){
				//cell Id
				ascii_ptr[0] = vrProcessBuffer[4];
				ascii_ptr[1] = vrProcessBuffer[3];
				atoh((unsigned char *)ascii_ptr, &hex_val);
				// cell const value
				ascii_ptr[0] = vrProcessBuffer[10];
				ascii_ptr[1] = vrProcessBuffer[9];
				ascii_ptr[2] = vrProcessBuffer[8];
				ascii_ptr[3] = vrProcessBuffer[7];
				ascii_ptr[4] = vrProcessBuffer[6];
				atoh((unsigned char *)ascii_ptr, &hex_val2);

				calibrate_conductivity_constant(hex_val-1,hex_val2);
			}else if(vrProcessBuffer[2] == 'a'){
				//cell resistor id
				ascii_ptr[0] = vrProcessBuffer[3];
				atoh((unsigned char *)ascii_ptr, &hex_val);
				// cell reference resistor value
				ascii_ptr[0] = vrProcessBuffer[8];
				ascii_ptr[1] = vrProcessBuffer[7];
				ascii_ptr[2] = vrProcessBuffer[6];
				ascii_ptr[3] = vrProcessBuffer[5];
				ascii_ptr[4] = vrProcessBuffer[4];
				atoh((unsigned char *)ascii_ptr, &hex_val2);

				set_cell_ref_resistance(hex_val-1,hex_val2);

			}else if(vrProcessBuffer[2] == 'b'){
				//temperature resistor id
				ascii_ptr[0] = vrProcessBuffer[3];
				atoh((unsigned char *)ascii_ptr, &hex_val);
				// temperature reference resistor value
				ascii_ptr[0] = vrProcessBuffer[8];
				ascii_ptr[1] = vrProcessBuffer[7];
				ascii_ptr[2] = vrProcessBuffer[6];
				ascii_ptr[3] = vrProcessBuffer[5];
				ascii_ptr[4] = vrProcessBuffer[4];
				atoh((unsigned char *)ascii_ptr, &hex_val2);

				set_temperature_ref_resistance(hex_val-1,hex_val2);

			}else{
				ascii_ptr[0] = vrProcessBuffer[6];
				ascii_ptr[1] = vrProcessBuffer[5];
				ascii_ptr[2] = vrProcessBuffer[4];
				ascii_ptr[3] = vrProcessBuffer[3];

				atoh((unsigned char *)ascii_ptr, &hex_val);

				if(vrProcessBuffer[2] == 'A'){calibrate_level(LVL_FULL, hex_val); }
				else if(vrProcessBuffer[2] == 'B'){calibrate_level(LVL_EMPTY, hex_val); }
				else if(vrProcessBuffer[2] == 'C'){calibrate_level(LVL_START,hex_val); }
				else if(vrProcessBuffer[2] == 'D'){calibrate_level(LVL_MIN,hex_val); }
				else if(vrProcessBuffer[2] == 'E'){calibrate_level(LVL_MAX,hex_val); }
				else if(vrProcessBuffer[2] == 'F'){calibrate_level(TANK_FULL_LTRS,hex_val); }
			}

			break;
			/**************************************************/
			//reset alarm--------------
		case 'R':
			ascii_ptr[0] = vrProcessBuffer[4];
			ascii_ptr[1] = vrProcessBuffer[3];
			atoh((unsigned char *)ascii_ptr, &hex_val);

			if(vrProcessBuffer[2] == 'L'){ clear_leak_error(vrProcessBuffer[4]); }
			else if(vrProcessBuffer[2] == 'U'){ clear_uvfb_error(hex_val-1); }

			//			if(vrProcessBuffer[2] == 'F'){ clear_flow_error(vrProcessBuffer[4]); }


			break;
			/**************************************************/
			//disable modules-----
		case 'D':
			ascii_ptr[0] = vrProcessBuffer[4];
			ascii_ptr[1] = vrProcessBuffer[3];
			atoh((unsigned char *)ascii_ptr, &hex_val);

			if(vrProcessBuffer[2] == 'L'){ disable_leakDetector(vrProcessBuffer[4]); }
			else if(vrProcessBuffer[2] == 'D'){lDO_disable(hex_val-1);}
			else if(vrProcessBuffer[2] == 'U'){disable_uv_feedbak(hex_val-1);}
			else if(vrProcessBuffer[2] == 'I'){lDI_disable(hex_val-1);}
			else if(vrProcessBuffer[2] == 'C'){disable_conductivity_cell(hex_val-1);}
			else if(vrProcessBuffer[2] == 'T'){disable_temperature_comp(hex_val-1);}
			else if(vrProcessBuffer[2] == 'R'){disable_display_conductivity_temperature(hex_val-1);}
			else if(vrProcessBuffer[2] == 'V'){disable_level_measurment();}

			//			if(vrProcessBuffer[2] == 'F'){ disable_flowMeter(vrProcessBuffer[4]); }
			//			if(vrProcessBuffer[2] == 'U'){ disable_uv(vrProcessBuffer[4]); }
			//			//			if(vrProcessBuffer[2] == 'V'){ disable_level_measurment(vrProcessBuffer[4]); }
			//			if(vrProcessBuffer[2] == 'C'){ disable_conductivity_measurment(vrProcessBuffer[4]); }

			break;
			/**************************************************/
			//enable modules-----
		case 'E':
			ascii_ptr[0] = vrProcessBuffer[4];
			ascii_ptr[1] = vrProcessBuffer[3];
			atoh((unsigned char *)ascii_ptr, &hex_val);

			if(vrProcessBuffer[2] == 'L'){ enable_leakDetector(vrProcessBuffer[4]); }
			else if(vrProcessBuffer[2] == 'D'){lDO_enable(hex_val-1);}
			else if(vrProcessBuffer[2] == 'U'){enable_uv_feedbak(hex_val-1);}
			else if(vrProcessBuffer[2] == 'I'){lDI_enable(hex_val-1);}
			else if(vrProcessBuffer[2] == 'C'){enable_conductivity_cell(hex_val-1);}
			else if(vrProcessBuffer[2] == 'T'){enable_temperature_comp(hex_val-1);}
			else if(vrProcessBuffer[2] == 'R'){enable_display_conductivity_temperature(hex_val-1);}
			else if(vrProcessBuffer[2] == 'V'){enable_level_measurment();}

			//			if(vrProcessBuffer[2] == 'F'){ enable_flowMeter(vrProcessBuffer[4]); }
			//			if(vrProcessBuffer[2] == 'U'){ enable_uv(vrProcessBuffer[4]); }
			//			//			if(vrProcessBuffer[2] == 'V'){ enable_level_measurment(vrProcessBuffer[4]); }
			//			if(vrProcessBuffer[2] == 'C'){ enable_conductivity_measurment(vrProcessBuffer[4]); }

			break;
			/**************************************************/
		case 'O':
			ascii_ptr[0] = vrProcessBuffer[4];
			ascii_ptr[1] = vrProcessBuffer[3];
			atoh((unsigned char *)ascii_ptr, &hex_val);

			if(vrProcessBuffer[2] == 'D'){ lDO_ON(hex_val-1);}

			break;
			/**************************************************/
		case 'F':
			ascii_ptr[0] = vrProcessBuffer[4];
			ascii_ptr[1] = vrProcessBuffer[3];
			atoh((unsigned char *)ascii_ptr, &hex_val);

			if(vrProcessBuffer[2] == 'D'){ lDO_OFF(hex_val-1);}
			break;
			/**************************************************/
		case 'T':
			//if(vrProcessBuffer[2] == 'R'){ report_OnTime(vrProcessBuffer[4]);}
			break;
			/**************************************************/
			/**************************************************/
		case 'V':
			if(vrProcessBuffer[2] == 'H'){report_HW_version();}
			else if(vrProcessBuffer[2] == 'S'){report_SW_version();}
			else if(vrProcessBuffer[2] == 'M'){report_model_version();}
			else if(vrProcessBuffer[2] == 'N'){report_serial_version();}

			vrProcessBuffer[1] =0x06;
			vrProcessBuffer[2] ='X';
			vrProcessBuffer[3] ='X';
			vrProcessBuffer[4] ='X';

			break;
			/**************************************************/
			// type 2
			/**************************************************/
		case '2':
			switch(vrProcessBuffer[2]){
			case '0' ... '9': // type 2 events
			pureWater_event(vrProcessBuffer[2]);
			break;

			case '!': // type 2 input id
				ascii_ptr[0] = vrProcessBuffer[4];
				ascii_ptr[1] = vrProcessBuffer[3];
				atoh((unsigned char *)ascii_ptr, &hex_val);
				configure_type2_input(vrProcessBuffer[2], hex_val);
				break;

			case 'A' ... 'Z': // type 2 output id
			ascii_ptr[0] = vrProcessBuffer[4];
			ascii_ptr[1] = vrProcessBuffer[3];
			atoh((unsigned char *)ascii_ptr, &hex_val);
			configure_type2_output(vrProcessBuffer[2], hex_val);
			break;

			case 'a' ... 'z': // type 2 timing
			ascii_ptr[0] = vrProcessBuffer[7];
			ascii_ptr[1] = vrProcessBuffer[6];
			ascii_ptr[2] = vrProcessBuffer[5];
			ascii_ptr[3] = vrProcessBuffer[4];
			ascii_ptr[4] = vrProcessBuffer[3];
			atoh((unsigned char *)ascii_ptr, &hex_val);
			configure_type2_timing(vrProcessBuffer[2], hex_val);
			break;

			case '@':  // type 2 enable disable
				pureWater_enable(vrProcessBuffer[4]);
				break;

			}
			break;

			/**************************************************/
			// type 1
			/**************************************************/
			case '1':
				switch(vrProcessBuffer[2]){
				case '0' ... '9': // type 1 events
				ultra_pureWater_event(vrProcessBuffer[2]);
				break;

				case '!': // type 1 input id
					ascii_ptr[0] = vrProcessBuffer[4];
					ascii_ptr[1] = vrProcessBuffer[3];
					atoh((unsigned char *)ascii_ptr, &hex_val);
					configure_type1_input(vrProcessBuffer[2], hex_val);
					break;

				case 'A' ... 'Z': // type 1 output id
				ascii_ptr[0] = vrProcessBuffer[4];
				ascii_ptr[1] = vrProcessBuffer[3];
				atoh((unsigned char *)ascii_ptr, &hex_val);
				configure_type1_output(vrProcessBuffer[2], hex_val);
				break;

				case 'a' ... 'z': // type 1 timing
				ascii_ptr[0] = vrProcessBuffer[7];
				ascii_ptr[1] = vrProcessBuffer[6];
				ascii_ptr[2] = vrProcessBuffer[5];
				ascii_ptr[3] = vrProcessBuffer[4];
				ascii_ptr[4] = vrProcessBuffer[3];
				atoh((unsigned char *)ascii_ptr, &hex_val);
				configure_type1_timing(vrProcessBuffer[2], hex_val);
				break;

				case '@':  // type 1 enable disable
					ultra_pureWater_enable(vrProcessBuffer[3], vrProcessBuffer[4]);
					break;

				}
				break;
				/**************************************************/



				//		case 'U':
				//			if(vrProcessBuffer[2] == 'S'){ uv_start(vrProcessBuffer[4]); }
				//			if(vrProcessBuffer[2] == 'P'){ uv_stop(vrProcessBuffer[4]); }
				//			if(vrProcessBuffer[2] == 'T'){ report_total_burning_hours(vrProcessBuffer[4]);}
				//
				//			break;
				//			/**************************************************/
				//		case 'V':
				//			if(vrProcessBuffer[2] == 'S'){ start_Dispence(1,100000); } //[3,4,5,6,7]
				//			if(vrProcessBuffer[2] == 'P'){ stop_Dispence(vrProcessBuffer[4]); }
				//			if(vrProcessBuffer[2] == 'T'){ report_total_consumtion(vrProcessBuffer[4]);}
				//			//if(vrProcessBuffer[2] == 'C'){ "NOP";}
				//
				//			break;
				//			/**************************************************/
				//		case 'P':
				//			if(vrProcessBuffer[2] == 'S'){ start_pureWater_production(); }
				//			if(vrProcessBuffer[2] == 'P'){ stop_pureWater_production(); }
				//			break;
				/**************************************************/
				//		case 'O':
				//			if(vrProcessBuffer[2] == 'D'){ configure_dispence_valve(vrProcessBuffer[3], vrProcessBuffer[4]);}
				//			if(vrProcessBuffer[2] == 'P'){ configure_FeedWaterPressurePump(vrProcessBuffer[4]);}
				//			if(vrProcessBuffer[2] == 'F'){ configure_FeedwaterValve(vrProcessBuffer[4]);}
				//			if(vrProcessBuffer[2] == 'O'){ configure_RO_Pump(vrProcessBuffer[4]);}
				//			if(vrProcessBuffer[2] == 'R'){ configure_RinsingValve(vrProcessBuffer[4]);}
				//			if(vrProcessBuffer[2] == 'D'){ configure_DiversionValve(vrProcessBuffer[4]);}
				//			if(vrProcessBuffer[2] == 'M'){ configure_PermeateValve(vrProcessBuffer[4]);}
				//			break;
				/**************************************************/
				//		case 'T':
				//			if(vrProcessBuffer[2] == 'R'){ configure_RinsingValveOnTime(vrProcessBuffer[4]);}
				//			if(vrProcessBuffer[2] == 'D'){ configure_DiversionValveOnTime(vrProcessBuffer[4]);}
				//			if(vrProcessBuffer[2] == 'M'){ configure_DiversionValveOffTime(vrProcessBuffer[4]);}
				//			if(vrProcessBuffer[2] == 'O'){ configure_PressureBuildTime(vrProcessBuffer[4]);}
				//			break;
				/**************************************************/


				default :
					vrProcessBuffer[1] =  '^';
					vrProcessBuffer[3] =  '0';
					vrProcessBuffer[4] =  '0';
					sendMsgToPC((uint8_t*)&vrProcessBuffer[1], 4, 0); //8-12-24
					break;
		}
	//	sendMsgToPC((uint8_t*)&vrProcessBuffer[1], 4, 0); //8-12-24
	}
}
