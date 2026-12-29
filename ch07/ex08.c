/*
 * File: ex08.c
 * ------------
 * Chapter 7, programming exercise 8.
 * This program implements SortIntegerArray as a hybrid of the
 * Quicksort and selection sort algorithms.  Quicksort is used as
 * long as the array being sorted has at least "crossover"
 * elements; smaller arrays are sorted by selection sort.
 *
 * The main program checks the hybrid for correctness and then
 * runs the experiment the exercise asks for: it measures the time
 * needed to sort a large random array for a range of crossover
 * values, displays the results as a table, and reports the value
 * that gave the best time.  The answer depends on the machine and
 * the compiler, and it varies slightly from run to run.
 *
 * The Quicksort part follows the implementation in the chapter.
 */

#include <stdio.h>
#include <time.h>
#include "genlib.h"
#include "random.h"

/*
 * Constants
 * ---------
 * ArraySize    -- Size of the array sorted in the experiment
 * MaxCrossover -- Largest crossover point tried
 * MinimumTime  -- Minimum duration in seconds of each measurement
 * NTrials      -- Number of arrays used in the correctness test
 * MaxTestSize  -- Largest array used in the correctness test
 */

#define ArraySize    10000
#define MaxCrossover 40
#define MinimumTime  0.25
#define NTrials      300
#define MaxTestSize  500

/*
 * Private variable: crossover
 * ---------------------------
 * Arrays with fewer elements than this value are sorted with
 * selection sort.  With a value of 2 or less the function is a
 * pure Quicksort.  On the machine used to develop this solution
 * the best time was obtained with values between 2 and 6, with
 * differences smaller than the variation between runs; larger
 * values were steadily slower.
 */

static int crossover = 6;

/* Function prototypes */

void SortIntegerArray(int array[], int n);
static void SelectionSort(int array[], int n);
static int Partition(int array[], int n);
static void RunRandomTests(void);
static double TimeSort(int n);
static double TimeRepetitions(int data[], int work[], int n,
                              int reps, bool sortFlag);
static void CopyArray(int dst[], int src[], int n);
static double CurrentTime(void);

/* Main program */

int main(void)
{
    int c, best;
    double msec, bestTime;

    Randomize();
    RunRandomTests();
    printf("Time to sort %d random integers:\n\n", ArraySize);
    printf(" Crossover | Time (msec)\n");
    printf("-----------+------------\n");
    best = 0;
    bestTime = 0;
    for (c = 2; c <= MaxCrossover; c++) {
        crossover = c;
        msec = TimeSort(ArraySize);
        printf("%10d | %10.4f\n", c, msec);
        if (c == 2 || msec < bestTime) {
            best = c;
            bestTime = msec;
        }
    }
    printf("\nBest crossover point in this run: %d", best);
    printf(" (%.4f msec)\n", bestTime);
    printf("A crossover point of 2 is the same as pure Quicksort.\n");
    return (0);
}

/*
 * Function: SortIntegerArray
 * Usage: SortIntegerArray(array, n);
 * ----------------------------------
 * This function sorts the first n elements of array into
 * increasing order.  If the array has fewer than crossover
 * elements, the function sorts it with selection sort.  Otherwise
 * it applies one step of Quicksort, partitioning the array and
 * calling itself on the two parts, each of which is again sorted
 * by whichever algorithm suits its size.
 */

void SortIntegerArray(int array[], int n)
{
    int boundary;

    if (n < 2) return;
    if (n < crossover) {
        SelectionSort(array, n);
    } else {
        boundary = Partition(array, n);
        SortIntegerArray(array, boundary);
        SortIntegerArray(array + boundary + 1, n - boundary - 1);
    }
}

/*
 * Function: SelectionSort
 * Usage: SelectionSort(array, n);
 * -------------------------------
 * This function sorts the first n elements of array using the
 * selection sort algorithm.  The search for the smallest value
 * and the exchange are written in line, because the function is
 * called a very large number of times on tiny arrays and the
 * cost of extra procedure calls would distort the comparison.
 */

static void SelectionSort(int array[], int n)
{
    int lh, rh, i, tmp;

    for (lh = 0; lh < n - 1; lh++) {
        rh = lh;
        for (i = lh + 1; i < n; i++) {
            if (array[i] < array[rh]) rh = i;
        }
        tmp = array[lh];
        array[lh] = array[rh];
        array[rh] = tmp;
    }
}

/*
 * Function: Partition
 * Usage: boundary = Partition(array, n);
 * --------------------------------------
 * This function rearranges the elements of array around a pivot,
 * which is the value originally in position 0, and returns the
 * index at which the pivot ends up.  Every element to the left of
 * that index is smaller than the pivot, and every element to its
 * right is at least as large.
 */

static int Partition(int array[], int n)
{
    int lh, rh, pivot, tmp;

    pivot = array[0];
    lh = 1;
    rh = n - 1;
    while (TRUE) {
        while (lh < rh && array[rh] >= pivot) rh--;
        while (lh < rh && array[lh] < pivot) lh++;
        if (lh == rh) break;
        tmp = array[lh];
        array[lh] = array[rh];
        array[rh] = tmp;
    }
    if (array[lh] >= pivot) return (0);
    array[0] = array[lh];
    array[lh] = pivot;
    return (lh);
}

/*
 * Function: RunRandomTests
 * Usage: RunRandomTests();
 * ------------------------
 * This function sorts NTrials random arrays for each of several
 * crossover points and checks that each result is in order and
 * has the same sum as the original data.
 */

static void RunRandomTests(void)
{
    static int points[] = { 0, 2, 3, 9, 25, 1000 };
    int array[MaxTestSize];
    int trial, i, k, n, failures, saved;
    long before, after;
    bool ok;

    saved = crossover;
    failures = 0;
    for (k = 0; k < sizeof points / sizeof points[0]; k++) {
        crossover = points[k];
        for (trial = 0; trial < NTrials; trial++) {
            n = RandomInteger(0, MaxTestSize);
            before = after = 0;
            for (i = 0; i < n; i++) {
                array[i] = RandomInteger(0, 999);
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
    }
    crossover = saved;
    printf("Random tests: %d arrays sorted, %d failures.\n\n",
           NTrials * (int) (sizeof points / sizeof points[0]), failures);
}

/*
 * Function: TimeSort
 * Usage: msec = TimeSort(n);
 * --------------------------
 * This function returns the average time, in milliseconds, that
 * SortIntegerArray needs to sort a random array of n integers.
 * The experiment is repeated on fresh copies of the same random
 * data until it lasts at least MinimumTime seconds; the time
 * needed to make the copies is measured separately and subtracted.
 */

static double TimeSort(int n)
{
    int *data, *work;
    int i, reps;
    double elapsed, overhead;

    data = NewArray(n, int);
    work = NewArray(n, int);
    for (i = 0; i < n; i++) {
        data[i] = RandomInteger(0, 999999);
    }
    reps = 1;
    while (TRUE) {
        elapsed = TimeRepetitions(data, work, n, reps, TRUE);
        if (elapsed >= MinimumTime) break;
        reps *= 2;
    }
    overhead = TimeRepetitions(data, work, n, reps, FALSE);
    FreeBlock(data);
    FreeBlock(work);
    if (overhead > elapsed) overhead = elapsed;
    return ((elapsed - overhead) / reps * 1000);
}

/*
 * Function: TimeRepetitions
 * Usage: sec = TimeRepetitions(data, work, n, reps, sortFlag);
 * ------------------------------------------------------------
 * This function copies the n elements of data into work reps
 * times and returns the elapsed time in seconds.  If sortFlag is
 * TRUE, each copy is also sorted.
 */

static double TimeRepetitions(int data[], int work[], int n,
                              int reps, bool sortFlag)
{
    double start, finish;
    int i;

    start = CurrentTime();
    for (i = 0; i < reps; i++) {
        CopyArray(work, data, n);
        if (sortFlag) SortIntegerArray(work, n);
    }
    finish = CurrentTime();
    return (finish - start);
}

/*
 * Function: CopyArray
 * Usage: CopyArray(dst, src, n);
 * ------------------------------
 * This function copies the first n elements of src into dst.
 */

static void CopyArray(int dst[], int src[], int n)
{
    int i;

    for (i = 0; i < n; i++) {
        dst[i] = src[i];
    }
}

/*
 * Function: CurrentTime
 * Usage: sec = CurrentTime();
 * ---------------------------
 * This function returns the processor time used so far by the
 * program, in seconds.
 */

static double CurrentTime(void)
{
    return ((double) clock() / CLOCKS_PER_SEC);
}
