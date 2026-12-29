/*
 * File: stack.c
 * -------------
 * Implementation of the stack.h interface with a dynamic array
 * that doubles when it becomes full.
 */

#include <stdio.h>
#include "genlib.h"
#include "stack.h"

#define InitialStackSize 8

/*
 * Type: stackCDT
 * --------------
 * elements is a dynamic array of size entries; the first count
 * are in use and the top of the stack is elements[count - 1].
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
