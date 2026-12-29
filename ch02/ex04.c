/*
 * File: ex04.c
 * ------------
 * Chapter 2, programming exercise 4.
 * Implements the predicate IsSorted(array, n), which tells whether
 * an integer array is in nondecreasing order.  The test program
 * reads a list of integers and reports the answer.
 */

#include <stdio.h>
#include "genlib.h"
#include "simpio.h"

/* Constants */

#define MaxElements 100
#define Sentinel     -1

/* Private function prototypes */

static bool IsSorted(int array[], int n);
static int GetIntegerArray(int array[], int max, int sentinel);

/* Main program */

int main(void)
{
    int list[MaxElements];
    int n;

    printf("Enter the elements of the array, one per line.\n");
    printf("Use %d to signal the end of the list.\n", Sentinel);
    n = GetIntegerArray(list, MaxElements, Sentinel);
    if (IsSorted(list, n)) {
        printf("The array is sorted.\n");
    } else {
        printf("The array is not sorted.\n");
    }
    return 0;
}

/*
 * Function: IsSorted
 * Usage: if (IsSorted(array, n)) . . .
 * ------------------------------------
 * Returns TRUE if the first n elements of the array are in
 * nondecreasing order, which means that no element is smaller than
 * the one before it.  Arrays with fewer than two elements are
 * always sorted.
 */

static bool IsSorted(int array[], int n)
{
    int i;

    for (i = 1; i < n; i++) {
        if (array[i] < array[i - 1]) return (FALSE);
    }
    return (TRUE);
}

/*
 * Function: GetIntegerArray
 * Usage: n = GetIntegerArray(array, max, sentinel);
 * -------------------------------------------------
 * Reads integers into the array until the sentinel appears and
 * returns the number of values stored.  It is an error to enter
 * more than max values.
 */

static int GetIntegerArray(int array[], int max, int sentinel)
{
    int n, value;

    n = 0;
    while (TRUE) {
        printf(" ? ");
        value = GetInteger();
        if (value == sentinel) break;
        if (n == max) Error("Too many input items for array");
        array[n++] = value;
    }
    return (n);
}
