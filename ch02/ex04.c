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
static int ReadIntegerList(int array[], int max, int sentinel);

/* Main program */

int main(void)
{
    int list[MaxElements];
    int n;

    printf("Enter the elements of the array, one per line.\n");
    printf("Use %d to signal the end of the list.\n", Sentinel);
    n = ReadIntegerList(list, MaxElements, Sentinel);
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
 * Function: ReadIntegerList
 * Usage: n = ReadIntegerList(array, max, sentinel);
 * -------------------------------------------------
 * Stores in array the integers typed by the user, each one asked
 * for with a " ? " prompt, and stops at the first value equal to
 * sentinel, which is not stored.  The result is the number of
 * values stored.  A list longer than max values is an error.
 */

static int ReadIntegerList(int array[], int max, int sentinel)
{
    int count, item;

    for (count = 0; ; count++) {
        printf(" ? ");
        item = GetInteger();
        if (item == sentinel) return (count);
        if (count >= max) {
            Error("The list cannot hold more than %d values", max);
        }
        array[count] = item;
    }
}
