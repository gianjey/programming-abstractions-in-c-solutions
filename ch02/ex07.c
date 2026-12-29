/*
 * File: ex07.c
 * ------------
 * Chapter 2, programming exercise 7.
 * The histogram program of exercise 6, changed so that the
 * histogram is drawn upright: the columns of asterisks grow upward
 * from a bottom line that carries the lower bound of each range.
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
static void DisplayVerticalHistogram(int counts[]);
static int ColumnWidth(int range);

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
    DisplayVerticalHistogram(counts);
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
 * Function: DisplayVerticalHistogram
 * Usage: DisplayVerticalHistogram(counts);
 * ----------------------------------------
 * Displays the histogram from the top down.  The height of the
 * picture is the largest count.  On the row for level, a column
 * gets an asterisk if its count reaches that level and a blank
 * otherwise; either one is printed right aligned in the width of
 * the column, so that it stands above the last digit of the label.
 * The last line holds the labels.
 */

static void DisplayVerticalHistogram(int counts[])
{
    int i, level, height;

    height = 0;
    for (i = 0; i < NRanges; i++) {
        if (counts[i] > height) height = counts[i];
    }
    for (level = height; level >= 1; level--) {
        for (i = 0; i < NRanges; i++) {
            printf("%*s", ColumnWidth(i), (counts[i] >= level) ? "*" : " ");
        }
        printf("\n");
    }
    for (i = 0; i < NRanges; i++) {
        printf("%*d", ColumnWidth(i), i * RangeSize);
    }
    printf("\n");
}

/*
 * Function: ColumnWidth
 * Usage: width = ColumnWidth(range);
 * ----------------------------------
 * Returns the number of character positions used by the column of
 * the given range: a separating blank plus the digits of the label,
 * which are two except for the three-digit label 100.  (The label 0
 * is padded to two positions to keep the columns evenly spaced.)
 */

static int ColumnWidth(int range)
{
    return ((range * RangeSize >= 100) ? 4 : 3);
}
