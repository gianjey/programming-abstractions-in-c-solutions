/*
 * File: ex06.c
 * ------------
 * Chapter 2, programming exercise 6.
 * Reads a list of integers between 0 and 100 and displays a
 * histogram of them, drawn sideways: one line for each of the
 * ranges 0-9, 10-19, ..., 90-99 and one for the value 100, with one
 * asterisk for every value in the range.
 */

#include <stdio.h>
#include "genlib.h"
#include "simpio.h"

/* Constants */

#define MaxElements  1000
#define Sentinel       -1
#define MinValue        0
#define MaxValue      100
#define RangeSize      10
#define NRanges        (MaxValue / RangeSize + 1)

/* Private function prototypes */

static int GetScoreArray(int array[], int max);
static void CountRanges(int array[], int n, int counts[]);
static void DisplayHistogram(int counts[]);

/* Main program */

int main(void)
{
    int scores[MaxElements], counts[NRanges];
    int n;

    printf("Enter the values (%d to %d), one per line.\n",
           MinValue, MaxValue);
    printf("Use %d to signal the end of the list.\n", Sentinel);
    n = GetScoreArray(scores, MaxElements);
    CountRanges(scores, n, counts);
    DisplayHistogram(counts);
    return 0;
}

/*
 * Function: GetScoreArray
 * Usage: n = GetScoreArray(array, max);
 * -------------------------------------
 * Reads integers into the array until the sentinel appears and
 * returns the effective size.  Values outside the range covered by
 * the histogram are refused and must be entered again.
 */

static int GetScoreArray(int array[], int max)
{
    int n, value;

    n = 0;
    while (TRUE) {
        printf(" ? ");
        value = GetInteger();
        if (value == Sentinel) break;
        if (value < MinValue || value > MaxValue) {
            printf("That value is out of range.  Try again.\n");
            continue;
        }
        if (n == max) Error("Too many input items for array");
        array[n++] = value;
    }
    return (n);
}

/*
 * Function: CountRanges
 * Usage: CountRanges(array, n, counts);
 * -------------------------------------
 * Fills counts, an array of NRanges elements, so that counts[i] is
 * the number of values in the range that begins at i * RangeSize.
 * Integer division maps a value to the index of its range; the
 * value 100 falls into the last range all by itself.
 */

static void CountRanges(int array[], int n, int counts[])
{
    int i;

    for (i = 0; i < NRanges; i++) {
        counts[i] = 0;
    }
    for (i = 0; i < n; i++) {
        counts[array[i] / RangeSize]++;
    }
}

/*
 * Function: DisplayHistogram
 * Usage: DisplayHistogram(counts);
 * --------------------------------
 * Displays one line per range: the lower bound of the range right
 * aligned in three columns, a colon, a space and the asterisks.
 */

static void DisplayHistogram(int counts[])
{
    int i, j;

    for (i = 0; i < NRanges; i++) {
        printf("%3d: ", i * RangeSize);
        for (j = 0; j < counts[i]; j++) {
            printf("*");
        }
        printf("\n");
    }
}
