/*
 * File: ex05.c
 * ------------
 * Chapter 7, programming exercise 5.
 * This program implements the merge sort algorithm so that the
 * recursive process uses only O(N) additional storage.  The
 * function SortIntegerArray is a wrapper that allocates a single
 * temporary array of size N and passes it to the recursive
 * function SortRange, which performs no allocation of its own.
 * The same temporary array serves every level of the recursion,
 * because a merge step is complete before the next one begins.
 *
 * The main program sorts the sample array from the chapter and
 * then checks the function against random arrays.
 */

#include <stdio.h>
#include "genlib.h"
#include "random.h"

/* Constants */

#define NTrials     1000
#define MaxTestSize 500

/* Function prototypes */

void SortIntegerArray(int array[], int n);
static void SortRange(int array[], int scratch[], int start, int end);
static void MergeRuns(int array[], int scratch[],
                      int start, int middle, int end);
static void DisplayArray(int array[], int n);
static void RunRandomTests(void);

/* Main program */

int main(void)
{
    int sample[] = { 56, 25, 37, 58, 95, 19, 73, 30 };
    int n;

    n = sizeof sample / sizeof sample[0];
    printf("Original array:");
    DisplayArray(sample, n);
    SortIntegerArray(sample, n);
    printf("Sorted array:  ");
    DisplayArray(sample, n);
    RunRandomTests();
    return (0);
}

/*
 * Function: SortIntegerArray
 * Usage: SortIntegerArray(array, n);
 * ----------------------------------
 * This function sorts the first n elements of array into
 * increasing order using the merge sort algorithm.  It obtains
 * the only block of working storage the whole process needs, as
 * large as the array itself, hands it to SortRange together with
 * the bounds of the complete array, and releases it at the end.
 */

void SortIntegerArray(int array[], int n)
{
    int *scratch;

    if (n < 2) return;
    scratch = NewArray(n, int);
    SortRange(array, scratch, 0, n);
    FreeBlock(scratch);
}

/*
 * Function: SortRange
 * Usage: SortRange(array, scratch, start, end);
 * ---------------------------------------------
 * This function sorts the elements of array from index start up
 * to, but not including, index end.  A range of fewer than two
 * elements is in order already.  A longer one is cut in the
 * middle; each part is sorted by a recursive call and the two
 * sorted runs are then combined by MergeRuns.  The scratch array
 * is only passed along: nothing is allocated here.
 */

static void SortRange(int array[], int scratch[], int start, int end)
{
    int middle;

    if (end - start < 2) return;
    middle = start + (end - start) / 2;
    SortRange(array, scratch, start, middle);
    SortRange(array, scratch, middle, end);
    MergeRuns(array, scratch, start, middle, end);
}

/*
 * Function: MergeRuns
 * Usage: MergeRuns(array, scratch, start, middle, end);
 * -----------------------------------------------------
 * This function combines two adjacent sorted runs of array, the
 * first from start up to middle and the second from middle up to
 * end (upper bounds excluded), into one sorted run that occupies
 * the same positions.  Both runs are first saved in the matching
 * positions of scratch.  Each position of the result is then
 * filled with the front element of one of the saved runs: the
 * first run supplies it when the second is used up, or when its
 * front element is not larger than that of the second run, so
 * that equal values keep their original order.
 */

static void MergeRuns(int array[], int scratch[],
                      int start, int middle, int end)
{
    int k, left, right;

    for (k = start; k < end; k++) {
        scratch[k] = array[k];
    }
    left = start;
    right = middle;
    for (k = start; k < end; k++) {
        if (right == end
              || (left < middle && scratch[left] <= scratch[right])) {
            array[k] = scratch[left++];
        } else {
            array[k] = scratch[right++];
        }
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
    bool ok;

    Randomize();
    failures = 0;
    for (trial = 0; trial < NTrials; trial++) {
        n = RandomInteger(0, MaxTestSize);
        before = after = 0;
        for (i = 0; i < n; i++) {
            array[i] = RandomInteger(-999, 999);
            before += array[i];
        }
        SortIntegerArray(array, n);
        ok = TRUE;
        for (i = 0; i < n; i++) {
            after += array[i];
            if (i > 0 && array[i - 1] > array[i]) ok = FALSE;
        }
        if (!ok || before != after) failures++;
    }
    printf("Random tests: %d arrays sorted, %d failures.\n",
           NTrials, failures);
}
