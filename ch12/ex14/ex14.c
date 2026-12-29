/*
 * File: ex14.c
 * ------------
 * Chapter 12, programming exercise 14.
 * Test program for the function DivideBigInt, which is exported by
 * the bigint package in this folder (the signed package of
 * exercises 12 and 13 plus the division).  The program reads pairs
 * of integers of any length, with or without a sign, and displays
 * their quotient, the remainder computed as n1 - (n1 / n2) * n2,
 * and the results of the other operations.  A blank line in place
 * of the first number ends the input.
 */

#include <stdio.h>
#include "genlib.h"
#include "simpio.h"
#include "strlib.h"
#include "bigint.h"

/* Main program */

int main(void)
{
    string line;
    bigIntADT n1, n2;
    bigIntADT quotient;

    while (TRUE) {
        printf("n1 (blank line to stop): ");
        line = GetLine();
        if (StringEqual(line, "")) break;
        n1 = StringToBigInt(line);
        printf("n2: ");
        n2 = StringToBigInt(GetLine());
        printf("n1      = %s\n", BigIntToString(n1));
        printf("n2      = %s\n", BigIntToString(n2));
        printf("CompareBigInt(n1, n2) = %d\n", CompareBigInt(n1, n2));
        printf("CompareBigInt(n2, n1) = %d\n", CompareBigInt(n2, n1));
        printf("CompareBigInt(n1, n1) = %d\n", CompareBigInt(n1, n1));
        printf("n1 + n2 = %s\n", BigIntToString(AddBigInt(n1, n2)));
        printf("n1 - n2 = %s\n", BigIntToString(SubtractBigInt(n1, n2)));
        printf("n2 - n1 = %s\n", BigIntToString(SubtractBigInt(n2, n1)));
        printf("n1 * n2 = %s\n", BigIntToString(MultiplyBigInt(n1, n2)));
        if (CompareBigInt(n2, NewBigInt(0)) == 0) {
            printf("n1 / n2 is not defined\n");
        } else {
            quotient = DivideBigInt(n1, n2);
            printf("n1 / n2 = %s\n", BigIntToString(quotient));
            printf("n1 %% n2 = %s\n",
                   BigIntToString(SubtractBigInt(n1,
                                      MultiplyBigInt(quotient, n2))));
        }
    }
    return (0);
}
