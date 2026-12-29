/*
 * File: ex11.c
 * ------------
 * Chapter 2, programming exercise 11.
 * Implements IndexArray(n), which returns a dynamically allocated
 * array of n integers in which every element holds its own index.
 * The test program asks for n and displays the array.
 */

#include <stdio.h>
#include "genlib.h"
#include "simpio.h"

/* Private function prototypes */

static int *IndexArray(int n);

/* Main program */

int main(void)
{
    int *ip;
    int i, n;

    printf("Number of elements: ");
    n = GetInteger();
    ip = IndexArray(n);
    for (i = 0; i < n; i++) {
        printf(" %d", ip[i]);
    }
    printf("\n");
    FreeBlock(ip);
    return 0;
}

/*
 * Function: IndexArray
 * Usage: ip = IndexArray(n);
 * --------------------------
 * Allocates an array of n integers in the heap, sets each element
 * to its index (0, 1, 2, ..., n - 1) and returns a pointer to the
 * first element.  The caller may release the array with FreeBlock.
 * A negative n is an error.  When n is 0 the function still asks
 * for room for one element, because a request for zero bytes is
 * not guaranteed to produce a usable pointer.
 */

static int *IndexArray(int n)
{
    int *array;
    int i;

    if (n < 0) Error("IndexArray: the size cannot be negative");
    array = NewArray((n == 0) ? 1 : n, int);
    for (i = 0; i < n; i++) {
        array[i] = i;
    }
    return (array);
}
