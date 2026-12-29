/*
 * File: stack.c
 * -------------
 * Implementation of the stack.h interface.  The elements are kept
 * in a dynamic array that doubles its capacity whenever it fills
 * up, which is the strategy the book describes when it improves
 * its first, fixed-size implementation.
 */

#include <stdio.h>
#include "genlib.h"
#include "stack.h"

/*
 * Constant: InitialStackSize
 * --------------------------
 * Number of elements allocated for a new stack.
 */

#define InitialStackSize 16

/*
 * Type: stackCDT
 * --------------
 * Concrete representation of a stack: the array of elements, the
 * number of elements in use and the allocated capacity.  The bottom
 * of the stack is elements[0]; the top is elements[count - 1].
 */

struct stackCDT {
    stackElementT *elements;
    int count;
    int size;
};

/* Private function prototypes */

static void ExpandStack(stackADT stack);

/* Exported entries */

stackADT NewStack(void)
{
    stackADT stack;

    stack = New(stackADT);
    stack->elements = NewArray(InitialStackSize, stackElementT);
    stack->count = 0;
    stack->size = InitialStackSize;
    return (stack);
}

void FreeStack(stackADT stack)
{
    FreeBlock(stack->elements);
    FreeBlock(stack);
}

void Push(stackADT stack, stackElementT element)
{
    if (stack->count == stack->size) ExpandStack(stack);
    stack->elements[stack->count++] = element;
}

stackElementT Pop(stackADT stack)
{
    if (StackIsEmpty(stack)) Error("Pop of an empty stack");
    return (stack->elements[--stack->count]);
}

bool StackIsEmpty(stackADT stack)
{
    return (stack->count == 0);
}

bool StackIsFull(stackADT stack)
{
    return (FALSE);
}

int StackDepth(stackADT stack)
{
    return (stack->count);
}

stackElementT GetStackElement(stackADT stack, int index)
{
    if (index < 0 || index >= stack->count) {
        Error("Non-existent stack element");
    }
    return (stack->elements[stack->count - index - 1]);
}

/* Private functions */

/*
 * Function: ExpandStack
 * Usage: ExpandStack(stack);
 * --------------------------
 * Doubles the capacity of the stack by allocating a larger array,
 * copying the old elements into it and freeing the old array.
 */

static void ExpandStack(stackADT stack)
{
    stackElementT *array;
    int i, newSize;

    newSize = stack->size * 2;
    array = NewArray(newSize, stackElementT);
    for (i = 0; i < stack->count; i++) {
        array[i] = stack->elements[i];
    }
    FreeBlock(stack->elements);
    stack->elements = array;
    stack->size = newSize;
}
