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
 * Value that marks the end of the input list.
 */

#define Sentinel 0

/* Main program */

int main(void)
{
    int value, largest;
    bool empty;

    printf("This program finds the largest integer in a list.\n");
    printf("Enter %d to signal the end of the list.\n", Sentinel);
    empty = TRUE;
    largest = 0;
    while (TRUE) {
        printf(" ? ");
        value = GetInteger();
        if (value == Sentinel) break;
        if (empty || value > largest) largest = value;
        empty = FALSE;
    }
    if (empty) {
        printf("The list is empty\n");
    } else {
        printf("The largest value is %d\n", largest);
    }
    return 0;
}
