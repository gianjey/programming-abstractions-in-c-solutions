/*
 * File: reverse.c
 * ---------------
 * Chapter 8, programming exercise 1.
 *
 * This program reads a list of integers, one per line, until the
 * user enters the sentinel 0, and then displays the list in reverse
 * order.  The values are kept in a stack ADT (stack.h, with
 * stackElementT defined as int): because a stack returns its
 * elements in the opposite order from the one in which they were
 * pushed, popping until the stack is empty reverses the list.
 */

#include <stdio.h>
#include "genlib.h"
#include "simpio.h"
#include "stack.h"

/*
 * Constant: Sentinel
 * ------------------
 * Input value that marks the end of the list.
 */

#define Sentinel 0

/* Private function prototypes */

static void ReadIntegers(stackADT stack);
static void DisplayReversed(stackADT stack);

/* Main program */

int main(void)
{
    stackADT stack;

    stack = NewStack();
    printf("Enter a list of integers, ending with %d:\n", Sentinel);
    ReadIntegers(stack);
    printf("Those integers in reverse order are:\n");
    DisplayReversed(stack);
    FreeStack(stack);
    return (0);
}

/*
 * Function: ReadIntegers
 * Usage: ReadIntegers(stack);
 * ---------------------------
 * Reads integers from the console and pushes each one on the stack
 * until the sentinel appears.  The sentinel is not pushed.
 */

static void ReadIntegers(stackADT stack)
{
    int value;

    while (TRUE) {
        printf("> ");
        value = GetInteger();
        if (value == Sentinel) break;
        Push(stack, value);
    }
}

/*
 * Function: DisplayReversed
 * Usage: DisplayReversed(stack);
 * ------------------------------
 * Pops and displays every value on the stack, which leaves the
 * stack empty.
 */

static void DisplayReversed(stackADT stack)
{
    while (!StackIsEmpty(stack)) {
        printf("  %d\n", Pop(stack));
    }
}
