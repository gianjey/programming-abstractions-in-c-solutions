/*
 * File: ex03.c
 * ------------
 * Chapter 15, exercise 3.
 * This file implements PrimeSet(max), which returns the set of
 * the prime numbers from 2 to max.  The function decides whether
 * a number is prime by looking for a divisor among the primes
 * already in the set it is building.  The test program asks for
 * the limit and displays the set.
 *
 * The set and iterator packages in setlib/ follow the interfaces
 * of the book (set.h, iterator.h).
 */

#include <stdio.h>
#include "genlib.h"
#include "simpio.h"
#include "set.h"
#include "iterator.h"

/* Private function prototypes */

static setADT PrimeSet(int max);
static bool HasPrimeFactorIn(int n, setADT primes);
static void PrintIntSet(setADT set);

/* Main program */

int main(void)
{
    setADT primes;
    int max;

    printf("This program lists the prime numbers up to a limit.\n");
    printf("Enter the limit: ");
    max = GetInteger();
    primes = PrimeSet(max);
    PrintIntSet(primes);
    printf("\n");
    printf("Number of primes between 2 and %d: %d\n",
           max, NElements(primes));
    FreeSet(primes);
    return (0);
}

/*
 * Function: PrimeSet
 * Usage: primes = PrimeSet(max);
 * ------------------------------
 * This function returns the set of the prime numbers between 2
 * and max, inclusive.  The set is empty if max is less than 2.
 * The candidates are examined in increasing order, so when the
 * function reaches n, the set already holds every prime below
 * n, and in particular every possible prime factor of n.
 */

static setADT PrimeSet(int max)
{
    setADT primes;
    int n;

    primes = NewIntSet();
    for (n = 2; n <= max; n++) {
        if (!HasPrimeFactorIn(n, primes)) AddIntElement(primes, n);
        if (n == max) break;
    }
    return (primes);
}

/*
 * Function: HasPrimeFactorIn
 * Usage: if (HasPrimeFactorIn(n, primes)) . . .
 * ---------------------------------------------
 * This function returns TRUE if n is divisible by one of the
 * elements of the set primes that does not exceed the square
 * root of n.  A composite number always has a prime factor in
 * that range, so the answer FALSE means that n is prime,
 * provided that the set contains all the primes smaller than n.
 * The candidates d are tried in increasing order and only those
 * that belong to the set are used as divisors, so no division
 * is wasted on a composite d.  The loop stops at the first d
 * whose square is larger than n.  (The condition is written
 * with a division because d * d could overflow.)
 */

static bool HasPrimeFactorIn(int n, setADT primes)
{
    int d;

    for (d = 2; d <= n / d; d++) {
        if (IsIntElement(primes, d) && n % d == 0) return (TRUE);
    }
    return (FALSE);
}

/*
 * Function: PrintIntSet
 * Usage: PrintIntSet(set);
 * ------------------------
 * This function displays an integer set in the usual notation.
 */

static void PrintIntSet(setADT set)
{
    iteratorADT iterator;
    int element, count;

    printf("{");
    count = 0;
    iterator = NewIterator(set);
    while (StepIterator(iterator, &element)) {
        if (count++ > 0) printf(", ");
        printf("%d", element);
    }
    FreeIterator(iterator);
    printf("}");
}
