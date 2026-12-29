/*
 * File: ex05.c
 * ------------
 * Chapter 1, exercise 5.
 * This program reads integers from the user until the sentinel
 * value 0 appears and then displays the largest value entered.
 * Because the largest value is initialized from the first number
 * read, the program also works for lists of negative numbers.
 */

#include <stdio.h>
#include "genlib.h"
#include "simpio.h"

/*
 * Constant: Sentinel
 * ------------------
 * The number the user types to say that the list is complete.
 */

#define Sentinel 0

/* Private function prototypes */

static int ReadList(int *pLargest);

/* Main program */

int main(void)
{
    int largest;

    printf("This program finds the largest integer in a list.\n");
    printf("Enter %d to signal the end of the list.\n", Sentinel);
    if (ReadList(&largest) == 0) {
        printf("The list is empty\n");
    } else {
        printf("The largest value is %d\n", largest);
    }
    return 0;
}

/*
 * Function: ReadList
 * Usage: count = ReadList(&largest);
 * ----------------------------------
 * Reads integers, prompting for each one, up to the sentinel and
 * returns how many were entered before it.  If there was at least
 * one, the largest of them is stored in the variable pLargest
 * points to; otherwise that variable is left alone.  The first
 * number read starts off as the largest, so nothing is assumed
 * about the sign of the values.
 */

static int ReadList(int *pLargest)
{
    int count, number;

    for (count = 0; ; count++) {
        printf(" ? ");
        number = GetInteger();
        if (number == Sentinel) return (count);
        if (count == 0 || number > *pLargest) *pLargest = number;
    }
}
