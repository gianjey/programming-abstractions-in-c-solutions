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
 * Both sorting algorithms are written for this repository and
 * work on index ranges of the one array.  The Quicksort part uses
 * the first element of the range as its pivot, like the version
 * in the chapter, but moves elements into a free slot instead of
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
 * the best time was obtained with a different value in every run
 * (4, 8 and 10 in three runs): from 2 to about 15 the differences
 * are smaller than the variation between runs, and larger values
 * were steadily slower.
 */

static int crossover = 6;

/* Function prototypes */

void SortIntegerArray(int array[], int n);
static void SortRange(int array[], int first, int last);
static void SelectionSort(int array[], int first, int last);
static int Partition(int array[], int first, int last);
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
 * increasing order with the hybrid strategy.  The work is done by
 * SortRange, which is given the positions of the first and last
 * elements.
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
 * to last, inclusive.  If the range has fewer than crossover
 * elements, the function sorts it with selection sort.  Otherwise
 * it applies one step of Quicksort, partitioning the range and
 * calling itself on the two sides of the pivot, each of which is
 * again sorted by whichever algorithm suits its size.
 */

static void SortRange(int array[], int first, int last)
{
    int size, pivotIndex;

    size = last - first + 1;
    if (size < 2) return;
    if (size < crossover) {
        SelectionSort(array, first, last);
    } else {
        pivotIndex = Partition(array, first, last);
        SortRange(array, first, pivotIndex - 1);
        SortRange(array, pivotIndex + 1, last);
    }
}

/*
 * Function: SelectionSort
 * Usage: SelectionSort(array, first, last);
 * -----------------------------------------
 * This function sorts the elements of array in positions first
 * to last, inclusive, with a selection sort that fills the range
 * from the back: each pass finds the largest value in the part
 * not yet finished and exchanges it with the value at the end of
 * that part.  Everything is written in line, because the function
 * is called a very large number of times on tiny ranges and the
 * cost of extra procedure calls would distort the comparison.
 */

static void SelectionSort(int array[], int first, int last)
{
    int end, i, largest, held;

    for (end = last; end > first; end--) {
        largest = first;
        for (i = first + 1; i <= end; i++) {
            if (array[i] > array[largest]) largest = i;
        }
        held = array[end];
        array[end] = array[largest];
        array[largest] = held;
    }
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
