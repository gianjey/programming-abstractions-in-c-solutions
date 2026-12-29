/*
 * File: ex03.c
 * ------------
 * Chapter 7, programming exercise 3.
 * This program measures the time required by SortIntegerArray
 * (implemented here with the selection sort algorithm, as in the
 * first version shown in the chapter) for a predefined set of
 * array sizes and displays the results as a table.
 *
 * Because sorting a small array takes far less than one tick of
 * the system clock, the function TimeSort repeats the experiment
 * many times between two calls to clock and divides the total by
 * the number of repetitions.
 */

#include <stdio.h>
#include <time.h>
#include "genlib.h"
#include "random.h"

/*
 * Constant: MinimumTime
 * ---------------------
 * The experiment for a given size is repeated until the total
 * elapsed time is at least this many seconds, which makes the
 * resolution of the clock irrelevant.
 */

#define MinimumTime 0.2

/* Function prototypes */

void SortIntegerArray(int array[], int n);
static int FindSmallestInteger(int array[], int low, int high);
static void SwapIntegerElements(int array[], int p1, int p2);
static double TimeSort(int n);
static double TimeRepetitions(int data[], int work[], int n,
                              int reps, bool sortFlag);
static void CopyArray(int dst[], int src[], int n);
static double CurrentTime(void);

/* Main program */

int main(void)
{
    static int sizes[] = {
        10, 20, 40, 100, 200, 400, 1000, 2000, 4000, 10000
    };
    int i, nSizes;

    Randomize();
    nSizes = sizeof sizes / sizeof sizes[0];
    printf("      N | Time (msec)\n");
    printf("--------+------------\n");
    for (i = 0; i < nSizes; i++) {
        printf("%7d | %10.5f\n", sizes[i], TimeSort(sizes[i]));
    }
    return (0);
}

/*
 * Function: TimeSort
 * Usage: msec = TimeSort(n);
 * --------------------------
 * This function returns the average time, in milliseconds, that
 * SortIntegerArray needs to sort a randomly chosen array of n
 * integers.  The function fills an array with random values and
 * then sorts a fresh copy of it over and over, doubling the number
 * of repetitions until the whole experiment lasts at least
 * MinimumTime seconds.  The time spent making the copies is
 * measured separately and subtracted, so that the result reflects
 * the sorting alone.
 */

static double TimeSort(int n)
{
    int *data, *work;
    int i, reps;
    double elapsed, overhead;

    data = NewArray(n, int);
    work = NewArray(n, int);
    for (i = 0; i < n; i++) {
        data[i] = RandomInteger(0, 9999);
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

/*
 * Function: SortIntegerArray
 * Usage: SortIntegerArray(array, n);
 * ----------------------------------
 * This function sorts the first n elements of array into
 * increasing order using the selection sort algorithm: for each
 * position in turn, it finds the smallest of the remaining values
 * and exchanges it with the value in that position.
 */

void SortIntegerArray(int array[], int n)
{
    int lh, rh;

    for (lh = 0; lh < n; lh++) {
        rh = FindSmallestInteger(array, lh, n - 1);
        SwapIntegerElements(array, lh, rh);
    }
}

/*
 * Function: FindSmallestInteger
 * Usage: index = FindSmallestInteger(array, low, high);
 * -----------------------------------------------------
 * This function returns the index of the smallest value in the
 * part of array between the index positions low and high,
 * inclusive.
 */

static int FindSmallestInteger(int array[], int low, int high)
{
    int i, spos;

    spos = low;
    for (i = low + 1; i <= high; i++) {
        if (array[i] < array[spos]) spos = i;
    }
    return (spos);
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
