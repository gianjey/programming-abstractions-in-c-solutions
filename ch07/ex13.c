/*
 * File: ex13.c
 * ------------
 * Chapter 7, programming exercise 13.
 * This program implements Fib(n) in O(log N) time.  It relies on
 * the fact that the nth Fibonacci number is the integer closest to
 *
 *      phi^n / sqrt(5)
 *
 * where phi = (1 + sqrt(5)) / 2 is the golden ratio, and it
 * computes the power with the O(log N) RaiseToPower function from
 * exercise 1.  The main program verifies the result empirically
 * against the traditional iterative implementation for every n
 * whose Fibonacci number fits in an int.  The proof by induction
 * of the closed-form formula is in ex13.md.
 */

#include <stdio.h>
#include <math.h>
#include "genlib.h"

/*
 * Constant: MaxFibIndex
 * ---------------------
 * Fib(46) = 1836311903 is the largest Fibonacci number that fits
 * in a 32-bit int.
 */

#define MaxFibIndex 46

/* Function prototypes */

int Fib(int n);
double RaiseToPower(double x, int n);
static int IterativeFib(int n);

/* Main program */

int main(void)
{
    int n, fast, slow, mismatches;

    mismatches = 0;
    printf("  n       Fib(n)   iterative\n");
    for (n = 0; n <= MaxFibIndex; n++) {
        fast = Fib(n);
        slow = IterativeFib(n);
        printf("%3d  %11d %11d%s\n", n, fast, slow,
               (fast == slow) ? "" : "   <-- MISMATCH");
        if (fast != slow) mismatches++;
    }
    printf("Values checked: %d, mismatches: %d\n",
           MaxFibIndex + 1, mismatches);
    return (0);
}

/*
 * Function: Fib
 * Usage: f = Fib(n);
 * ------------------
 * This function returns the nth Fibonacci number, where Fib(0)
 * is 0 and Fib(1) is 1.  The value is computed by rounding
 * phi^n / sqrt(5) to the nearest integer.  The only part of the
 * computation whose cost depends on n is the call to RaiseToPower,
 * which runs in O(log N) time.  The result is exact as long as it
 * fits in an int, because a double holds far more significant
 * digits than such a value needs.
 */

int Fib(int n)
{
    double phi, root5;

    if (n < 0) Error("Fib: argument must not be negative");
    root5 = sqrt(5.0);
    phi = (1 + root5) / 2;
    return ((int) floor(RaiseToPower(phi, n) / root5 + 0.5));
}

/*
 * Function: RaiseToPower
 * Usage: y = RaiseToPower(x, n);
 * ------------------------------
 * This function returns x raised to the nonnegative integer power
 * n.  It is the divide-and-conquer implementation from exercise 1:
 * the function computes the power for half the exponent once,
 * squares it, and multiplies by x again if n is odd.
 */

double RaiseToPower(double x, int n)
{
    double half;

    if (n == 0) return (1.0);
    half = RaiseToPower(x, n / 2);
    if (n % 2 == 0) {
        return (half * half);
    } else {
        return (x * half * half);
    }
}

/*
 * Function: IterativeFib
 * Usage: f = IterativeFib(n);
 * ---------------------------
 * This function returns the nth Fibonacci number by generating
 * the terms of the sequence one after another, which takes O(N)
 * time.  It is used only to check the results of Fib.
 */

static int IterativeFib(int n)
{
    int i, t1, t2, tmp;

    t1 = 0;
    t2 = 1;
    for (i = 0; i < n; i++) {
        tmp = t1 + t2;
        t1 = t2;
        t2 = tmp;
    }
    return (t1);
}
