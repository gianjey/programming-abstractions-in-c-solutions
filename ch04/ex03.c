/*
 * File: ex03.c
 * ------------
 * Chapter 4, programming exercise 3.
 * This program computes the greatest common divisor of two
 * nonnegative integers with a recursive version of Euclid's
 * algorithm.
 */

#include <stdio.h>
#include "genlib.h"
#include "simpio.h"

/* Private function prototypes */

static int GCD(int x, int y);

/* Main program */

int main(void)
{
    int x, y;

    printf("This program computes greatest common divisors.\n");
    printf("Enter x: ");
    x = GetInteger();
    printf("Enter y: ");
    y = GetInteger();
    if (x < 0 || y < 0) Error("The numbers must not be negative");
    printf("GCD(%d, %d) = %d\n", x, y, GCD(x, y));
    return 0;
}

/*
 * Function: GCD
 * Usage: g = GCD(x, y);
 * ---------------------
 * Returns the greatest common divisor of the nonnegative integers
 * x and y, using Euclid's rule: if y divides x evenly, the answer
 * is y; otherwise it is the greatest common divisor of y and the
 * remainder of x divided by y.  The remainder is always smaller
 * than y, so the second argument shrinks on every call.
 *
 * Euclid's rule cannot be applied when y is 0, because it would
 * divide by zero.  That case is checked first: every integer
 * divides 0, so GCD(x, 0) is x (and GCD(0, 0) is taken to be 0).
 */

static int GCD(int x, int y)
{
    if (y == 0) return (x);
    if (x % y == 0) {
        return (y);
    } else {
        return (GCD(y, x % y));
    }
}
