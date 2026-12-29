/*
 * File: ex04.c
 * ------------
 * Chapter 7, programming exercise 4.
 * This program sorts arrays whose values are known to lie in the
 * range 0 to 9999 in O(N) time.  Instead of comparing elements,
 * SortIntegerArray counts how many times each possible value
 * occurs and then rewrites the array from those counts.  The
 * program first checks the function for correctness and then
 * prints a table of running times measured with the strategy of
 * exercise 3.  The discussion of the results is in ex04.md.
 */

#include <stdio.h>
#include <time.h>
#include "genlib.h"
#include "random.h"

/*
 * Constants
 * ---------
 * MaxValue    -- Largest value allowed in the array
 * MinimumTime -- Minimum duration in seconds of a timing experiment
 * NTrials     -- Number of random arrays used in the correctness test
 */

#define MaxValue    9999
#define MinimumTime 0.2
#define NTrials     200

/* Function prototypes */

void SortIntegerArray(int array[], int n);
static void RunRandomTests(void);
static double TimeSort(int n);
static double TimeRepetitions(int data[], int work[], int n,
                              int reps, bool sortFlag);
static void CopyArray(int dst[], int src[], int n);
static double CurrentTime(void);

/* Main program */

int main(void)
{
    static int sizes[] = {
        10, 20, 40, 100, 200, 400, 1000, 2000, 4000, 10000,
        20000, 40000, 100000
    };
    int i, nSizes;

    Randomize();
    RunRandomTests();
    nSizes = sizeof sizes / sizeof sizes[0];
    printf("      N | Time (msec)\n");
    printf("--------+------------\n");
    for (i = 0; i < nSizes; i++) {
        printf("%7d | %10.5f\n", sizes[i], TimeSort(sizes[i]));
    }
    return (0);
}

/*
 * Function: SortIntegerArray
 * Usage: SortIntegerArray(array, n);
 * ----------------------------------
 * This function sorts the first n elements of array into
 * increasing order, provided that every element lies between 0
 * and MaxValue.  The function makes one pass over the array to
 * count the occurrences of each value and one pass over the
 * table of counts to store the values back in order.  The first
 * pass takes time proportional to N; the second takes time
 * proportional to N plus the constant MaxValue + 1.  The
 * complexity is therefore O(N).
 */

void SortIntegerArray(int array[], int n)
{
    static int count[MaxValue + 1];
    int i, value, p;

    for (value = 0; value <= MaxValue; value++) {
        count[value] = 0;
    }
    for (i = 0; i < n; i++) {
        if (array[i] < 0 || array[i] > MaxValue) {
            Error("SortIntegerArray: value %d out of range", array[i]);
        }
        count[array[i]]++;
    }
    p = 0;
    for (value = 0; value <= MaxValue; value++) {
        for (i = 0; i < count[value]; i++) {
            array[p++] = value;
        }
    }
}

/*
 * Function: RunRandomTests
 * Usage: RunRandomTests();
 * ------------------------
 * This function sorts NTrials random arrays and checks that each
 * result is in order and has the same sum as the original data.
 */

static void RunRandomTests(void)
{
    int *array;
    int trial, i, n, failures;
    long before, after;
    bool ok;

    failures = 0;
    array = NewArray(5000, int);
    for (trial = 0; trial < NTrials; trial++) {
        n = RandomInteger(0, 5000);
        before = after = 0;
        for (i = 0; i < n; i++) {
            array[i] = RandomInteger(0, MaxValue);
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
    FreeBlock(array);
    printf("Random tests: %d arrays sorted, %d failures.\n\n",
           NTrials, failures);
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
        data[i] = RandomInteger(0, MaxValue);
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
