/*
 * File: ex07.c
 * ------------
 * Chapter 4, programming exercise 7.
 * This program tests DigitalRoot, which reduces a nonnegative
 * integer to a single digit by summing its digits again and
 * again.  Neither DigitalRoot nor its helper DigitSum contains
 * a loop.
 */

#include <stdio.h>
#include "genlib.h"
#include "simpio.h"

/* Private function prototypes */

static int DigitalRoot(int n);
static int DigitSum(int n);

/* Main program */

int main(void)
{
    int n;

    printf("This program computes the digital root of an integer.\n");
    printf("Enter a nonnegative integer: ");
    n = GetInteger();
    if (n < 0) Error("The number must not be negative");
    printf("DigitalRoot(%d) = %d\n", n, DigitalRoot(n));
    return 0;
}

/*
 * Function: DigitalRoot
 * Usage: root = DigitalRoot(n);
 * -----------------------------
 * Returns the digital root of the nonnegative integer n.  A
 * one-digit number is its own digital root.  For any other
 * number, the digital root is the digital root of its digit sum;
 * the digit sum of a number with two or more digits is always
 * smaller than the number, so the recursion terminates.
 */

static int DigitalRoot(int n)
{
    if (n < 10) {
        return (n);
    } else {
        return (DigitalRoot(DigitSum(n)));
    }
}

/*
 * Function: DigitSum
 * Usage: sum = DigitSum(n);
 * -------------------------
 * Returns the sum of the decimal digits of the nonnegative
 * integer n (same function as in exercise 6).
 */

static int DigitSum(int n)
{
    if (n < 10) {
        return (n);
    } else {
        return (DigitSum(n / 10) + n % 10);
    }
}
