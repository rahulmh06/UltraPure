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

#endif
