/*
 * File: ex07.c
 * ------------
 * Chapter 1, exercise 7.
 * This program lists the perfect numbers between 1 and 9999.  A
 * number is perfect if it is equal to the sum of its proper
 * divisors.  The test is performed by the predicate function
 * IsPerfect.
 */

#include <stdio.h>
#include "genlib.h"

/*
 * Constants
 * ---------
 * FirstCandidate -- Smallest number examined
 * LastCandidate  -- Largest number examined
 */

#define FirstCandidate 1
#define LastCandidate 9999

/* Private function prototypes */

static bool IsPerfect(int n);

/* Main program */

int main(void)
{
    int i;

    for (i = FirstCandidate; i <= LastCandidate; i++) {
        if (IsPerfect(i)) printf("%d\n", i);
    }
    return 0;
}

/*
 * Function: IsPerfect
 * Usage: if (IsPerfect(n)) . . .
 * ------------------------------
 * Returns TRUE if n is a perfect number, which means that n is
 * the sum of its proper divisors (the divisors less than n).  No
 * proper divisor can exceed n / 2, so the loop stops there.
 * Numbers less than 2 have no positive proper divisors that add
 * up to them and are never perfect.
 */

static bool IsPerfect(int n)
{
    int d, sum;

    if (n < 2) return (FALSE);
    sum = 0;
    for (d = 1; d <= n / 2; d++) {
        if (n % d == 0) sum += d;
    }
    return (sum == n);
}
