/*
 * File: ex08.c
 * ------------
 * Chapter 4, programming exercise 8.
 * This program computes the combinations function C(n, k) from
 * the structure of Pascal's Triangle.  The function Combinations
 * uses no loops, no multiplication and no factorials.  The main
 * program asks for a pair of values and then displays the first
 * rows of the triangle as a further check.
 */

#include <stdio.h>
#include "genlib.h"
#include "simpio.h"

/*
 * Constant: NRows
 * ---------------
 * Number of rows of Pascal's Triangle displayed by the test.
 */

#define NRows 10

/* Private function prototypes */

static int Combinations(int n, int k);
static void DisplayPascalTriangle(int nRows);

/* Main program */

int main(void)
{
    int n, k;

    printf("This program computes C(n, k).\n");
    printf("Enter n: ");
    n = GetInteger();
    printf("Enter k: ");
    k = GetInteger();
    if (n < 0 || k < 0 || k > n) Error("Values must satisfy 0 <= k <= n");
    printf("C(%d, %d) = %d\n\n", n, k, Combinations(n, k));
    DisplayPascalTriangle(NRows);
    return 0;
}

/*
 * Function: Combinations
 * Usage: ways = Combinations(n, k);
 * ---------------------------------
 * Returns C(n, k), the entry in row n and position k of Pascal's
 * Triangle, where 0 <= k <= n.  The entries on the left edge
 * (k == 0) and on the right edge (k == n) are 1.  Every other
 * entry is the sum of the two entries above it, which are in row
 * n - 1 at positions k - 1 and k.
 */

static int Combinations(int n, int k)
{
    if (k == 0 || k == n) {
        return (1);
    } else {
        return (Combinations(n - 1, k - 1) + Combinations(n - 1, k));
    }
}

/*
 * Function: DisplayPascalTriangle
 * Usage: DisplayPascalTriangle(nRows);
 * ------------------------------------
 * Displays rows 0 to nRows - 1 of Pascal's Triangle, centered.
 * Each entry occupies a field of six characters.
 */

static void DisplayPascalTriangle(int nRows)
{
    int n, k;

    for (n = 0; n < nRows; n++) {
        printf("%*s", 3 * (nRows - 1 - n), "");
        for (k = 0; k <= n; k++) {
            printf("%6d", Combinations(n, k));
        }
        printf("\n");
    }
}
