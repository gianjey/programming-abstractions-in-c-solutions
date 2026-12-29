/*
 * File: ex10.c
 * ------------
 * Chapter 4, programming exercise 10.
 * This program contains a recursive implementation of
 * IntegerToString, which converts an integer into the string of
 * its decimal digits.  It uses only Concat and CharToString from
 * strlib.h: no sprintf and no loops.
 *
 * Note on the name: the book library linked with this program
 * already exports IntegerToString, and C does not allow two
 * external functions with the same name in one program.  The
 * function is therefore called RecIntegerToString here; to put
 * it in the library, rename it and replace the one in strlib.c.
 * The main program uses the library version only to check the
 * results.
 */

#include <stdio.h>
#include <limits.h>
#include "genlib.h"
#include "simpio.h"
#include "strlib.h"

/* Function prototypes */

string RecIntegerToString(int n);
static void Check(int n);

/* Main program */

int main(void)
{
    int n;

    printf("This program converts integers to strings.\n");
    Check(0);
    Check(7);
    Check(1729);
    Check(-42);
    Check(1000000);
    Check(INT_MAX);
    Check(INT_MIN);
    printf("Enter an integer: ");
    n = GetInteger();
    printf("RecIntegerToString(%d) = \"%s\"\n", n, RecIntegerToString(n));
    return 0;
}

/*
 * Function: RecIntegerToString
 * Usage: s = RecIntegerToString(n);
 * ---------------------------------
 * Converts the integer n into a string of decimal digits, with a
 * leading minus sign if n is negative.  The integer is split, as
 * in exercise 6, into its last digit (n % 10) and the number made
 * of the leading digits (n / 10): the result is the string for
 * the leading digits followed by the character for the last one.
 * The simple case is a number with a single digit.
 *
 * Negative numbers are not negated, because -n does not exist for
 * the most negative integer.  The function relies instead on the
 * fact that in C (since C99) division truncates toward zero, so
 * that for a negative n the quotient n / 10 keeps the sign and
 * n % 10 is the last digit with a minus sign (or zero).  The
 * minus sign is produced by the simple case, when the recursion
 * reaches the leading digit.
 */

string RecIntegerToString(int n)
{
    if (n >= 0) {
        if (n < 10) return (CharToString('0' + n));
        return (Concat(RecIntegerToString(n / 10),
                       CharToString('0' + n % 10)));
    } else {
        if (n > -10) return (Concat("-", CharToString('0' - n)));
        return (Concat(RecIntegerToString(n / 10),
                       CharToString('0' - n % 10)));
    }
}

/*
 * Function: Check
 * Usage: Check(n);
 * ----------------
 * Displays the string produced for n and reports whether it is
 * equal to the one returned by the library function.
 */

static void Check(int n)
{
    string str;

    str = RecIntegerToString(n);
    printf("%-12s %s\n", str,
           StringEqual(str, IntegerToString(n)) ? "ok" : "WRONG");
}
