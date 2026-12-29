/*
 * File: ex03.c
 * ------------
 * Chapter 1, exercise 3.
 * This program computes the sum of the integers between 1 and 100,
 * the problem that the young Gauss is said to have solved instantly.
 * The sum is accumulated with a for loop.
 */

#include <stdio.h>
#include "genlib.h"

/*
 * Constants
 * ---------
 * LowerLimit -- First number in the sum
 * UpperLimit -- Last number in the sum
 */

#define LowerLimit 1
#define UpperLimit 100

/* Main program */

int main(void)
{
    int i, sum;

    sum = 0;
    for (i = LowerLimit; i <= UpperLimit; i++) {
        sum += i;
    }
    printf("The sum of the numbers from %d to %d is %d\n",
           LowerLimit, UpperLimit, sum);
    return 0;
}
