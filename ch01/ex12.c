/*
 * File: ex12.c
 * ------------
 * Chapter 1, exercise 12.
 * This program reads integers from the user and writes each one
 * out in English words, as on a check (1729 becomes "one thousand
 * seven hundred twenty-nine").  It stops at the first negative
 * number.  Values above 999,999 are rejected with a message.  The
 * output is produced with printf only; no strings are built.
 */

#include <stdio.h>
#include "genlib.h"
#include "simpio.h"

/*
 * Constant: MaxNumber
 * -------------------
 * Largest value the program can write out.
 */

#define MaxNumber 999999

/* Private function prototypes */

static void PrintNumber(int n);
static void PrintThreeDigits(int n);
static void PrintTwoDigits(int n);
static void PrintTeen(int n);
static void PrintTens(int t);
static void PrintOneDigit(int d);

/* Main program */

int main(void)
{
    int n;

    printf("Enter numbers in their decimal form.\n");
    printf("To stop, enter a negative value.\n");
    while (TRUE) {
        printf("Number: ");
        n = GetInteger();
        if (n < 0) break;
        if (n > MaxNumber) {
            printf("That number is too large; the limit is %d.\n",
                   MaxNumber);
        } else {
            PrintNumber(n);
            printf("\n");
        }
    }
    return 0;
}

/*
 * Function: PrintNumber
 * Usage: PrintNumber(n);
 * ----------------------
 * Displays n, which must be between 0 and MaxNumber, in words.
 * The number is split into the count of thousands and the last
 * three digits; both parts are written by PrintThreeDigits.  Zero
 * is a special case because it is the only number in which the
 * word "zero" appears.
 */

static void PrintNumber(int n)
{
    int thousands, rest;

    if (n < 0 || n > MaxNumber) Error("PrintNumber: %d is out of range", n);
    if (n == 0) {
        PrintOneDigit(0);
        return;
    }
    thousands = n / 1000;
    rest = n % 1000;
    if (thousands > 0) {
        PrintThreeDigits(thousands);
        printf(" thousand");
        if (rest > 0) printf(" ");
    }
    if (rest > 0) PrintThreeDigits(rest);
}

/*
 * Function: PrintThreeDigits
 * Usage: PrintThreeDigits(n);
 * ---------------------------
 * Displays in words a number between 1 and 999: the hundreds
 * digit, if any, followed by the two-digit remainder, if any.
 */

static void PrintThreeDigits(int n)
{
    int hundreds, rest;

    if (n < 1 || n > 999) {
        Error("PrintThreeDigits: %d is not between 1 and 999", n);
    }
    hundreds = n / 100;
    rest = n % 100;
    if (hundreds > 0) {
        PrintOneDigit(hundreds);
        printf(" hundred");
        if (rest > 0) printf(" ");
    }
    if (rest > 0) PrintTwoDigits(rest);
}

/*
 * Function: PrintTwoDigits
 * Usage: PrintTwoDigits(n);
 * -------------------------
 * Displays in words a number between 1 and 99.  The numbers from
 * 10 to 19 have names of their own; the others consist of a tens
 * word and a units word joined by a hyphen.
 */

static void PrintTwoDigits(int n)
{
    if (n < 1 || n > 99) {
        Error("PrintTwoDigits: %d is not between 1 and 99", n);
    }
    if (n < 10) {
        PrintOneDigit(n);
    } else if (n < 20) {
        PrintTeen(n);
    } else {
        PrintTens(n / 10);
        if (n % 10 != 0) {
            printf("-");
            PrintOneDigit(n % 10);
        }
    }
}

/*
 * Function: PrintTeen
 * Usage: PrintTeen(n);
 * --------------------
 * Displays the name of a number between 10 and 19.  The names are
 * kept in a table indexed by the last digit of the number.
 */

static void PrintTeen(int n)
{
    static const char *const teenNames[] = {
        "ten", "eleven", "twelve", "thirteen", "fourteen",
        "fifteen", "sixteen", "seventeen", "eighteen", "nineteen"
    };

    if (n < 10 || n > 19) Error("PrintTeen: %d is not between 10 and 19", n);
    printf("%s", teenNames[n - 10]);
}

/*
 * Function: PrintTens
 * Usage: PrintTens(t);
 * --------------------
 * Displays the name of the multiple of ten whose tens digit is t,
 * where t is between 2 and 9 (2 gives "twenty").
 */

static void PrintTens(int t)
{
    static const char *const tensNames[] = {
        "twenty", "thirty", "forty", "fifty",
        "sixty", "seventy", "eighty", "ninety"
    };

    if (t < 2 || t > 9) Error("PrintTens: %d is not between 2 and 9", t);
    printf("%s", tensNames[t - 2]);
}

/*
 * Function: PrintOneDigit
 * Usage: PrintOneDigit(d);
 * ------------------------
 * Displays the name of the digit d.  The statement of the exercise
 * names this procedure and sketches it as a switch statement with
 * one clause per digit; here the ten names are stored in a table
 * instead, like those of PrintTeen and PrintTens, so that the three
 * procedures differ only in their data.
 */

static void PrintOneDigit(int d)
{
    static const char *const digitNames[] = {
        "zero", "one", "two", "three", "four",
        "five", "six", "seven", "eight", "nine"
    };

    if (d < 0 || d > 9) Error("PrintOneDigit: %d is not a single digit", d);
    printf("%s", digitNames[d]);
}
