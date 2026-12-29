/*
 * File: ex10.c
 * ------------
 * Chapter 2, programming exercise 10.
 * Shows how a single function can hand back two results: FindRange
 * receives an array of doubles and returns its lowest and highest
 * values through two pointer parameters (call by reference).  The
 * test program reads the array and displays the range.
 */

#include <stdio.h>
#include "genlib.h"
#include "simpio.h"

/* Constants */

#define MaxElements 100
#define Sentinel     -1

/* Private function prototypes */

static void FindRange(double array[], int n, double *pMin, double *pMax);
static int GetRealArray(double array[], int max, double sentinel);

/* Main program */

int main(void)
{
    double list[MaxElements];
    double low, high;
    int n;

    printf("Enter the elements of the array, one per line.\n");
    printf("Use %d to signal the end of the list.\n", Sentinel);
    n = GetRealArray(list, MaxElements, Sentinel);
    if (n == 0) Error("The array is empty, so it has no range");
    FindRange(list, n, &low, &high);
    printf("The range of values is %g-%g\n", low, high);
    return 0;
}

/*
 * Function: FindRange
 * Usage: FindRange(array, n, &min, &max);
 * ---------------------------------------
 * Finds the lowest and the highest of the first n elements of the
 * array and stores them in the variables to which pMin and pMax
 * point.  The array must contain at least one element.
 */

static void FindRange(double array[], int n, double *pMin, double *pMax)
{
    int i;

    if (n < 1) Error("FindRange: the array is empty");
    *pMin = *pMax = array[0];
    for (i = 1; i < n; i++) {
        if (array[i] < *pMin) *pMin = array[i];
        if (array[i] > *pMax) *pMax = array[i];
    }
}

/*
 * Function: GetRealArray
 * Usage: n = GetRealArray(array, max, sentinel);
 * ----------------------------------------------
 * Reads floating-point values into the array until the sentinel
 * appears and returns the number of values stored.
 */

static int GetRealArray(double array[], int max, double sentinel)
{
    int n;
    double value;

    n = 0;
    while (TRUE) {
        printf(" ? ");
        value = GetReal();
        if (value == sentinel) break;
        if (n == max) Error("Too many input items for array");
        array[n++] = value;
    }
    return (n);
}
