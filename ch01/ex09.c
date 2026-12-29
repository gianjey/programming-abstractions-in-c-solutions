/*
 * File: ex09.c
 * ------------
 * Chapter 1, exercise 9.
 * This program defines the function Round, which rounds a
 * floating-point number to the nearest integer, and tests it:
 * first on a fixed table of values that cover the interesting
 * cases, then on values typed by the user.
 */

#include <stdio.h>
#include "genlib.h"
#include "simpio.h"

/* Private function prototypes */

static int Round(double x);
static void ShowRound(double x);

/* Main program */

int main(void)
{
    double x;

    printf("This program tests the Round function.\n");
    ShowRound(0);
    ShowRound(0.4);
    ShowRound(0.5);
    ShowRound(4.49999);
    ShowRound(4.5);
    ShowRound(4.99999);
    ShowRound(7);
    ShowRound(-0.4);
    ShowRound(-0.5);
    ShowRound(-4.49999);
    ShowRound(-4.5);
    ShowRound(-4.99999);
    ShowRound(-7);
    printf("Now enter your own values (0 to stop).\n");
    while (TRUE) {
        printf(" ? ");
        x = GetReal();
        if (x == 0) break;
        ShowRound(x);
    }
    return 0;
}

/*
 * Function: Round
 * Usage: n = Round(x);
 * --------------------
 * Returns the integer nearest to x.  Conversion to int truncates
 * toward zero, so the function adds 0.5 to a positive value and
 * subtracts 0.5 from a negative one before converting.  A value
 * that lies exactly halfway is therefore rounded away from zero.
 */

static int Round(double x)
{
    if (x < 0) {
        return ((int) (x - 0.5));
    } else {
        return ((int) (x + 0.5));
    }
}

/*
 * Function: ShowRound
 * Usage: ShowRound(x);
 * --------------------
 * Displays x, its truncated value and its rounded value.
 */

static void ShowRound(double x)
{
    printf("x = %9.5f   (int) x = %2d   Round(x) = %2d\n",
           x, (int) x, Round(x));
}
