/*
 * File: ex04.c
 * ------------
 * Chapter 4, programming exercise 4.
 * The exercise asks for an iterative version of the function Fib.
 * To make the result easy to compare with the recursive version,
 * the test program prints a table in the same format as the sample
 * run of the book's Fibonacci program; the code that produces it is
 * written for this repository.
 */

#include <stdio.h>
#include "genlib.h"

/*
 * Constants
 * ---------
 * LastTerm   -- Index of the last term in the table (the first is 0)
 * LabelWidth -- Columns taken by the label "Fib(n)" of each line
 */

#define LastTerm   20
#define LabelWidth  7

/* Private function prototypes */

static int Fib(int n);
static void ShowTerm(int index, int value);

/* Main program */

int main(void)
{
    int index;

    printf("This program lists the Fibonacci sequence.\n");
    index = 0;
    while (index <= LastTerm) {
        ShowTerm(index, Fib(index));
        index++;
    }
    return 0;
}

/*
 * Function: ShowTerm
 * Usage: ShowTerm(index, value);
 * ------------------------------
 * Displays one line of the table: the label "Fib(index)", padded
 * on the right to LabelWidth columns so that the equal signs of
 * one-digit and two-digit indices line up, followed by the value.
 */

static void ShowTerm(int index, int value)
{
    char label[32];

    sprintf(label, "Fib(%d)", index);
    printf("%-*s = %4d\n", LabelWidth, label, value);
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
