/*
 * File: ex05.c
 * ------------
 * Chapter 7, programming exercise 5.
 * This program implements the merge sort algorithm so that the
 * recursive process uses only O(N) additional storage.  The
 * function SortIntegerArray is a wrapper that allocates a single
 * temporary array of size N and passes it to the recursive
 * function MergeSort, which performs no allocation of its own.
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
static void MergeSort(int array[], int temp[], int low, int high);
static void Merge(int array[], int temp[], int low, int mid, int high);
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
 * increasing order using the merge sort algorithm.  It allocates
 * the one temporary array used by the entire recursive process,
 * calls MergeSort to do the work, and then frees the temporary
 * storage.
 */

void SortIntegerArray(int array[], int n)
{
    int *temp;

    if (n <= 1) return;
    temp = NewArray(n, int);
    MergeSort(array, temp, 0, n - 1);
    FreeBlock(temp);
}

/*
 * Function: MergeSort
 * Usage: MergeSort(array, temp, low, high);
 * -----------------------------------------
 * This function sorts the elements of array between the index
 * positions low and high, inclusive.  It sorts each half of that
 * range recursively and then merges the two halves, using the
 * corresponding positions of temp as working storage.
 */

static void MergeSort(int array[], int temp[], int low, int high)
{
    int mid;

    if (low >= high) return;
    mid = (low + high) / 2;
    MergeSort(array, temp, low, mid);
    MergeSort(array, temp, mid + 1, high);
    Merge(array, temp, low, mid, high);
}

/*
 * Function: Merge
 * Usage: Merge(array, temp, low, mid, high);
 * ------------------------------------------
 * This function merges the two sorted ranges array[low..mid] and
 * array[mid+1..high] into a single sorted range array[low..high].
 * The merged sequence is built in temp[low..high] and then copied
 * back.  Taking the element from the left range when the two
 * candidates are equal keeps the sort stable.
 */

static void Merge(int array[], int temp[], int low, int mid, int high)
{
    int p, p1, p2;

    p = low;
    p1 = low;
    p2 = mid + 1;
    while (p1 <= mid && p2 <= high) {
        if (array[p1] <= array[p2]) {
            temp[p++] = array[p1++];
        } else {
            temp[p++] = array[p2++];
        }
    }
    while (p1 <= mid) temp[p++] = array[p1++];
    while (p2 <= high) temp[p++] = array[p2++];
    for (p = low; p <= high; p++) {
        array[p] = temp[p];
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
