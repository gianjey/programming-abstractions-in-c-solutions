/*
 * File: ex03.c
 * ------------
 * Chapter 7, programming exercise 3.
 * This program measures the time required by SortIntegerArray
 * (implemented here with a selection sort, the first algorithm
 * discussed in the chapter) for a predefined set of array sizes
 * and displays the results as a table.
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
 * increasing order with a selection sort that fills the array
 * from the back.  The elements from position end + 1 onward are
 * the largest ones, already in their final places.  Each pass
 * looks through positions 0 to end for the largest value that is
 * left and exchanges it with the value at position end, which
 * makes the finished part one element longer.  When only position
 * 0 is left, the value in it is the smallest and nothing remains
 * to be done.
 */

void SortIntegerArray(int array[], int n)
{
    int end, i, largest, held;

    for (end = n - 1; end > 0; end--) {
        largest = 0;
        for (i = 1; i <= end; i++) {
            if (array[i] > array[largest]) largest = i;
        }
        held = array[end];
        array[end] = array[largest];
        array[largest] = held;
    }
}
