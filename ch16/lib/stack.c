/*
 * File: stack.c
 * -------------
 * Implementation of the stack.h interface with a dynamic array that
 * doubles when it fills up.
 */

#include <stdio.h>
#include "genlib.h"
#include "stack.h"

#define InitialStackSize 16

struct stackCDT {
    stackElementT *elements;
    int count, size;
};

stackADT NewStack(void)
{
    stackADT stack;

    stack = New(stackADT);
    stack->size = InitialStackSize;
    stack->elements = NewArray(stack->size, stackElementT);
    stack->count = 0;
    return (stack);
}

void FreeStack(stackADT stack)
{
    FreeBlock(stack->elements);
    FreeBlock(stack);
}

void Push(stackADT stack, stackElementT element)
{
    stackElementT *array;
    int i;

    if (stack->count == stack->size) {
        stack->size *= 2;
        array = NewArray(stack->size, stackElementT);
        for (i = 0; i < stack->count; i++) array[i] = stack->elements[i];
        FreeBlock(stack->elements);
        stack->elements = array;
    }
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
