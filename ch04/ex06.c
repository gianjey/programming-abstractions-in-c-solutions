/*
 * File: ex06.c
 * ------------
 * Chapter 4, programming exercise 6.
 * This program tests DigitSum, a recursive function that adds up
 * the decimal digits of a nonnegative integer.
 */

#include <stdio.h>
#include "genlib.h"
#include "simpio.h"

/* Private function prototypes */

static int DigitSum(int n);

/* Main program */

int main(void)
{
    int n;

    printf("This program sums the digits of an integer.\n");
    printf("Enter a nonnegative integer: ");
    n = GetInteger();
    if (n < 0) Error("The number must not be negative");
    printf("DigitSum(%d) = %d\n", n, DigitSum(n));
    return 0;
}

/*
 * Function: DigitSum
 * Usage: sum = DigitSum(n);
 * -------------------------
 * Returns the sum of the decimal digits of the nonnegative
 * integer n.  A number below 10 is its own digit sum.  A larger
 * number splits into its last digit (n % 10) and the number
 * formed by the digits before it (n / 10), which is smaller than
 * n and is handled recursively.
 */

static int DigitSum(int n)
{
    if (n < 10) {
        return (n);
    } else {
        return (DigitSum(n / 10) + n % 10);
    }
}
