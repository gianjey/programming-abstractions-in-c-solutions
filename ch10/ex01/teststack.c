/*
 * File: teststack.c
 * -----------------
 * Chapter 10, exercise 1.
 *
 * Test program for the block-list implementation of stack.h.
 * It first repeats the example of the exercise (the integers
 * 1 to 9), then compares the stack, operation by operation,
 * with a simple array used as a reference while a long random
 * sequence of pushes and pops is applied.
 */

#include <stdio.h>
#include "genlib.h"
#include "random.h"
#include "stack.h"

#define MaxReference 5000
#define NOperations 200000

/* Private function prototypes */

static void DisplayStack(stackADT stack);
static void RandomTest(void);

/* Main program */

int main(void)
{
    stackADT stack;
    int i;

    stack = NewStack();
    printf("Empty: %s, depth %d\n",
           StackIsEmpty(stack) ? "yes" : "no", StackDepth(stack));
    for (i = 1; i <= 9; i++) {
        Push(stack, i);
    }
    printf("After pushing 1 to 9: depth %d, full: %s\n",
           StackDepth(stack), StackIsFull(stack) ? "yes" : "no");
    DisplayStack(stack);
    printf("Pop:");
    for (i = 0; i < 6; i++) {
        printf(" %d", Pop(stack));
    }
    printf("\n");
    DisplayStack(stack);
    Push(stack, 10);
    Push(stack, 11);
    DisplayStack(stack);
    printf("Pop:");
    while (!StackIsEmpty(stack)) {
        printf(" %d", Pop(stack));
    }
    printf("\n");
    DisplayStack(stack);
    FreeStack(stack);
    RandomTest();
    return (0);
}

/*
 * Function: DisplayStack
 * Usage: DisplayStack(stack);
 * ---------------------------
 * Lists the stack from the top down using GetStackElement.
 */

static void DisplayStack(stackADT stack)
{
    int i;

    printf("Stack (top first):");
    for (i = 0; i < StackDepth(stack); i++) {
        printf(" %d", GetStackElement(stack, i));
    }
    printf("\n");
}

/*
 * Function: RandomTest
 * Usage: RandomTest();
 * --------------------
 * Applies NOperations random pushes and pops to a stack and to
 * a reference array, checking the popped values, the depth and
 * randomly chosen elements after every step.  The mix of
 * operations changes periodically so that the stack both grows
 * over many blocks and empties completely.
 */

static void RandomTest(void)
{
    static int reference[MaxReference];
    stackADT stack;
    int i, n, depth, errors;
    double pushChance;

    Randomize();
    stack = NewStack();
    n = errors = 0;
    pushChance = 0.6;
    for (i = 0; i < NOperations; i++) {
        if (i % 5000 == 0) pushChance = RandomReal(0.3, 0.7);
        if (n < MaxReference && (n == 0 || RandomChance(pushChance))) {
            reference[n++] = i;
            Push(stack, i);
        } else {
            if (Pop(stack) != reference[--n]) errors++;
        }
        if (StackDepth(stack) != n) errors++;
        if (StackIsEmpty(stack) != (n == 0)) errors++;
        if (n > 0) {
            depth = RandomInteger(0, n - 1);
            if (GetStackElement(stack, depth) != reference[n - 1 - depth]) {
                errors++;
            }
        }
    }
    while (n > 0) {
        if (Pop(stack) != reference[--n]) errors++;
    }
    if (!StackIsEmpty(stack)) errors++;
    FreeStack(stack);
    printf("Random test: %d operations, %d errors\n", NOperations, errors);
}
