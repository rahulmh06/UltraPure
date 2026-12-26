/*
 * Pressure.h
 *
 *  Created on: 31-Jan-2025
 *      Author: rahul
 */

#ifndef MODULES_PRESSURE_H_
#define MODULES_PRESSURE_H_

enum PRESSURE_ID{PRESSURE_MTR1=0, MAX_PRESSURE_COUNT};
float get_pressure();
void enable_pressureMeter(int flowId);
void disable_pressureMeter(int flowId);

void init_pressure();

#endif /* MODULES_PRESSURE_H_ */
