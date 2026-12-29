/*
 * File: ex09.c
 * ------------
 * Chapter 7, programming exercise 9.
 * This program implements SortIntegerArray with a second hybrid
 * strategy.  A recursive Quicksort is applied first, but it simply
 * returns whenever the array it is given has fewer than
 * "threshold" elements.  When it finishes, the array is not
 * sorted, but it consists of small unsorted blocks that are in the
 * right order with respect to each other, so that no element is
 * far from its final position.  A single pass of insertion sort
 * (the algorithm of exercise 2) over the entire array then
 * finishes the job in close to linear time.
 *
 * The main program checks the function for correctness and then
 * measures the time needed to sort a large random array for a
 * range of thresholds.  A threshold of 2 corresponds to a complete
 * Quicksort followed by an insertion sort pass that has nothing
 * left to do.
 *
 * The code is written for this repository.  The Quicksort part
 * works on index ranges of the one array and uses the first
 * element of the range as its pivot, like the version in the
 * chapter, but moves elements into a free slot instead of
 * exchanging pairs.
 */

#include <stdio.h>
#include <time.h>
#include "genlib.h"
#include "random.h"

/*
 * Constants
 * ---------
 * ArraySize    -- Size of the array sorted in the experiment
 * MaxThreshold -- Largest threshold tried
 * MinimumTime  -- Minimum duration in seconds of each measurement
 * NTrials      -- Number of arrays used in the correctness test
 * MaxTestSize  -- Largest array used in the correctness test
 */

#define ArraySize    10000
#define MaxThreshold 40
#define MinimumTime  0.25
#define NTrials      300
#define MaxTestSize  500

/*
 * Private variable: threshold
 * ---------------------------
 * The partial Quicksort leaves alone any subarray with fewer
 * elements than this value.  The initial value is one that worked
 * well on the machine used to develop this solution.
 */

static int threshold = 12;

/* Function prototypes */

void SortIntegerArray(int array[], int n);
static void PartialQuicksort(int array[], int first, int last);
static int Partition(int array[], int first, int last);
static void InsertionSort(int array[], int n);
static void RunRandomTests(void);
static double TimeSort(int n);
static double TimeRepetitions(int data[], int work[], int n,
                              int reps, bool sortFlag);
static void CopyArray(int dst[], int src[], int n);
static double CurrentTime(void);

/* Main program */

int main(void)
{
    int t, best;
    double msec, bestTime;

    Randomize();
    RunRandomTests();
    printf("Time to sort %d random integers:\n\n", ArraySize);
    printf(" Threshold | Time (msec)\n");
    printf("-----------+------------\n");
    best = 0;
    bestTime = 0;
    for (t = 2; t <= MaxThreshold; t++) {
        threshold = t;
        msec = TimeSort(ArraySize);
        printf("%10d | %10.4f\n", t, msec);
        if (t == 2 || msec < bestTime) {
            best = t;
            bestTime = msec;
        }
    }
    printf("\nBest threshold in this run: %d", best);
    printf(" (%.4f msec)\n", bestTime);
    return (0);
}

/*
 * Function: SortIntegerArray
 * Usage: SortIntegerArray(array, n);
 * ----------------------------------
 * This function sorts the first n elements of array into
 * increasing order.  It first calls PartialQuicksort on the whole
 * array, which brings every element close to its final position,
 * and then makes one pass of insertion sort over the same
 * elements.
 */

void SortIntegerArray(int array[], int n)
{
    PartialQuicksort(array, 0, n - 1);
    InsertionSort(array, n);
}

/*
 * Function: PartialQuicksort
 * Usage: PartialQuicksort(array, first, last);
 * --------------------------------------------
 * This function applies Quicksort to the elements of array in
 * positions first to last, inclusive, except that it returns
 * without doing anything when the range has fewer than threshold
 * elements.  On return, the range is divided into blocks of fewer
 * than threshold elements (separated by pivots that are already
 * in their final positions); the blocks are in the correct order,
 * although the elements inside a block are not.
 */

static void PartialQuicksort(int array[], int first, int last)
{
    int size, pivotIndex;

    size = last - first + 1;
    if (size < 2 || size < threshold) return;
    pivotIndex = Partition(array, first, last);
    PartialQuicksort(array, first, pivotIndex - 1);
    PartialQuicksort(array, pivotIndex + 1, last);
}

/*
 * Function: Partition
 * Usage: pivotIndex = Partition(array, first, last);
 * --------------------------------------------------
 * This function rearranges the elements of array in positions
 * first to last around a pivot, which is the value found in
 * position first, and returns the index at which the pivot ends
 * up.  Every element of the range before that index is smaller
 * than the pivot, and every element after it is at least as
 * large.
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
 */

static int Partition(int array[], int first, int last)
{
    int pivot, slot, up, down;

    pivot = array[first];
    slot = first;
    up = first + 1;
    down = last;
    while (TRUE) {
        while (down >= up && array[down] >= pivot) down--;
        if (down < up) break;
        array[slot] = array[down];
        slot = down--;
        while (up <= down && array[up] < pivot) up++;
        if (up > down) break;
        array[slot] = array[up];
        slot = up++;
    }
    array[slot] = pivot;
    return (slot);
}

/*
 * Function: InsertionSort
 * Usage: InsertionSort(array, n);
 * -------------------------------
 * This function sorts the first n elements of array using the
 * insertion sort algorithm from exercise 2.  Because no element
 * has to move farther than the size of its block, the inner loop
 * executes fewer than threshold times for each element, and the
 * pass as a whole runs in time proportional to n.
 */

static void InsertionSort(int array[], int n)
{
    int i, pos, value;

    for (i = 1; i < n; i++) {
        value = array[i];
        pos = i;
        while (pos > 0 && array[pos - 1] > value) {
            array[pos] = array[pos - 1];
            pos--;
        }
        array[pos] = value;
    }
}

/*
 * Function: RunRandomTests
 * Usage: RunRandomTests();
 * ------------------------
 * This function sorts NTrials random arrays for each of several
 * thresholds and checks that each result is in order and has the
 * same sum as the original data.
 */

static void RunRandomTests(void)
{
    static int points[] = { 0, 2, 3, 12, 25, 1000 };
    int array[MaxTestSize];
    int trial, i, k, n, failures, saved;
    long before, after;
    bool ok;

    saved = threshold;
    failures = 0;
    for (k = 0; k < sizeof points / sizeof points[0]; k++) {
        threshold = points[k];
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
    threshold = saved;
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
