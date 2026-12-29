/*
 * File: stack.h
 * -------------
 * Interface for a stack of characters.  The function names
 * follow the stack.h interface of Chapter 8 of the book, with
 * stackElementT defined as char as the two-stack buffer of
 * Chapter 9 requires; the text of this file is my own.
 */

#ifndef _stack_h
#define _stack_h

#include "genlib.h"

/*
 * Type: stackElementT
 * -------------------
 * Type of the values stored in the stack.
 */

typedef char stackElementT;

/*
 * Type: stackADT
 * --------------
 * Abstract type of a stack.
 */

typedef struct stackCDT *stackADT;

/*
 * Functions: NewStack, FreeStack
 * Usage: stack = NewStack();
 *        FreeStack(stack);
 * ------------------------------
 * Allocate an empty stack and release a stack.
 */

stackADT NewStack(void);
void FreeStack(stackADT stack);

/*
 * Functions: Push, Pop
 * Usage: Push(stack, element);
 *        element = Pop(stack);
 * ----------------------------
 * Push adds an element on top of the stack; Pop removes the top
 * element and returns it.  Popping an empty stack is an error.
 */

void Push(stackADT stack, stackElementT element);
stackElementT Pop(stackADT stack);

/*
 * Functions: StackIsEmpty, StackIsFull
 * Usage: if (StackIsEmpty(stack)) . . .
 * -------------------------------------
 * Test whether the stack is empty or full.  This implementation
 * grows on demand, so StackIsFull always returns FALSE.
 */

bool StackIsEmpty(stackADT stack);
bool StackIsFull(stackADT stack);

/*
 * Function: StackDepth
 * Usage: depth = StackDepth(stack);
 * ---------------------------------
 * Returns the number of elements in the stack.
 */

int StackDepth(stackADT stack);

/*
 * Function: GetStackElement
 * Usage: element = GetStackElement(stack, index);
 * -----------------------------------------------
 * Returns, without removing it, the element at the given
 * distance from the top: index 0 is the top of the stack and
 * index StackDepth(stack) - 1 is the bottom.
 */

stackElementT GetStackElement(stackADT stack, int index);

#endif
