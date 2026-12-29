/*
 * File: ex07.c
 * ------------
 * Chapter 7, programming exercise 7.
 * This program implements the Quicksort algorithm with a
 * Partition function that uses as its pivot the median of the
 * first, middle, and last elements of the array instead of the
 * first element.  The structure of SortIntegerArray and Partition
 * follows the Quicksort implementation in the chapter; only the
 * choice of the pivot is different.
 *
 * The main program checks the function against random arrays and
 * then counts the comparisons with the pivot made on arrays that
 * are in random order, already sorted, and in reverse order.
 * With the first-element pivot a sorted array of N elements
 * requires about N * N / 2 comparisons; with the median-of-three
 * pivot it is handled in about N log N.
 */

#include <stdio.h>
#include "genlib.h"
#include "random.h"

/* Constants */

#define NTrials     1000
#define MaxTestSize 500
#define BigSize     20000

/* Private variables */

static long nComparisons;   /* Comparisons made with the pivot */

/* Function prototypes */

void SortIntegerArray(int array[], int n);
static int Partition(int array[], int n);
static void SwapIntegerElements(int array[], int p1, int p2);
static bool IsSorted(int array[], int n);
static void RunRandomTests(void);
static void ReportComparisons(string title, int array[], int n);

/* Main program */

int main(void)
{
    int *array;
    int i;

    Randomize();
    RunRandomTests();
    array = NewArray(BigSize, int);
    printf("Comparisons needed to sort %d elements:\n", BigSize);
    for (i = 0; i < BigSize; i++) array[i] = RandomInteger(0, 999999);
    ReportComparisons("random order", array, BigSize);
    for (i = 0; i < BigSize; i++) array[i] = i;
    ReportComparisons("already sorted", array, BigSize);
    for (i = 0; i < BigSize; i++) array[i] = BigSize - i;
    ReportComparisons("reverse order", array, BigSize);
    FreeBlock(array);
    return (0);
}

/*
 * Function: SortIntegerArray
 * Usage: SortIntegerArray(array, n);
 * ----------------------------------
 * This function sorts the first n elements of array into
 * increasing order using the Quicksort algorithm.  It partitions
 * the array around a pivot, which ends up at the index returned
 * by Partition, and then sorts the elements on each side of that
 * boundary recursively.
 */

void SortIntegerArray(int array[], int n)
{
    int boundary;

    if (n < 2) return;
    boundary = Partition(array, n);
    SortIntegerArray(array, boundary);
    SortIntegerArray(array + boundary + 1, n - boundary - 1);
}

/*
 * Function: Partition
 * Usage: boundary = Partition(array, n);
 * --------------------------------------
 * This function rearranges the elements of array around a pivot
 * and returns the index at which the pivot ends up.  Every element
 * to the left of that index is smaller than the pivot, and every
 * element to its right is at least as large.
 *
 * The pivot is the median of the first, middle, and last elements.
 * The function begins by putting those three elements in order
 * with respect to each other, which leaves their median in the
 * middle position, and then exchanges the median with the element
 * in position 0.  From there on the process is the usual one: two
 * indices move toward each other from the two ends of the
 * remaining elements, and whenever each has stopped at an element
 * that belongs on the other side, the two elements are exchanged.
 *
 * Ordering the three elements, rather than just locating the
 * median, costs nothing extra and matters for arrays in reverse
 * order: it keeps the two parts produced by the partitioning step
 * from having an arrangement for which the median of three is
 * again a poor pivot.
 */

static int Partition(int array[], int n)
{
    int lh, rh, mid, pivot;

    mid = n / 2;
    if (array[mid] < array[0]) SwapIntegerElements(array, 0, mid);
    if (array[n - 1] < array[0]) SwapIntegerElements(array, 0, n - 1);
    if (array[n - 1] < array[mid]) SwapIntegerElements(array, mid, n - 1);
    SwapIntegerElements(array, 0, mid);
    pivot = array[0];
    lh = 1;
    rh = n - 1;
    while (TRUE) {
        while (lh < rh && (nComparisons++, array[rh] >= pivot)) rh--;
        while (lh < rh && (nComparisons++, array[lh] < pivot)) lh++;
        if (lh == rh) break;
        SwapIntegerElements(array, lh, rh);
    }
    nComparisons++;
    if (array[lh] >= pivot) return (0);
    array[0] = array[lh];
    array[lh] = pivot;
    return (lh);
}

/*
 * Function: SwapIntegerElements
 * Usage: SwapIntegerElements(array, p1, p2);
 * ------------------------------------------
 * This function exchanges the elements of array at index
 * positions p1 and p2.
 */

static void SwapIntegerElements(int array[], int p1, int p2)
{
    int tmp;

    tmp = array[p1];
    array[p1] = array[p2];
    array[p2] = tmp;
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
 * original data.  The values are drawn from a small range in half
 * of the trials so that arrays with many duplicates are covered.
 */

static void RunRandomTests(void)
{
    int array[MaxTestSize];
    int trial, i, n, failures, range;
    long before, after;

    failures = 0;
    for (trial = 0; trial < NTrials; trial++) {
        n = RandomInteger(0, MaxTestSize);
        range = (trial % 2 == 0) ? 3 : 9999;
        before = after = 0;
        for (i = 0; i < n; i++) {
            array[i] = RandomInteger(0, range);
            before += array[i];
        }
        SortIntegerArray(array, n);
        for (i = 0; i < n; i++) after += array[i];
        if (!IsSorted(array, n) || before != after) failures++;
    }
    printf("Random tests: %d arrays sorted, %d failures.\n",
           NTrials, failures);
}

/*
 * Function: ReportComparisons
 * Usage: ReportComparisons(title, array, n);
 * ------------------------------------------
 * This function sorts the array and displays the number of
 * comparisons with the pivot that the process required.
 */

static void ReportComparisons(string title, int array[], int n)
{
    nComparisons = 0;
    SortIntegerArray(array, n);
    printf("  %-15s %10ld%s\n", title, nComparisons,
           IsSorted(array, n) ? "" : "  (NOT SORTED)");
}
