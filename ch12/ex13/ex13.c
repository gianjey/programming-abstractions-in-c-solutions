/*
 * File: ex13.c
 * ------------
 * Chapter 12, programming exercise 13.
 * Test program for the function CompareBigInt, which is exported
 * by the bigint package in this folder (the signed package of
 * exercise 12 plus the comparison).  The program reads pairs of
 * integers of any length, with or without a sign, and displays the
 * result of comparing them in both directions and each with itself,
 * followed by their sum, difference and product.  A blank line in
 * place of the first number ends the input.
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
    }
    return (0);
}
