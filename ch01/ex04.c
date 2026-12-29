/*
 * File: ex04.c
 * ------------
 * Chapter 1, exercise 4.
 * This program reads a positive integer N and displays the sum of
 * the first N odd integers (1 + 3 + 5 + ...).
 */

#include <stdio.h>
#include "genlib.h"
#include "simpio.h"

/* Private function prototypes */

static long SumOfOdds(int n);

/* Main program */

int main(void)
{
    int n;

    printf("This program adds up the first N odd integers.\n");
    printf("Enter N: ");
    n = GetInteger();
    if (n <= 0) Error("N must be a positive integer");
    printf("The sum of the first %d odd integers is %ld\n",
           n, SumOfOdds(n));
    return 0;
}

/*
 * Function: SumOfOdds
 * Usage: sum = SumOfOdds(n);
 * --------------------------
 * Returns the sum of the first n odd integers.  The i-th odd
 * integer (counting from 1) is 2 * i - 1.  The result is n squared,
 * so it fits in a 32-bit long as long as n is at most 46340.
 */

static long SumOfOdds(int n)
{
    int i;
    long sum;

    sum = 0;
    for (i = 1; i <= n; i++) {
        sum += 2L * i - 1;
    }
    return (sum);
}
