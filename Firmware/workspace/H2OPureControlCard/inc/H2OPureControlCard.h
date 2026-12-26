/*****************************************************************************

 *   Name of project                     :   WaterPurifier Controller board
 *   Project Author/s                    :   Rahul Mhatre
 *   Date Written                        :   04/14/2017
 *   Modification History:
        >   Revision                    :
        >   Purpose of Modification     :
        >   Modification details        :
        >   Modified date               :
        >   Modified by                 :
 *****************************************************************************/

#ifndef __H2OPURECONTROLCARD_h__
#define __H2OPURECONTROLCARD_h__

//#ifdef __USE_CMSIS
//#include "LPC17xx.h"
//#endif

//#include<stdint.h>
//#include<LPC17xx.h>
//
///**Stack Size for all Task Except Confuguration Task**/
////#define STACKSIZE 100
//
////#define STACKSIZE_MAX 150
//
///** Stack Size for Configuraation Task**/
////#define STACK_FOR_CONFIG 200
//
///**To configure all port pins as output**/
//#define ALLOUTPUT 0xFFFFFFFF
//
///**Default Baud Rate for UART**/
//#define BAUD 115200
//
///**Default DLL Value for UART*/
//#define DEF_DLL 5
//
///**Default FDR Value for UART*/
//#define DEF_FDR 0x000000E5
//
///**Baud Rate for RS485 Communication*/
//#define RS485_BAUD 19200
//
///**Reset Indicator*/
//#define RESET   1
///**Alive Indicator*/
//#define ALIVE   2
///**Wakeon Indicator*/
//#define WAKEON  3
///**Wakeoff Indicator*/
//#define WAKEOFF 4
///** Result Queue Empty Indicator */
//#define RESULT_QEMPTY 5
///**Continuous Carton Indicator*/
//#define CONT_CARTON 6
///**Reject Indicator*/
//#define REJECT_INDICATOR    7
///**Accept Indicator*/
//#define ACCEPT_INDICATOR    8
//
///**Max Compare value calculated for the wheel*/
//#define COMPARE_VAL_FOR_WHEEL 47
//
///** The Maximum array size of RS485 Address Array **/
//#define MAXDRIVES 10
//
////Pointer to store the Destination Address in IAP
//extern uint32_t *puiDestAddr;
//
////The set of inidicator LEDs on the embed
//extern uint32_t *rgpuiIndicatorLED[8];
//
///** The Set of addresses of drives where the array index is the drive number */
//extern unsigned int uiRS485DriveAddresses[MAXDRIVES];
//
///***************************************************************************//**
//*   @brief      Brief: This is point of start for the project
//*   <pre>
//*   int main(void);</pre>
//*   \fn :  main(void)
//*   @date       : 05/10/2012
//*   @author     : Nikitha Nayak U
//*   @param      : None.
//*   @return     : int
//*   \defgroup main main
//*   @details    Here the scheduler is started. If no problem is encountered,
//*   @details    then control never gets out of this function
//*//***************************************************************************/
//int main (void);
//
///***************************************************************************//**
//*   @brief      Brief: This is the Initialisation Function.
//*   <pre>
//*   void vInitialise(void);</pre>
//*   \fn :  vInitialise(void)
//*   @date       : 25/06/2013
//*   @author     : Nikitha Nayak U
//*   @param      : None.
//*   @return     : None
//*   \defgroup vInitialise vInitialise
//*   @details    Here,the system, UART, External Interrupt,
//*   @details    Fault and cofiguration module gets initialised.
//*//***************************************************************************/
//void vInitialise(void);

#endif //__H2OPURECONTROLCARD_h__
