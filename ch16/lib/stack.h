/*
 * File: stack.h
 * -------------
 * Support module for the Chapter 16 solutions.  The interface follows
 * the stack.h interface of Chapter 8 of the book, with elements of
 * type void *.
 */

#ifndef _stack_h
#define _stack_h

#include "genlib.h"

typedef void *stackElementT;

typedef struct stackCDT *stackADT;

/*
 * Functions: NewStack, FreeStack
 * ------------------------------
 * These functions create an empty stack and free a stack.
 */

stackADT NewStack(void);
void FreeStack(stackADT stack);

/*
 * Functions: Push, Pop
 * --------------------
 * Push adds an element on top of the stack; Pop removes the top
 * element and returns it (it is an error to pop an empty stack).
 */

void Push(stackADT stack, stackElementT element);
stackElementT Pop(stackADT stack);

/*
 * Functions: StackIsEmpty, StackIsFull, StackDepth
 * ------------------------------------------------
 * StackIsEmpty tests for an empty stack; StackIsFull always returns
 * FALSE because the stack grows as needed; StackDepth returns the
 * number of elements.
 */

bool StackIsEmpty(stackADT stack);
bool StackIsFull(stackADT stack);
int StackDepth(stackADT stack);

/*
 * Function: GetStackElement
 * -------------------------
 * Returns the element at the given depth without removing it; the
 * top of the stack has index 0.
 */

stackElementT GetStackElement(stackADT stack, int index);

#endif
