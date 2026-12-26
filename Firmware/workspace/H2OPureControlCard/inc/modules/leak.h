/*****************************************************************************
*Module name                     :   leak.h

*Module ID                       :

*Purpose of the module           :  Header file for leak.c 

*Author/s                        :   Rahul Mhatre

*Date written                    :   27/03/2021

*Modification History
    >   Revision                :
    >   Purpose of Modification :
    >   Modification details    :
    >   Modified date           :
    >   Modified by             :

*****************************************************************************/
#ifndef __LEAK_h__
#define __LEAK_h__

void enable_leakDetector(int leakId);
void disable_leakDetector(int leakId);
void clear_leak_error(int leakId);
void report_pending_leaks(void); // call from a task or timer callback, never from an interrupt

#endif
