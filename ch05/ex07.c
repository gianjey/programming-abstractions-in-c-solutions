/*
 * File: ex07.c
 * ------------
 * Chapter 5, exercise 7.  This program defines the recursive
 * function GenerateBinaryCode(nBits), which displays in counting
 * order the bit patterns of all the integers that fit in the given
 * number of bits.
 */

#include <stdio.h>
#include "genlib.h"
#include "simpio.h"
#include "strlib.h"

/* Private function prototypes */

static void GenerateBinaryCode(int nBits);
static void RecursiveBinaryCode(string prefix, int nBits);

/* Main program */

int main(void)
{
    int nBits;

    printf("This program generates the binary code.\n");
    printf("Enter number of bits: ");
    nBits = GetInteger();
    if (nBits < 0) Error("The number of bits cannot be negative");
    GenerateBinaryCode(nBits);
    return (0);
}

/*
 * Function: GenerateBinaryCode
 * Usage: GenerateBinaryCode(nBits);
 * ---------------------------------
 * This function displays, one per line and in increasing numeric
 * order, the 2^nBits patterns of nBits binary digits.
 */

static void GenerateBinaryCode(int nBits)
{
    RecursiveBinaryCode("", nBits);
}

/*
 * Function: RecursiveBinaryCode
 * Usage: RecursiveBinaryCode(prefix, nBits);
 * ------------------------------------------
 * This function displays all the patterns that begin with the
 * bits in prefix and continue with nBits more bits.  The patterns
 * whose next bit is 0 all come before those whose next bit is 1,
 * which gives the two recursive calls.
 */

static void RecursiveBinaryCode(string prefix, int nBits)
{
    if (nBits == 0) {
        printf("%s\n", prefix);
    } else {
        RecursiveBinaryCode(Concat(prefix, "0"), nBits - 1);
        RecursiveBinaryCode(Concat(prefix, "1"), nBits - 1);
    }
}
