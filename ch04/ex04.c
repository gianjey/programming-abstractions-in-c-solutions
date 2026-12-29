/*
 * File: ex04.c
 * ------------
 * Chapter 4, programming exercise 4.
 * This program lists the first terms of the Fibonacci sequence
 * using an iterative implementation of the function Fib.
 */

#include <stdio.h>
#include "genlib.h"

/*
 * Constants
 * ---------
 * MinIndex -- Index of the first term to display
 * MaxIndex -- Index of the last term to display
 */

#define MinIndex  0
#define MaxIndex 20

/* Private function prototypes */

static int Fib(int n);

/* Main program */

int main(void)
{
    int i;

    printf("This program lists the Fibonacci sequence.\n");
    for (i = MinIndex; i <= MaxIndex; i++) {
        printf("Fib(%d)", i);
        if (i < 10) printf(" ");
        printf(" = %4d\n", Fib(i));
    }
    return 0;
}

/*
 * Function: Fib
 * Usage: t = Fib(n);
 * ------------------
 * Returns the nth term of the Fibonacci sequence, in which
 * Fib(0) is 0, Fib(1) is 1 and every later term is the sum of
 * the two before it.  This version is iterative.  The variables
 * current and next always hold two consecutive terms, Fib(i) and
 * Fib(i + 1); each cycle of the loop moves the pair one step
 * along the sequence, so after n cycles current is Fib(n).
 */

static int Fib(int n)
{
    int i, current, next, sum;

    current = 0;
    next = 1;
    for (i = 0; i < n; i++) {
        sum = current + next;
        current = next;
        next = sum;
    }
    return (current);
}
