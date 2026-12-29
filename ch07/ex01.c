/*
 * File: ex01.c
 * ------------
 * Chapter 7, programming exercise 1.
 * This program implements RaiseToPower(x, n) with a recursive
 * divide-and-conquer strategy that runs in O(log N) time.  The
 * program reads a base and an exponent, prints the result, and
 * reports how many calls to RaiseToPower were needed, so that
 * the logarithmic behavior can be observed directly.
 */

#include <stdio.h>
#include "genlib.h"
#include "simpio.h"

/* Private variables */

static int nCalls;      /* Number of calls made to RaiseToPower */

/* Function prototypes */

double RaiseToPower(double x, int n);

/* Main program */

int main(void)
{
    double x, result;
    int n;

    printf("This program computes x to the power n.\n");
    printf("Enter x: ");
    x = GetReal();
    printf("Enter n: ");
    n = GetInteger();
    nCalls = 0;
    result = RaiseToPower(x, n);
    printf("RaiseToPower(%.10g, %d) = %.10g\n", x, n, result);
    printf("Number of calls to RaiseToPower: %d\n", nCalls);
    return (0);
}

/*
 * Function: RaiseToPower
 * Usage: y = RaiseToPower(x, n);
 * ------------------------------
 * This function returns x raised to the integer power n.  The
 * implementation depends on the fact that
 *
 *      x^(2k)   = x^k * x^k
 *      x^(2k+1) = x * x^k * x^k
 *
 * so that each recursive call cuts the exponent in half.  The
 * half-size power is computed only once and then squared, which
 * means that the depth of the recursion, and therefore the running
 * time, is O(log N).  Negative exponents are handled by computing
 * the reciprocal of the corresponding positive power.
 */

double RaiseToPower(double x, int n)
{
    double half;

    nCalls++;
    if (n == 0) return (1.0);
    if (n < 0) return (1.0 / (x * RaiseToPower(x, -(n + 1))));
    half = RaiseToPower(x, n / 2);
    if (n % 2 == 0) {
        return (half * half);
    } else {
        return (x * half * half);
    }
}
