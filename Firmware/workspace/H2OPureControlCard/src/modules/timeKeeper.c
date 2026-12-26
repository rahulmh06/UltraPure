/*****************************************************************************
*Module name                     :   timeKeeper.c

*Module ID                       :

*Purpose of the module           :  

*Author/s                        :   Rahul Mhatre

*Date written                    :   31/12/2017
*Modified on 										 :   

*Modification History
		>   Revision                :
		>   Purpose of Modification :
		>   Modification details    :
		>   Modified date           :
		>   Modified by             :
*****************************************************************************/
#include "timeKeeper.h"

uint32_t time_tick=0;
/*****************************************************************************
**         
******************************************************************************/
uint32_t get_current_timeStamp()
{
	// return current time 
	return time_tick;
}

void set_current_timeStamp(uint32_t time)
{
	// initialize current time veriable
	time_tick = time;
}

void vUpdateTickCallback(TimerHandle_t xTimer)
{
	// increament current time veriable by one
	time_tick++;
}

uint16_t get_time_remaining(uint32_t end_time, uint32_t *remaining_time)
{
	// return difference between current time and end time
	*remaining_time = end_time-time_tick;
	// compare the end_time with current value.
	return time_tick >= end_time;
}

uint16_t is_time_out(uint32_t end_time)
{
	// compare the end_time with current value.
	return time_tick >= end_time;
}

/*****************************************************************************
**                            End Of File
******************************************************************************/
