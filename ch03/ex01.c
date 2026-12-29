/*
 * File: ex01.c
 * ------------
 * Chapter 3, programming exercise 1.
 * This program generates a series of random real numbers between
 * 0 and 1 and reports their average.  With a good generator the
 * average approaches 0.5 as the number of trials grows.
 */

#include <stdio.h>
#include "genlib.h"
#include "simpio.h"
#include "random.h"

/* Private function prototypes */

static double AverageOfRandomReals(int nTrials);

/* Main program */

int main(void)
{
    int nTrials;

    Randomize();
    printf("This program averages a series of random numbers\n");
    printf("between 0 and 1.\n");
    printf("How many trials: ");
    nTrials = GetInteger();
    if (nTrials <= 0) Error("The number of trials must be positive");
    printf("The average value after %d trials is %g\n",
           nTrials, AverageOfRandomReals(nTrials));
    return 0;
}

/*
 * Function: AverageOfRandomReals
 * Usage: avg = AverageOfRandomReals(nTrials);
 * -------------------------------------------
 * Generates nTrials random real numbers in the range [0, 1) and
 * returns their arithmetic mean.
 */

static double AverageOfRandomReals(int nTrials)
{
    double total;
    int i;

    total = 0;
    for (i = 0; i < nTrials; i++) {
        total += RandomReal(0, 1);
    }
    return (total / nTrials);
}
