/*
 * File: ex10.c
 * ------------
 * Chapter 5, exercise 10.  This program defines the recursive
 * predicate IsMeasurable, which decides whether a given amount can
 * be weighed on a two-pan balance with a given set of weights.
 * The main program reads a set of weights and then tests as many
 * target amounts as the user wants to try.
 */

#include <stdio.h>
#include "genlib.h"
#include "simpio.h"
#include "strlib.h"

/* Private function prototypes */

static bool IsMeasurable(int target, int weights[], int nWeights);

/* Main program */

int main(void)
{
    int *weights;
    int i, n, target;
    string line;

    printf("This program tests what a set of weights can measure.\n");
    printf("Enter number of weights: ");
    n = GetInteger();
    if (n < 0) Error("The number of weights cannot be negative");
    weights = NewArray(n + 1, int);
    for (i = 0; i < n; i++) {
        printf("Weight %d: ", i + 1);
        weights[i] = GetInteger();
    }
    while (TRUE) {
        printf("Enter target (blank line to stop): ");
        line = GetLine();
        if (StringLength(line) == 0) break;
        target = StringToInteger(line);
        if (IsMeasurable(target, weights, n)) {
            printf("%d is measurable\n", target);
        } else {
            printf("%d is not measurable\n", target);
        }
    }
    return (0);
}

/*
 * Function: IsMeasurable
 * Usage: if (IsMeasurable(target, weights, nWeights)) . . .
 * ---------------------------------------------------------
 * This function returns TRUE if the amount target can be balanced
 * using some of the first nWeights entries of the array weights.
 * With no weights only an amount of zero balances.  Otherwise the
 * first weight w is used in one of three ways, each of which
 * leaves a smaller problem for the remaining weights:
 *
 *   - on the pan opposite the sample: the rest must measure
 *     target - w;
 *   - on the same pan as the sample: the rest must measure
 *     target + w;
 *   - not at all: the rest must measure target.
 *
 * The target may become negative during the recursion, which
 * simply means that the remaining weights must tip the balance
 * the other way.
 */

static bool IsMeasurable(int target, int weights[], int nWeights)
{
    if (nWeights == 0) {
        return (target == 0);
    } else {
        return (IsMeasurable(target - weights[0], weights + 1, nWeights - 1)
                || IsMeasurable(target + weights[0], weights + 1,
                                nWeights - 1)
                || IsMeasurable(target, weights + 1, nWeights - 1));
    }
}
