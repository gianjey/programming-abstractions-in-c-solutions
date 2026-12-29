/*
 * File: stack.h
 * -------------
 * Chapter 10, exercise 1.
 *
 * This interface follows the stack.h interface of the book
 * (same type and function names).  The element type is int
 * here so that the test program can reproduce the example of
 * the exercise; it can be changed by editing one line.
 */

#ifndef _stack_h
#define _stack_h

#include "genlib.h"

/*
 * Type: stackElementT
 * -------------------
 * The type of the values stored in the stack.
 */

typedef int stackElementT;

/*
 * Type: stackADT
 * --------------
 * The abstract type of a stack.
 */

typedef struct stackCDT *stackADT;

/*
 * Function: NewStack
 * Usage: stack = NewStack();
 * --------------------------
 * Creates a stack that holds no elements yet.
 */

stackADT NewStack(void);

/*
 * Function: FreeStack
 * Usage: FreeStack(stack);
 * ------------------------
 * Frees the storage of the stack.
 */

void FreeStack(stackADT stack);

/*
 * Function: Push
 * Usage: Push(stack, element);
 * ----------------------------
 * Puts element on top of the stack.
 */

void Push(stackADT stack, stackElementT element);

/*
 * Function: Pop
 * Usage: element = Pop(stack);
 * ----------------------------
 * Removes and returns the top element.  Popping an empty
 * stack is an error.
 */

stackElementT Pop(stackADT stack);

/*
 * Functions: StackIsEmpty, StackIsFull
 * Usage: if (StackIsEmpty(stack)) . . .
 *        if (StackIsFull(stack)) . . .
 * -------------------------------------
 * StackIsEmpty is TRUE when the stack holds no elements;
 * StackIsFull is TRUE when it has no room for another one.
 */

bool StackIsEmpty(stackADT stack);
bool StackIsFull(stackADT stack);

/*
 * Function: StackDepth
 * Usage: depth = StackDepth(stack);
 * ---------------------------------
 * Returns the number of elements on the stack.
 */

int StackDepth(stackADT stack);

/*
 * Function: GetStackElement
 * Usage: element = GetStackElement(stack, depth);
 * -----------------------------------------------
 * Returns the element at the given depth without changing the
 * stack.  Depth 0 is the top element; StackDepth(stack) - 1 is
 * the bottom one.  Any other depth is an error.
 */

stackElementT GetStackElement(stackADT stack, int depth);

#endif
