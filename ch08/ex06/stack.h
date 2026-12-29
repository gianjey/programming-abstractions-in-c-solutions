/*
 * File: stack.h
 * -------------
 * Interface to the stack abstraction used by the solutions of
 * chapter 8.  The names and prototypes follow the stack.h interface
 * presented in the book (Figure 8-1); the file itself was written
 * for this repository.  The only line that changes from one
 * exercise to the next is the definition of stackElementT.
 */

#ifndef _stack_h
#define _stack_h

#include "genlib.h"

/*
 * Type: stackElementT
 * -------------------
 * The type of the values stored in a stack.  In this copy of the
 * interface the element type is void *, the general-purpose version the book exports.
 */

typedef void *stackElementT;

/*
 * Type: stackADT
 * --------------
 * The abstract type of a stack.  The client only sees a pointer to
 * an incomplete structure; the concrete structure is defined in
 * stack.c.
 */

typedef struct stackCDT *stackADT;

/*
 * Function: NewStack
 * Usage: stack = NewStack();
 * --------------------------
 * Allocates and returns a new, empty stack.
 */

stackADT NewStack(void);

/*
 * Function: FreeStack
 * Usage: FreeStack(stack);
 * ------------------------
 * Frees the storage of the stack.  The elements themselves, if they
 * are pointers, are not freed.
 */

void FreeStack(stackADT stack);

/*
 * Function: Push
 * Usage: Push(stack, element);
 * ----------------------------
 * Adds element on top of the stack.
 */

void Push(stackADT stack, stackElementT element);

/*
 * Function: Pop
 * Usage: element = Pop(stack);
 * ----------------------------
 * Removes the top element and returns it.  Popping an empty stack
 * is reported by calling Error.
 */

stackElementT Pop(stackADT stack);

/*
 * Functions: StackIsEmpty, StackIsFull
 * Usage: if (StackIsEmpty(stack)) . . .
 *        if (StackIsFull(stack)) . . .
 * -------------------------------------
 * Test whether the stack contains no elements or cannot accept any
 * more.  This implementation grows on demand, so StackIsFull always
 * returns FALSE.
 */

bool StackIsEmpty(stackADT stack);
bool StackIsFull(stackADT stack);

/*
 * Function: StackDepth
 * Usage: depth = StackDepth(stack);
 * ---------------------------------
 * Returns the number of elements currently on the stack.
 */

int StackDepth(stackADT stack);

/*
 * Function: GetStackElement
 * Usage: element = GetStackElement(stack, index);
 * -----------------------------------------------
 * Returns, without removing it, the element at the given distance
 * from the top (index 0 is the top).  An index out of range is
 * reported by calling Error.
 */

stackElementT GetStackElement(stackADT stack, int index);

#endif
