/*
 * File: ex02.c
 * ------------
 * Chapter 4, programming exercise 2.
 * This program tests RaiseIntToPower, a recursive function that
 * raises an integer to a nonnegative integer power.
 */

#include <stdio.h>
#include "genlib.h"
#include "simpio.h"

/* Private function prototypes */

static int RaiseIntToPower(int n, int k);

/* Main program */

int main(void)
{
    int n, k;

    printf("This program computes n to the power k.\n");
    printf("Enter n: ");
    n = GetInteger();
    printf("Enter k: ");
    k = GetInteger();
    if (k < 0) Error("The exponent must not be negative");
    printf("%d to the power %d = %d\n", n, k, RaiseIntToPower(n, k));
    return 0;
}

/*
 * Function: RaiseIntToPower
 * Usage: p = RaiseIntToPower(n, k);
 * ---------------------------------
 * Returns n raised to the power k, where k must not be negative.
 * The simple case is k == 0, for which the result is 1 (this
 * includes 0 to the power 0, by the usual convention).  In every
 * other case the result is n times n to the power k - 1.  The
 * result must fit in an int; no overflow check is made.
 */

static int RaiseIntToPower(int n, int k)
{
    if (k == 0) {
        return (1);
    } else {
        return (n * RaiseIntToPower(n, k - 1));
    }
}
