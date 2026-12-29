/*
 * File: ex10.c
 * ------------
 * Chapter 1, exercise 10.
 * This program approximates pi by adding up the first 10,000
 * terms of Leibniz's series
 *
 *     pi / 4 = 1 - 1/3 + 1/5 - 1/7 + 1/9 - ...
 *
 * and multiplying the result by 4.
 */

#include <stdio.h>
#include "genlib.h"

/*
 * Constant: NTerms
 * ----------------
 * Number of terms of the series included in the sum.
 */

#define NTerms 10000

/* Main program */

int main(void)
{
    int i, sign;
    double sum;

    sum = 0;
    sign = 1;
    for (i = 0; i < NTerms; i++) {
        sum += sign / (2.0 * i + 1);
        sign = -sign;
    }
    printf("Approximation of pi with %d terms: %.10f\n",
           NTerms, 4 * sum);
    return 0;
}
