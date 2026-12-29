/*
 * File: ex06.c
 * ------------
 * Chapter 7, programming exercise 6.
 * This program compares the linear search and binary search
 * algorithms by counting the number of comparisons each one makes
 * against elements of a sorted integer array while looking for a
 * randomly chosen key.  For each array size in a predefined list,
 * the counts are averaged over NTrials independent trials and
 * displayed as one line of a table.
 *
 * In each trial the key is the value of a randomly chosen element,
 * so the search always succeeds.  Each examination of an array
 * element counts as one comparison (binary search decides between
 * "equal", "smaller" and "larger" by looking at the middle element
 * once).
 */

#include <stdio.h>
#include "genlib.h"
#include "random.h"

/* Constants */

#define NTrials 1000

/* Private variables */

static long nComparisons;   /* Comparisons made against array elements */

/* Function prototypes */

static int LinearSearch(int key, int array[], int n);
static int BinarySearch(int key, int array[], int n);
static int CompareWithElement(int key, int array[], int index);
static void FillSortedArray(int array[], int n);
static void RunExperiment(int n);

/* Main program */

int main(void)
{
    static int sizes[] = {
        10, 20, 40, 100, 200, 400, 1000, 2000, 4000, 10000
    };
    int i, nSizes;

    Randomize();
    nSizes = sizeof sizes / sizeof sizes[0];
    printf("      N |   Linear  |   Binary\n");
    printf("--------+-----------+----------\n");
    for (i = 0; i < nSizes; i++) {
        RunExperiment(sizes[i]);
    }
    return (0);
}

/*
 * Function: RunExperiment
 * Usage: RunExperiment(n);
 * ------------------------
 * This function displays one line of the table: the average
 * number of comparisons made by each algorithm when searching a
 * sorted array of n elements.  Each trial uses a new array and a
 * new key, and both algorithms look for the same key.
 */

static void RunExperiment(int n)
{
    int *array;
    int trial, key, index;
    long linearTotal, binaryTotal;

    array = NewArray(n, int);
    linearTotal = binaryTotal = 0;
    for (trial = 0; trial < NTrials; trial++) {
        FillSortedArray(array, n);
        index = RandomInteger(0, n - 1);
        key = array[index];
        nComparisons = 0;
        if (LinearSearch(key, array, n) != index) {
            Error("LinearSearch returned the wrong index");
        }
        linearTotal += nComparisons;
        nComparisons = 0;
        if (BinarySearch(key, array, n) != index) {
            Error("BinarySearch returned the wrong index");
        }
        binaryTotal += nComparisons;
    }
    FreeBlock(array);
    printf("%7d | %8.1f  | %8.1f\n", n,
           (double) linearTotal / NTrials,
           (double) binaryTotal / NTrials);
}

/*
 * Function: FillSortedArray
 * Usage: FillSortedArray(array, n);
 * ---------------------------------
 * This function fills array with n random integers in strictly
 * increasing order.  Each element exceeds the previous one by a
 * random amount, so all the values are different and the index
 * of a key is unambiguous.
 */

static void FillSortedArray(int array[], int n)
{
    int i, value;

    value = 0;
    for (i = 0; i < n; i++) {
        value += RandomInteger(1, 10);
        array[i] = value;
    }
}

/*
 * Function: LinearSearch
 * Usage: index = LinearSearch(key, array, n);
 * -------------------------------------------
 * This function looks at each of the n elements of array in turn
 * and returns the index of the first one that matches key, or -1
 * if there is none.
 */

static int LinearSearch(int key, int array[], int n)
{
    int i;

    for (i = 0; i < n; i++) {
        if (CompareWithElement(key, array, i) == 0) return (i);
    }
    return (-1);
}

/*
 * Function: BinarySearch
 * Usage: index = BinarySearch(key, array, n);
 * -------------------------------------------
 * This function returns the index at which key appears in the
 * sorted array of n elements, or -1 if it does not appear.  At
 * each step the function compares the key with the element in the
 * middle of the range still under consideration and discards the
 * half of the range in which the key cannot be.
 */

static int BinarySearch(int key, int array[], int n)
{
    int low, high, mid, cmp;

    low = 0;
    high = n - 1;
    while (low <= high) {
        mid = low + (high - low) / 2;
        cmp = CompareWithElement(key, array, mid);
        if (cmp == 0) return (mid);
        if (cmp < 0) {
            high = mid - 1;
        } else {
            low = mid + 1;
        }
    }
    return (-1);
}

/*
 * Function: CompareWithElement
 * Usage: cmp = CompareWithElement(key, array, index);
 * ---------------------------------------------------
 * This function compares key with array[index] and returns a
 * negative value, zero, or a positive value depending on whether
 * the key is smaller than, equal to, or larger than the element.
 * Every call adds one to the global comparison counter, which is
 * how the program measures the work done by the two algorithms.
 */

static int CompareWithElement(int key, int array[], int index)
{
    nComparisons++;
    if (key < array[index]) return (-1);
    if (key > array[index]) return (+1);
    return (0);
}
