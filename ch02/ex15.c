/*
 * File: ex15.c
 * ------------
 * Chapter 2, programming exercise 15.
 * Implements
 *
 *     int *GetDynamicIntegerArray(int sentinel, int *pN);
 *
 * which reads integers from the user until a sentinel value appears
 * and returns them in a dynamically allocated array.  Because the
 * number of values is not known in advance, the array grows while
 * the input is being read.  The test program displays the array.
 */

#include <stdio.h>
#include "genlib.h"
#include "simpio.h"

/* Constants */

#define Sentinel     -1
#define InitialSize   4

/* Private function prototypes */

static int *GetDynamicIntegerArray(int sentinel, int *pN);

/* Main program */

int main(void)
{
    int *array;
    int i, n;

    printf("Enter the elements of the array, one per line.\n");
    printf("Use %d to signal the end of the list.\n", Sentinel);
    array = GetDynamicIntegerArray(Sentinel, &n);
    printf("The array contains %d element%s:\n", n, (n == 1) ? "" : "s");
    for (i = 0; i < n; i++) {
        printf(" %d", array[i]);
    }
    printf("\n");
    FreeBlock(array);
    return 0;
}

/*
 * Function: GetDynamicIntegerArray
 * Usage: array = GetDynamicIntegerArray(sentinel, &n);
 * ----------------------------------------------------
 * Reads integers from the user, one per line, up to the first one
 * equal to sentinel (which is not stored), and returns a pointer to
 * a heap array containing them.  The effective size of the array is
 * stored in the variable to which pN points.
 *
 * The function starts with room for InitialSize values.  Whenever
 * the array is full, it allocates a new one twice as large, copies
 * the old elements into it and frees the old one; doubling keeps
 * the total amount of copying proportional to the number of values.
 * The caller may release the result with FreeBlock.
 */

static int *GetDynamicIntegerArray(int sentinel, int *pN)
{
    int *array, *newArray;
    int i, n, size, value;

    size = InitialSize;
    array = NewArray(size, int);
    n = 0;
    while (TRUE) {
        printf(" ? ");
        value = GetInteger();
        if (value == sentinel) break;
        if (n == size) {
            size *= 2;
            newArray = NewArray(size, int);
            for (i = 0; i < n; i++) {
                newArray[i] = array[i];
            }
            FreeBlock(array);
            array = newArray;
        }
        array[n++] = value;
    }
    *pN = n;
    return (array);
}
