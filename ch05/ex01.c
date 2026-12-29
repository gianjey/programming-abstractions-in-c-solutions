/*
 * File: ex01.c
 * ------------
 * Chapter 5, exercise 1.  This program defines the recursive
 * function NHanoiMoves(n), which computes the number of single
 * disk moves needed to solve the Tower of Hanoi puzzle with n
 * disks, and displays the result for a value read from the user.
 */

#include <stdio.h>
#include "genlib.h"
#include "simpio.h"

/*
 * Constant: MaxDisks
 * ------------------
 * The largest tower whose move count (2^n - 1) fits in a 32-bit int.
 */

#define MaxDisks 30

/* Private function prototypes */

static int NHanoiMoves(int n);

/* Main program */

int main(void)
{
    int n;

    printf("This program counts the moves in the Tower of Hanoi.\n");
    printf("Enter number of disks: ");
    n = GetInteger();
    if (n < 0 || n > MaxDisks) {
        Error("The number of disks must be between 0 and %d", MaxDisks);
    }
    printf("NHanoiMoves(%d) = %d\n", n, NHanoiMoves(n));
    return (0);
}

/*
 * Function: NHanoiMoves
 * Usage: count = NHanoiMoves(n);
 * ------------------------------
 * This function returns the number of individual moves needed to
 * transfer a tower of n disks.  The structure mirrors MoveTower:
 * an empty tower needs no moves; otherwise the solution moves the
 * top n - 1 disks out of the way, moves the bottom disk (one move),
 * and then moves the n - 1 disks back on top of it.  The two
 * subtowers have the same size, so their count is computed once
 * and doubled, which keeps the running time proportional to n.
 */

static int NHanoiMoves(int n)
{
    if (n == 0) {
        return (0);
    } else {
        return (2 * NHanoiMoves(n - 1) + 1);
    }
}
