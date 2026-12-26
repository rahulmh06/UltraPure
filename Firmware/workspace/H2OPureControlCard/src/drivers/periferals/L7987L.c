#include "L7987L.h"
#include "output.h"
#include "pwm.h"


/*****************************************************************************/
int32_t set_L7987L_output(unsigned int id, uint32_t speed)
{
		updatePulseWidth(id, speed); // set pwm width
	
		if(speed)
			set_L7987L(id, 1);
		else
			set_L7987L(id, 0);
		
		return 0;
}

/*****************************************************************************/
