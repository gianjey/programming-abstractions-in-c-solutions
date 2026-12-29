/*
 * File: ex02.c
 * ------------
 * Chapter 8, programming exercise 2.
 *
 * This program has the same behavior as the one in exercise 1 (it
 * reads integers up to a sentinel 0 and displays them in reverse
 * order) but uses neither an array nor the stack abstraction.  The
 * work is done by a recursive function that reads one value, calls
 * itself to process the rest of the list and displays its own value
 * only after that call returns.
 *
 * Where are the earlier input values stored?  Each call to
 * ReverseInput has its own local variable, value, which lives in
 * the stack frame of that call.  While the user is typing the
 * list, one frame per value already entered is waiting on the
 * run-time (control) stack of the program for its recursive call
 * to return.  The stack is therefore still there: the explicit
 * stack ADT of exercise 1 has simply been replaced by the stack of
 * frames that the system maintains to implement function calls.
 * When the sentinel is read the calls return in the opposite order
 * from the one in which they were made, which is what reverses the
 * list.  The list is displayed after the heading because the
 * heading is printed by the deepest call, when it sees the
 * sentinel.
 */

#include <stdio.h>
#include "genlib.h"
#include "simpio.h"

/*
 * Constant: Sentinel
 * ------------------
 * Input value that marks the end of the list.
 */

#define Sentinel 0

/* Private function prototypes */

static void ReverseInput(void);

/* Main program */

int main(void)
{
    printf("Enter a list of integers, ending with %d:\n", Sentinel);
    ReverseInput();
    return (0);
}

/*
 * Function: ReverseInput
 * Usage: ReverseInput();
 * ----------------------
 * Reads integers from the console up to the sentinel and displays
 * them in reverse order.  If the value read is the sentinel, the
 * input is complete and the function displays the heading of the
 * output.  Otherwise it first lets a recursive call handle all the
 * values that follow, which are displayed before this one, and then
 * displays the value it read.
 */

static void ReverseInput(void)
{
    int value;

    printf("> ");
    value = GetInteger();
    if (value == Sentinel) {
        printf("Those integers in reverse order are:\n");
    } else {
        ReverseInput();
        printf("  %d\n", value);
    }
}
