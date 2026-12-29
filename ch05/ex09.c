/*
 * File: ex09.c
 * ------------
 * Chapter 5, exercise 9.  This program defines the function
 * NumberOfPartitions, which counts the subsets of a set of
 * integers whose elements add up to a target value.  The main
 * program reads a set and then answers queries for as many
 * targets as the user wants to try.
 */

#include <stdio.h>
#include "genlib.h"
#include "simpio.h"
#include "strlib.h"

/* Private function prototypes */

static int NumberOfPartitions(int array[], int length, int target);

/* Main program */

int main(void)
{
    int *set;
    int i, n;
    string line;

    printf("This program counts the subsets that add up to a target.\n");
    printf("Enter number of elements: ");
    n = GetInteger();
    if (n < 0) Error("The number of elements cannot be negative");
    set = NewArray(n + 1, int);
    for (i = 0; i < n; i++) {
        printf("Element %d: ", i + 1);
        set[i] = GetInteger();
    }
    while (TRUE) {
        printf("Enter target (blank line to stop): ");
        line = GetLine();
        if (StringLength(line) == 0) break;
        printf("Number of partitions: %d\n",
               NumberOfPartitions(set, n, StringToInteger(line)));
    }
    return (0);
}

/*
 * Function: NumberOfPartitions
 * Usage: count = NumberOfPartitions(array, length, target);
 * ---------------------------------------------------------
 * This function returns the number of ways of selecting elements
 * from the first length entries of array so that the selected
 * values add up to target.  When no elements are left, the only
 * selection is the empty one, which works precisely when the
 * target is zero.  Otherwise the selections split into those that
 * use the first element, which must make up target minus that
 * element from the others, and those that do not use it, which
 * must make up the whole target from the others.
 */

static int NumberOfPartitions(int array[], int length, int target)
{
    if (length == 0) {
        return ((target == 0) ? 1 : 0);
    } else {
        return (NumberOfPartitions(array + 1, length - 1,
                                   target - array[0])
                + NumberOfPartitions(array + 1, length - 1, target));
    }
}
