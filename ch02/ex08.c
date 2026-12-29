/*
 * File: ex08.c
 * ------------
 * Chapter 2, programming exercise 8.
 * Implements RemoveZeroElements(array, n), which deletes the zero
 * elements from an integer array and returns its new effective
 * size.  The test program reads a list of scores, removes the
 * zeros and displays what is left.
 */

#include <stdio.h>
#include "genlib.h"
#include "simpio.h"

/* Constants */

#define MaxScores 100
#define Sentinel   -1

/* Private function prototypes */

static int RemoveZeroElements(int array[], int n);
static int GetIntegerArray(int array[], int max, int sentinel);
static void DisplayArray(int array[], int n);

/* Main program */

int main(void)
{
    int scores[MaxScores];
    int nScores;

    printf("Enter the scores, one per line.\n");
    printf("Use %d to signal the end of the list.\n", Sentinel);
    nScores = GetIntegerArray(scores, MaxScores, Sentinel);
    printf("Before: nScores = %d\n", nScores);
    DisplayArray(scores, nScores);
    nScores = RemoveZeroElements(scores, nScores);
    printf("After:  nScores = %d\n", nScores);
    DisplayArray(scores, nScores);
    return 0;
}

/*
 * Function: RemoveZeroElements
 * Usage: n = RemoveZeroElements(array, n);
 * ----------------------------------------
 * Removes every element whose value is 0 from the first n elements
 * of the array, moving the remaining ones toward the beginning
 * without changing their order, and returns the new effective size.
 * The function keeps two indices: i visits every element, while nz
 * counts the nonzero elements seen so far and is therefore also the
 * position at which the next one must be stored.  Since nz never
 * gets ahead of i, no element is overwritten before it is read.
 */

static int RemoveZeroElements(int array[], int n)
{
    int i, nz;

    nz = 0;
    for (i = 0; i < n; i++) {
        if (array[i] != 0) {
            array[nz++] = array[i];
        }
    }
    return (nz);
}

/*
 * Function: GetIntegerArray
 * Usage: n = GetIntegerArray(array, max, sentinel);
 * -------------------------------------------------
 * Reads integers into the array until the sentinel appears and
 * returns the number of values stored.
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

/*
 * Function: DisplayArray
 * Usage: DisplayArray(array, n);
 * ------------------------------
 * Displays the first n elements of the array on one line.
 */

static void DisplayArray(int array[], int n)
{
    int i;

    for (i = 0; i < n; i++) {
        printf(" %d", array[i]);
    }
    printf("\n");
}
