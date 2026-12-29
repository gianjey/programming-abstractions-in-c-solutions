/*
 * File: ex08.c
 * ------------
 * Chapter 5, exercise 8.  This program defines the recursive
 * function GenerateGrayCode(nBits), which displays the Gray code
 * for the given number of bits: a sequence of all the bit patterns
 * in which consecutive patterns differ in exactly one bit.
 */

#include <stdio.h>
#include "genlib.h"
#include "simpio.h"
#include "strlib.h"

/* Private function prototypes */

static void GenerateGrayCode(int nBits);
static void RecursiveGrayCode(string prefix, int nBits, bool reversed);

/* Main program */

int main(void)
{
    int nBits;

    printf("This program generates the Gray code.\n");
    printf("Enter number of bits: ");
    nBits = GetInteger();
    if (nBits < 0) Error("The number of bits cannot be negative");
    GenerateGrayCode(nBits);
    return (0);
}

/*
 * Function: GenerateGrayCode
 * Usage: GenerateGrayCode(nBits);
 * -------------------------------
 * This function displays, one per line, the 2^nBits patterns of
 * the Gray code for nBits bits, starting from the pattern that
 * consists only of zeros.
 */

static void GenerateGrayCode(int nBits)
{
    RecursiveGrayCode("", nBits, FALSE);
}

/*
 * Function: RecursiveGrayCode
 * Usage: RecursiveGrayCode(prefix, nBits, reversed);
 * --------------------------------------------------
 * This function displays the Gray code for nBits bits with every
 * pattern preceded by prefix.  If reversed is TRUE, the list is
 * produced from its last pattern to its first.
 *
 * The Gray code for N bits is the code for N - 1 bits with a 0 in
 * front of each pattern, followed by the same code in reverse
 * order with a 1 in front.  Listing that sequence backwards means
 * producing the second half first (the 1 patterns, now in forward
 * order) and then the first half backwards (the 0 patterns).  The
 * reversed flag makes it possible to generate the list in either
 * direction without storing it.
 */

static void RecursiveGrayCode(string prefix, int nBits, bool reversed)
{
    if (nBits == 0) {
        printf("%s\n", prefix);
    } else if (reversed) {
        RecursiveGrayCode(Concat(prefix, "1"), nBits - 1, FALSE);
        RecursiveGrayCode(Concat(prefix, "0"), nBits - 1, TRUE);
    } else {
        RecursiveGrayCode(Concat(prefix, "0"), nBits - 1, FALSE);
        RecursiveGrayCode(Concat(prefix, "1"), nBits - 1, TRUE);
    }
}
