/*
 * File: ex07.c
 * ------------
 * Chapter 7, programming exercise 7.
 * This program implements the Quicksort algorithm with a
 * Partition function that uses as its pivot the median of the
 * first, middle, and last elements of the array instead of the
 * first element.  The code is written for this repository: the
 * recursion works on index ranges of the one array, and Partition
 * moves elements into a free slot instead of exchanging pairs.
 * What it shares with the Quicksort of the chapter is the
 * algorithm and the result of the partitioning step (the pivot in
 * its final position, smaller values before it, the others after
 * it).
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
static void SortRange(int array[], int first, int last);
static int Partition(int array[], int first, int last);
static void MoveMedianToFront(int array[], int first, int last);
static void Exchange(int *a, int *b);
static bool IsBelowPivot(int value, int pivot);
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
 * increasing order using the Quicksort algorithm.  The work is
 * done by SortRange, which is given the positions of the first
 * and last elements.
 */

void SortIntegerArray(int array[], int n)
{
    SortRange(array, 0, n - 1);
}

/*
 * Function: SortRange
 * Usage: SortRange(array, first, last);
 * -------------------------------------
 * This function sorts the elements of array in positions first
 * to last, inclusive.  A range with fewer than two elements needs
 * no work.  Otherwise Partition puts one element, the pivot, in
 * its final position with the smaller values before it and the
 * rest after it, and the two sides are sorted recursively.
 */

static void SortRange(int array[], int first, int last)
{
    int pivotIndex;

    if (first >= last) return;
    pivotIndex = Partition(array, first, last);
    SortRange(array, first, pivotIndex - 1);
    SortRange(array, pivotIndex + 1, last);
}

/*
 * Function: Partition
 * Usage: pivotIndex = Partition(array, first, last);
 * --------------------------------------------------
 * This function rearranges the elements of array in positions
 * first to last around a pivot and returns the index at which
 * the pivot ends up.  Every element of the range before that
 * index is smaller than the pivot, and every element after it is
 * at least as large.
 *
 * The pivot is the median of the first, middle, and last elements
 * of the range; MoveMedianToFront brings it to position first.
 *
 * The elements are moved without exchanges.  Taking the pivot
 * out leaves a free slot at the left end.  The function looks
 * leftward from the right end for a value smaller than the pivot
 * and moves it into the slot, which frees the position it came
 * from; then it looks rightward from the left end for a value
 * that is not smaller than the pivot and moves that one into the
 * new slot.  The two searches alternate, each resuming where it
 * stopped, until every element has been examined once.  The slot
 * that is free at that point has only smaller values before it
 * and only values at least as large after it, so it is where the
 * pivot belongs.
 *
 * Each comparison of an element with the pivot goes through
 * IsBelowPivot, which counts it.
 */

static int Partition(int array[], int first, int last)
{
    int pivot, slot, up, down;

    MoveMedianToFront(array, first, last);
    pivot = array[first];
    slot = first;
    up = first + 1;
    down = last;
    while (TRUE) {
        while (down >= up && !IsBelowPivot(array[down], pivot)) down--;
        if (down < up) break;
        array[slot] = array[down];
        slot = down--;
        while (up <= down && IsBelowPivot(array[up], pivot)) up++;
        if (up > down) break;
        array[slot] = array[up];
        slot = up++;
    }
    array[slot] = pivot;
    return (slot);
}

/*
 * Function: MoveMedianToFront
 * Usage: MoveMedianToFront(array, first, last);
 * ---------------------------------------------
 * This function looks at the elements in positions first and
 * last and at the one halfway between them, and leaves the median
 * of the three values in position first.  It begins by putting
 * the three elements in order with respect to each other, which
 * leaves their median in the middle position, and then exchanges
 * the middle element with the first one.
 *
 * Ordering the three elements, rather than just locating the
 * median, costs nothing extra and leaves the smallest and the
 * largest of them on the correct sides of the pivot before the
 * partitioning starts.
 */

static void MoveMedianToFront(int array[], int first, int last)
{
    int middle;

    middle = first + (last - first + 1) / 2;
    if (array[middle] < array[first]) {
        Exchange(&array[first], &array[middle]);
    }
    if (array[last] < array[first]) {
        Exchange(&array[first], &array[last]);
    }
    if (array[last] < array[middle]) {
        Exchange(&array[middle], &array[last]);
    }
    Exchange(&array[first], &array[middle]);
}

/*
 * Function: Exchange
 * Usage: Exchange(&x, &y);
 * ------------------------
 * This function exchanges the values of the two integers to
 * which its arguments point.
 */

static void Exchange(int *a, int *b)
{
    int held;

    held = *a;
    *a = *b;
    *b = held;
}

/*
 * Function: IsBelowPivot
 * Usage: if (IsBelowPivot(value, pivot)) . . .
 * --------------------------------------------
 * This function returns TRUE if value is smaller than pivot and
 * adds one to the count of comparisons made by the program.
 */

static bool IsBelowPivot(int value, int pivot)
{
    nComparisons++;
    return (value < pivot);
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
