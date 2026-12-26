/*
 * utility
 *
 *  Created on: 03-Dec-2022
 *      Author: Rahul
 */

// C program for implementation of ftoa()
#include <math.h>
#include <stdio.h>

// Reverses a string 'str' of length 'len'
void reverse(char* str, int len)
{
    int i = 0, j = len - 1, temp;
    while (i < j) {
        temp = str[i];
        str[i] = str[j];
        str[j] = temp;
        i++;
        j--;
    }
}

// Converts a given integer x to string str[].
// d is the number of digits required in the output.
// If d is more than the number of digits in x,
// then 0s are added at the beginning.
int intToStr(int x, char* str, int d)
{
    int i = 0;
    while (x) {
        str[i++] = (x % 10) + '0';
        x = x / 10;
    }

    // If number of digits required is more, then
    // add 0s at the beginning
    while (i < d)
        str[i++] = '0';

    reverse(str, i);
    str[i] = '\0';
    return i;
}

// Converts a floating-point/double number to a string.
int ftoa(float n, char* res, int afterpoint)
{
    // Extract integer part
    int ipart = (int)n;

    // Extract floating part
    float fpart = n - (float)ipart;

    // convert integer part to string
    int i = intToStr(ipart, res, 0);
    int j=0;
    // check for display option after point
    if (afterpoint != 0) {
        res[i] = '.'; // add dot

        // Get the value of fraction part upto given no.
        // of points after dot. The third parameter
        // is needed to handle cases like 233.007
        fpart = fpart * pow(10, afterpoint);

        j=intToStr((int)fpart, res + i + 1, afterpoint);
    }
    return i+j;
}



void atoh(unsigned char *ascii_ptr, unsigned int *hex_val)
{
//	int i;

//	for(i = 0; i < (len / 2); i++)
//	{

//		*hex_val   = (*(ascii_ptr+(2*i)) <= '9') ? ((*(ascii_ptr+(2*i)) - '0') * 16 ) :  (((*(ascii_ptr+(2*i)) - 'A') + 10) << 4);
//		*hex_val  |= (*(ascii_ptr+(2*i)+1) <= '9') ? (*(ascii_ptr+(2*i)+1) - '0') :  (*(ascii_ptr+(2*i)+1) - 'A' + 10);



//        *(hex_ptr+i)   = (*(ascii_ptr+(2*i)) <= '9') ? ((*(ascii_ptr+(2*i)) - '0') * 16 ) :  (((*(ascii_ptr+(2*i)) - 'A') + 10) << 4);
//		        *(hex_ptr+i)  |= (*(ascii_ptr+(2*i)+1) <= '9') ? (*(ascii_ptr+(2*i)+1) - '0') :  (*(ascii_ptr+(2*i)+1) - 'A' + 10);

//	}

//    *hex_val    = (*(ascii_ptr  ) <= '9') ? ((*(ascii_ptr  ) - '0') << 16 ) :  (((*(ascii_ptr  ) - 'A')+ 10) << 16 );
//    *hex_val   |= (*(ascii_ptr+1) <= '9') ? ((*(ascii_ptr+1) - '0') << 12 ) :  (((*(ascii_ptr+1) - 'A')+ 10) << 12 );
//    *hex_val   |= (*(ascii_ptr+2) <= '9') ? ((*(ascii_ptr+2) - '0') <<  8 ) :  (((*(ascii_ptr+2) - 'A')+ 10) <<  8 );
//    *hex_val   |= (*(ascii_ptr+3) <= '9') ? ((*(ascii_ptr+3) - '0') <<  4 ) :  (((*(ascii_ptr+3) - 'A')+ 10) <<  4 );
//    *hex_val   |= (*(ascii_ptr+4) <= '9') ? ((*(ascii_ptr+4) - '0')       ) :  (((*(ascii_ptr+4) - 'A')+ 10)       );

    *hex_val    = (*(ascii_ptr+4) <= '9') ? ((*(ascii_ptr+4) - '0') << 16 ) :  (((*(ascii_ptr+4) - 'A')+ 10) << 16 );
    *hex_val   |= (*(ascii_ptr+3) <= '9') ? ((*(ascii_ptr+3) - '0') << 12 ) :  (((*(ascii_ptr+3) - 'A')+ 10) << 12 );
    *hex_val   |= (*(ascii_ptr+2) <= '9') ? ((*(ascii_ptr+2) - '0') <<  8 ) :  (((*(ascii_ptr+2) - 'A')+ 10) <<  8 );
    *hex_val   |= (*(ascii_ptr+1) <= '9') ? ((*(ascii_ptr+1) - '0') <<  4 ) :  (((*(ascii_ptr+1) - 'A')+ 10) <<  4 );
    *hex_val   |= (*(ascii_ptr  ) <= '9') ? ((*(ascii_ptr  ) - '0')       ) :  (((*(ascii_ptr  ) - 'A')+ 10)       );

}
