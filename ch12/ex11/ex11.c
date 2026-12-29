/*
 * File: ex11.c
 * ------------
 * Chapter 12, programming exercise 11.
 * Test program for the version of the bigint package that stores
 * three digits per cell (bigint.c in this folder).  The program
 * reads pairs of nonnegative integers of any length and displays
 * their sum and their product; a blank line in place of the first
 * number ends the input.  It then prints the factorials from 0 to
 * 30, which exercise NewBigInt and repeated multiplication.
 */

#include <stdio.h>
#include "genlib.h"
#include "simpio.h"
#include "strlib.h"
#include "bigint.h"

/* Constants */

#define LowerLimit  0
#define UpperLimit 30

/* Private function prototypes */

static bigIntADT BigFact(int n);

/* Main program */

int main(void)
{
    string line;
    bigIntADT n1, n2;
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
    for (i = LowerLimit; i <= UpperLimit; i++) {
        printf("%2d! = %s\n", i, BigIntToString(BigFact(i)));
    }
    return (0);
}

/*
 * Function: BigFact
 * Usage: b = BigFact(n);
 * ----------------------
 * Returns the factorial of n as a bigIntADT.
 */

static bigIntADT BigFact(int n)
{
    if (n == 0) return (NewBigInt(1));
    return (MultiplyBigInt(NewBigInt(n), BigFact(n - 1)));
}
