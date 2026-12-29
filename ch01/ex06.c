/*
 * File: ex06.c
 * ------------
 * Chapter 1, exercise 6.
 * This program reads a positive integer and displays the number
 * whose digits are the same but in the reverse order.  It is
 * modeled on the DigitSum function of the chapter: the digits are
 * taken off the right end of the number one at a time with the
 * % and / operators.  The type long is used so that nine-digit
 * values can be handled.
 */

#include <stdio.h>
#include "genlib.h"
#include "simpio.h"

/* Private function prototypes */

static long ReverseDigits(long n);

/* Main program */

int main(void)
{
    long n;

    printf("This program reverses the digits in an integer.\n");
    printf("Enter a positive integer: ");
    n = GetLong();
    if (n <= 0) Error("The number must be positive");
    printf("The reversed number is %ld\n", ReverseDigits(n));
    return 0;
}

/*
 * Function: ReverseDigits
 * Usage: r = ReverseDigits(n);
 * ----------------------------
 * Returns the number formed by the digits of n in reverse order.
 * On each cycle the last digit of n is appended to the right of
 * the result and then removed from n.  Trailing zeros of n vanish
 * (120 becomes 21).  The reversal of a ten-digit number may not
 * fit in a 32-bit long (for example 1999999999).
 */

static long ReverseDigits(long n)
{
    long result;

    result = 0;
    while (n > 0) {
        result = result * 10 + n % 10;
        n /= 10;
    }
    return (result);
}
