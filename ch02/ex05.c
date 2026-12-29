/*
 * File: ex05.c
 * ------------
 * Chapter 2, programming exercise 5.
 * Uses the sieve of Eratosthenes to list the prime numbers between
 * 2 and 1000.
 */

#include <stdio.h>
#include "genlib.h"

/* Constants */

#define UpperLimit     1000
#define NumbersPerLine   10

/* Private function prototypes */

static void InitSieve(bool crossedOut[], int limit);
static void RunSieve(bool crossedOut[], int limit);
static void ListPrimes(bool crossedOut[], int limit);

/* Main program */

int main(void)
{
    static bool crossedOut[UpperLimit + 1];

    InitSieve(crossedOut, UpperLimit);
    RunSieve(crossedOut, UpperLimit);
    printf("The primes between 2 and %d:\n", UpperLimit);
    ListPrimes(crossedOut, UpperLimit);
    return 0;
}

/*
 * Function: InitSieve
 * Usage: InitSieve(crossedOut, limit);
 * ------------------------------------
 * Writes down the list of candidates: the element at index i stands
 * for the integer i, and initially no number from 2 to limit is
 * crossed out.  The numbers 0 and 1 are not part of the list, so
 * they are marked as crossed out from the start.  The array needs
 * an allocated size of at least limit + 1.
 */

static void InitSieve(bool crossedOut[], int limit)
{
    int i;

    for (i = 0; i <= limit; i++) {
        crossedOut[i] = (i < 2);
    }
}

/*
 * Function: RunSieve
 * Usage: RunSieve(crossedOut, limit);
 * -----------------------------------
 * Applies the algorithm.  The loop moves through the list; every
 * number it finds that has not been crossed out is a prime (this is
 * the "circling" step), and all its further multiples are crossed
 * out.  When the loop ends, the numbers that are not crossed out
 * are exactly the primes.
 */

static void RunSieve(bool crossedOut[], int limit)
{
    int i, multiple;

    for (i = 2; i <= limit; i++) {
        if (!crossedOut[i]) {
            for (multiple = 2 * i; multiple <= limit; multiple += i) {
                crossedOut[multiple] = TRUE;
            }
        }
    }
}

/*
 * Function: ListPrimes
 * Usage: ListPrimes(crossedOut, limit);
 * -------------------------------------
 * Displays the numbers that survived the sieve, NumbersPerLine to a
 * line, followed by their count.
 */

static void ListPrimes(bool crossedOut[], int limit)
{
    int i, count;

    count = 0;
    for (i = 2; i <= limit; i++) {
        if (!crossedOut[i]) {
            printf("%5d", i);
            count++;
            if (count % NumbersPerLine == 0) printf("\n");
        }
    }
    if (count % NumbersPerLine != 0) printf("\n");
    printf("There are %d primes.\n", count);
}
