/*
 * File: stack.c
 * -------------
 * Implementation of the stack.h interface.  The elements are kept
 * in a dynamic array that doubles its capacity whenever it fills
 * up, which is the strategy the book describes when it improves
 * its first, fixed-size implementation.  The code never looks
 * inside an element, so it works unchanged for any definition of
 * stackElementT.
 */

#include <stdio.h>
#include <string.h>
#include "genlib.h"
#include "stack.h"

/*
 * Constant: StartingCapacity
 * --------------------------
 * Number of elements for which a new stack has room.
 */

#define StartingCapacity 16

/*
 * Type: stackCDT
 * --------------
 * Concrete representation of a stack: the array of elements, the
 * number of elements in use and the number for which the array has
 * room.  The bottom of the stack is items[0]; the top is
 * items[depth - 1].
 */

struct stackCDT {
    stackElementT *items;
    int depth;
    int capacity;
};

/* Private function prototypes */

static void DoubleCapacity(stackADT stack);

/* Exported entries */

stackADT NewStack(void)
{
    stackADT stack;

    stack = New(stackADT);
    stack->depth = 0;
    stack->capacity = StartingCapacity;
    stack->items = NewArray(stack->capacity, stackElementT);
    return (stack);
}

void FreeStack(stackADT stack)
{
    FreeBlock(stack->items);
    FreeBlock(stack);
}

void Push(stackADT stack, stackElementT element)
{
    if (stack->depth >= stack->capacity) DoubleCapacity(stack);
    stack->items[stack->depth] = element;
    stack->depth++;
}

stackElementT Pop(stackADT stack)
{
    if (stack->depth == 0) Error("Pop: the stack is empty");
    stack->depth--;
    return (stack->items[stack->depth]);
}

bool StackIsEmpty(stackADT stack)
{
    return (stack->depth == 0);
}

bool StackIsFull(stackADT stack)
{
    return (FALSE);
}

int StackDepth(stackADT stack)
{
    return (stack->depth);
}

stackElementT GetStackElement(stackADT stack, int index)
{
    int top;

    top = stack->depth - 1;
    if (index < 0 || index > top) {
        Error("GetStackElement: there is no element at index %d", index);
    }
    return (stack->items[top - index]);
}

/* Private functions */

/*
 * Function: DoubleCapacity
 * Usage: DoubleCapacity(stack);
 * -----------------------------
 * Moves the elements of the stack into a new array twice as large
 * as the current one and releases the old array.
 */

static void DoubleCapacity(stackADT stack)
{
    stackElementT *larger;

    larger = NewArray(2 * stack->capacity, stackElementT);
    memcpy(larger, stack->items, stack->depth * sizeof(stackElementT));
    FreeBlock(stack->items);
    stack->items = larger;
    stack->capacity *= 2;
}
