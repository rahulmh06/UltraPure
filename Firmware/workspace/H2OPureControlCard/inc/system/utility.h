/*
 * utility.h
 *
 *  Created on: 03-Dec-2022
 *      Author: Rahul
 */

#ifndef SYSTEM_UTILITY_H_
#define SYSTEM_UTILITY_H_

// Converts a floating-point/double number to a string.
int ftoa(float n, char* res, int afterpoint);

// Converts a given integer x to string str[].
// d is the number of digits required in the output.
// If d is more than the number of digits in x,
// then 0s are added at the beginning.
int intToStr(int x, char str[], int d);



void atoh(unsigned char *ascii_ptr, unsigned int *hex_val);

#endif /* SYSTEM_UTILITY_H_ */
