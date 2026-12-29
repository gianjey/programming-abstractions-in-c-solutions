/*
 * File: ex02.c
 * ------------
 * Chapter 7, programming exercise 2.
 * This program implements SortIntegerArray using the insertion
 * sort algorithm.  The main program first traces the algorithm on
 * the eight-element array used as the sorting example in the
 * chapter, showing the array after each cycle, and then checks the
 * function against a large number of random arrays.  The informal
 * argument that the worst case is O(N^2) is in ex02.md.
 */

#include <stdio.h>
#include "genlib.h"
#include "random.h"

/* Constants */

#define NTrials     1000
#define MaxTestSize 200

/* Private variables */

static bool tracing = FALSE;    /* Display the array after each cycle */

/* Function prototypes */

void SortIntegerArray(int array[], int n);
static void DisplayArray(int array[], int n);
static bool IsSorted(int array[], int n);
static void RunRandomTests(void);

/* Main program */

int main(void)
{
    int sample[] = { 56, 25, 37, 58, 95, 19, 73, 30 };
    int n;

    n = sizeof sample / sizeof sample[0];
    printf("Original array:\n");
    DisplayArray(sample, n);
    printf("Array after each cycle of insertion sort:\n");
    tracing = TRUE;
    SortIntegerArray(sample, n);
    tracing = FALSE;
    RunRandomTests();
    return (0);
}

/*
 * Function: SortIntegerArray
 * Usage: SortIntegerArray(array, n);
 * ----------------------------------
 * This function sorts the first n elements of array into
 * increasing numerical order using the insertion sort algorithm.
 * At the beginning of cycle i, the elements in positions 0 to
 * i - 1 are already in order with respect to each other.  The
 * function picks up the value in position i, moves each larger
 * element in the sorted part one position to the right, and then
 * drops the value into the hole that opens up.
 */

void SortIntegerArray(int array[], int n)
{
    int i, pos, value;

    for (i = 0; i < n; i++) {
        value = array[i];
        pos = i;
        while (pos > 0 && array[pos - 1] > value) {
            array[pos] = array[pos - 1];
            pos--;
        }
        array[pos] = value;
        if (tracing) DisplayArray(array, n);
    }
}

/*
 * Function: DisplayArray
 * Usage: DisplayArray(array, n);
 * ------------------------------
 * This function displays the first n elements of array on a
 * single line.
 */

static void DisplayArray(int array[], int n)
{
    int i;

    for (i = 0; i < n; i++) {
        printf(" %3d", array[i]);
    }
    printf("\n");
}

/*
 * Function: IsSorted
 * Usage: if (IsSorted(array, n)) . . .
 * ------------------------------------
 * This function returns TRUE if the first n elements of array
 * are in nondecreasing order.
 */

static bool IsSorted(int array[], int n)
{
    int i;

    for (i = 1; i < n; i++) {
        if (array[i - 1] > array[i]) return (FALSE);
    }
    return (TRUE);
}

/*
 * Function: RunRandomTests
 * Usage: RunRandomTests();
 * ------------------------
 * This function sorts NTrials random arrays of random sizes and
 * checks that each result is in order and has the same sum as the
 * original data.
 */

static void RunRandomTests(void)
{
    int array[MaxTestSize];
    int trial, i, n, failures;
    long before, after;

    Randomize();
    failures = 0;
    for (trial = 0; trial < NTrials; trial++) {
        n = RandomInteger(0, MaxTestSize);
        before = after = 0;
        for (i = 0; i < n; i++) {
            array[i] = RandomInteger(0, 999);
            before += array[i];
        }
        SortIntegerArray(array, n);
        for (i = 0; i < n; i++) {
            after += array[i];
        }
        if (!IsSorted(array, n) || before != after) failures++;
    }
    printf("Random tests: %d arrays sorted, %d failures.\n",
           NTrials, failures);
}
