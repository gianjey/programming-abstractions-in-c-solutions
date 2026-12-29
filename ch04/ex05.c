/*
 * File: ex05.c
 * ------------
 * Chapter 4, programming exercise 5.
 * This program displays a table of the number of function calls
 * needed to compute Fib(n) with the two recursive strategies of
 * the chapter: the direct use of the recurrence relation
 * (Fib1) and the wrapper around AdditiveSequence (Fib2).
 */

#include <stdio.h>
#include "genlib.h"

/*
 * Constants
 * ---------
 * MinIndex -- First value of n in the table
 * MaxIndex -- Last value of n in the table
 */

#define MinIndex  0
#define MaxIndex 15

/* Private function prototypes */

static int CountFib1(int n);
static int CountFib2(int n);
static int CountAdditiveSequence(int n);

/* Main program */

int main(void)
{
    int n;

    printf("This program compares the performance of two\n");
    printf("algorithms to compute the Fibonacci sequence.\n\n");
    printf("Number of calls:\n");
    printf("  N      Fib1   Fib2\n");
    printf(" --      ----   ----\n");
    for (n = MinIndex; n <= MaxIndex; n++) {
        printf(" %2d   %7d  %5d\n", n, CountFib1(n), CountFib2(n));
    }
    return 0;
}

/*
 * Function: CountFib1
 * Usage: calls = CountFib1(n);
 * ----------------------------
 * Returns the number of calls to Fib made when Fib(n) is computed
 * directly from the recurrence relation, i.e. by the function
 *
 *     Fib(n) = n                        if n < 2
 *     Fib(n) = Fib(n - 1) + Fib(n - 2)  otherwise
 *
 * The count has the same recursive structure as the computation:
 * a simple case costs one call; any other case costs one call
 * plus the calls made to evaluate each of the two subproblems.
 */

static int CountFib1(int n)
{
    if (n < 2) {
        return (1);
    } else {
        return (1 + CountFib1(n - 1) + CountFib1(n - 2));
    }
}

/*
 * Function: CountFib2
 * Usage: calls = CountFib2(n);
 * ----------------------------
 * Returns the number of function calls made when Fib(n) is
 * computed as AdditiveSequence(n, 0, 1).  The total is one call
 * to the wrapper function Fib plus the calls to AdditiveSequence,
 * which are counted by the recursive function
 * CountAdditiveSequence.
 */

static int CountFib2(int n)
{
    return (1 + CountAdditiveSequence(n));
}

/*
 * Function: CountAdditiveSequence
 * Usage: calls = CountAdditiveSequence(n);
 * ----------------------------------------
 * Returns the number of calls to AdditiveSequence needed to find
 * term n of an additive sequence.  The values of the first two
 * terms have no effect on the count, so they are not parameters.
 * Terms 0 and 1 are simple cases answered in a single call; every
 * other term costs one call plus those needed for term n - 1 of
 * the sequence that starts one step further along.
 */

static int CountAdditiveSequence(int n)
{
    if (n == 0 || n == 1) {
        return (1);
    } else {
        return (1 + CountAdditiveSequence(n - 1));
    }
}
