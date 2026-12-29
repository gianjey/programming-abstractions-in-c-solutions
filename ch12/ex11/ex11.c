/*
 * File: ex11.c
 * ------------
 * Chapter 12, programming exercise 11.
 * Test program for the version of the bigint package that stores
 * three digits per cell (bigint.c in this folder).  The program
 * reads pairs of nonnegative integers of any length and displays
 * their sum and their product; a blank line in place of the first
 * number ends the input.  It then prints the factorials from 0 to
 * 30, each obtained from the previous one, which exercise NewBigInt
 * and repeated multiplication.
 */

#include <stdio.h>
#include "genlib.h"
#include "simpio.h"
#include "strlib.h"
#include "bigint.h"

/*
 * Constant: LastFactorial
 * -----------------------
 * The table of factorials goes from 0! to LastFactorial!.
 */

#define LastFactorial 30

/* Main program */

int main(void)
{
    string line;
    bigIntADT n1, n2, fact;
    int i;

    while (TRUE) {
        printf("n1 (blank line to stop): ");
        line = GetLine();
        if (StringEqual(line, "")) break;
        n1 = StringToBigInt(line);
        printf("n2: ");
        n2 = StringToBigInt(GetLine());
        printf("n1      = %s\n", BigIntToString(n1));
        printf("n2      = %s\n", BigIntToString(n2));
        printf("n1 + n2 = %s\n", BigIntToString(AddBigInt(n1, n2)));
        printf("n1 * n2 = %s\n", BigIntToString(MultiplyBigInt(n1, n2)));
    }
    fact = NewBigInt(1);
    for (i = 0; i <= LastFactorial; i++) {
        if (i > 0) fact = MultiplyBigInt(NewBigInt(i), fact);
        printf("%2d! = %s\n", i, BigIntToString(fact));
    }
    return (0);
}
