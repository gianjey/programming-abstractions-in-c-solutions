/*
 * File: ex08.c
 * ------------
 * Chapter 1, exercise 8.
 * This program reads an integer greater than 1 and displays its
 * prime factorization, with the factors in increasing order and
 * separated by asterisks.
 */

#include <stdio.h>
#include "genlib.h"
#include "simpio.h"

/* Private function prototypes */

static void PrintFactorization(int n);

/* Main program */

int main(void)
{
    int n;

    printf("Enter number to be factored: ");
    n = GetInteger();
    if (n < 2) Error("The number must be greater than 1");
    PrintFactorization(n);
    return 0;
}

/*
 * Function: PrintFactorization
 * Usage: PrintFactorization(n);
 * -----------------------------
 * Displays the prime factors of n on one line.  The function tries
 * the candidate divisors 2, 3, 4, ... in order and divides each one
 * out of n as many times as possible.  A composite candidate can
 * never divide what is left of n, because its own prime factors
 * have already been removed, so every divisor found is prime.  When
 * the square of the candidate exceeds the remaining value, that
 * value is itself prime (or 1) and the search can stop.
 */

static void PrintFactorization(int n)
{
    int d;
    bool first;

    first = TRUE;
    d = 2;
    while (d <= n / d) {
        if (n % d == 0) {
            if (!first) printf(" * ");
            printf("%d", d);
            first = FALSE;
            n /= d;
        } else {
            d++;
        }
    }
    if (n > 1) {
        if (!first) printf(" * ");
        printf("%d", n);
    }
    printf("\n");
}
