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
 * FirstTerm -- Smallest integer included in the sum
 * LastTerm  -- Largest integer included in the sum
 */

#define FirstTerm 1
#define LastTerm 100

/* Main program */

int main(void)
{
    int i, sum;

    sum = 0;
    for (i = FirstTerm; i <= LastTerm; i++) {
        sum += i;
    }
    printf("The sum of the numbers from %d to %d is %d\n",
           FirstTerm, LastTerm, sum);
    return 0;
}
