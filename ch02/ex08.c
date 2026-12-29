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
static int ReadIntegerList(int array[], int max, int sentinel);
static void DisplayArray(int array[], int n);

/* Main program */

int main(void)
{
    int scores[MaxScores];
    int nScores;

    printf("Enter the scores, one per line.\n");
    printf("Use %d to signal the end of the list.\n", Sentinel);
    nScores = ReadIntegerList(scores, MaxScores, Sentinel);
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
