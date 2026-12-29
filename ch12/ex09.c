/*
 * File: ex09.c
 * ------------
 * Chapter 12, programming exercise 9.
 * This program uses the bigint.h interface to display a table of
 * the powers of two, from 2 to the 0 up to 2 to the 99.
 */

#include <stdio.h>
#include "genlib.h"
#include "bigint.h"

/* Constants */

#define LowerLimit 0
#define UpperLimit 99

/* Private function prototypes */

static bigIntADT BigPowerOfTwo(int k);

/* Main program */

int main(void)
{
    bigIntADT power;
    int i;

    power = BigPowerOfTwo(LowerLimit);
    for (i = LowerLimit; i <= UpperLimit; i++) {
        printf("2 ^ %2d = %s\n", i, BigIntToString(power));
        power = AddBigInt(power, power);
    }
    return (0);
}

/*
 * Function: BigPowerOfTwo
 * Usage: n = BigPowerOfTwo(k);
 * ----------------------------
 * Returns 2 raised to the power k (k >= 0) as a bigIntADT.  The
 * zeroth power is 1; every other power is twice the previous one.
 * The main program calls this function only for the first line of
 * the table and then doubles the value at each step.
 */

static bigIntADT BigPowerOfTwo(int k)
{
    if (k == 0) return (NewBigInt(1));
    return (MultiplyBigInt(NewBigInt(2), BigPowerOfTwo(k - 1)));
}
