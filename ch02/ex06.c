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

static int ReadValueList(int array[], int max);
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
    n = ReadValueList(scores, MaxElements);
    CountRanges(scores, n, counts);
    DisplayHistogram(counts);
    return 0;
}

/*
 * Function: ReadValueList
 * Usage: n = ReadValueList(array, max);
 * -------------------------------------
 * Stores in array the values typed by the user and returns how
 * many there are.  The list ends at the first value equal to
 * Sentinel.  A value that the histogram has no line for (below
 * MinValue or above MaxValue) is not stored: the user is told so
 * and asked again.  More than max accepted values is an error.
 */

static int ReadValueList(int array[], int max)
{
    int count, item;

    count = 0;
    for (;;) {
        printf(" ? ");
        item = GetInteger();
        if (item == Sentinel) return (count);
        if (item >= MinValue && item <= MaxValue) {
            if (count >= max) {
                Error("The list cannot hold more than %d values", max);
            }
            array[count] = item;
            count++;
        } else {
            printf("That value is out of range.  Try again.\n");
        }
    }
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
