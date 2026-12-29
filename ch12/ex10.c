/*
 * File: ex10.c
 * ------------
 * Chapter 12, programming exercise 10.
 * This file defines the function BigIntWithCommas, which converts
 * a bigIntADT into a string in which commas separate the digits
 * into groups of three.  The test program shows the result for the
 * numbers typed by the user and then for a table of factorials.
 */

#include <stdio.h>
#include "genlib.h"
#include "simpio.h"
#include "strlib.h"
#include "bigint.h"

/* Private function prototypes */

static string BigIntWithCommas(bigIntADT n);
static string InsertCommas(string digits);

/* Main program */

int main(void)
{
    string line;
    bigIntADT fact;
    int i;

    printf("Enter nonnegative integers; a blank line stops the input.\n");
    while (TRUE) {
        printf("Number: ");
        line = GetLine();
        if (StringEqual(line, "")) break;
        printf("%s\n", BigIntWithCommas(StringToBigInt(line)));
    }
    fact = NewBigInt(1);
    for (i = 1; i <= 25; i++) {
        fact = MultiplyBigInt(NewBigInt(i), fact);
        printf("%2d! = %s\n", i, BigIntWithCommas(fact));
    }
    return (0);
}

/*
 * Function: BigIntWithCommas
 * Usage: str = BigIntWithCommas(n);
 * ---------------------------------
 * Returns the decimal representation of n with a comma before each
 * group of three digits, counting from the right.  The function is
 * a client of bigint.h, so it obtains the digits by calling
 * BigIntToString and leaves the punctuation to InsertCommas.
 */

static string BigIntWithCommas(bigIntADT n)
{
    return (InsertCommas(BigIntToString(n)));
}

/*
 * Function: InsertCommas
 * Usage: str = InsertCommas(digits);
 * ----------------------------------
 * Returns a copy of a string of digits with commas inserted every
 * three digits from the right.  A string of at most three digits
 * needs no comma.  A longer one consists of its last three digits
 * preceded by a comma and by everything that comes before them,
 * punctuated in the same way.
 */

static string InsertCommas(string digits)
{
    int len;

    len = StringLength(digits);
    if (len <= 3) return (CopyString(digits));
    return (Concat(InsertCommas(SubString(digits, 0, len - 4)),
                   Concat(",", SubString(digits, len - 3, len - 1))));
}
