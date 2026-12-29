/*
 * File: ex12.c
 * ------------
 * Chapter 12, programming exercise 12.
 * Test program for the bigint package extended with negative
 * integers and subtraction (bigint.h and bigint.c in this folder).
 * The program reads pairs of integers of any length, with or
 * without a sign, and displays their sum, their two differences
 * and their product.  A blank line in place of the first number
 * ends the input.  The program then shows a few values created
 * with NewBigInt.
 */

#include <stdio.h>
#include <limits.h>
#include "genlib.h"
#include "simpio.h"
#include "strlib.h"
#include "bigint.h"

/* Main program */

int main(void)
{
    string line;
    bigIntADT n1, n2;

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
        printf("n1 - n2 = %s\n", BigIntToString(SubtractBigInt(n1, n2)));
        printf("n2 - n1 = %s\n", BigIntToString(SubtractBigInt(n2, n1)));
        printf("n1 * n2 = %s\n", BigIntToString(MultiplyBigInt(n1, n2)));
    }
    printf("NewBigInt(0)       = %s\n", BigIntToString(NewBigInt(0)));
    printf("NewBigInt(-1729)   = %s\n", BigIntToString(NewBigInt(-1729)));
    printf("NewBigInt(INT_MAX) = %s\n", BigIntToString(NewBigInt(INT_MAX)));
    printf("NewBigInt(INT_MIN) = %s\n", BigIntToString(NewBigInt(INT_MIN)));
    return (0);
}
