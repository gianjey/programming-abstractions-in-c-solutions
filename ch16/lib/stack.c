/*
 * File: stack.c
 * -------------
 * Implementation of the stack.h interface, written for this
 * repository.  The stack is a singly linked chain of frames that
 * starts with the most recently pushed element, so Push and Pop work
 * at the front of the chain in constant time and the stack is never
 * full.  The number of elements is kept in the header.
 */

#include <stdio.h>
#include "genlib.h"
#include "stack.h"

/*
 * Type: frameT
 * ------------
 * One element together with a pointer to the frame under it.
 */

typedef struct frameT {
    stackElementT item;
    struct frameT *under;
} frameT;

struct stackCDT {
    frameT *top;
    int height;
};

stackADT NewStack(void)
{
    stackADT stack;

    stack = New(stackADT);
    stack->top = NULL;
    stack->height = 0;
    return (stack);
}

void FreeStack(stackADT stack)
{
    while (stack->height > 0) {
        (void) Pop(stack);
    }
    FreeBlock(stack);
}

void Push(stackADT stack, stackElementT element)
{
    frameT *frame;

    frame = New(frameT *);
    frame->item = element;
    frame->under = stack->top;
    stack->top = frame;
    stack->height++;
}

stackElementT Pop(stackADT stack)
{
    frameT *frame;
    stackElementT item;

    frame = stack->top;
    if (frame == NULL) Error("Pop: the stack has no elements");
    item = frame->item;
    stack->top = frame->under;
    stack->height--;
    FreeBlock(frame);
    return (item);
}

bool StackIsEmpty(stackADT stack)
{
    return (stack->height == 0);
}

bool StackIsFull(stackADT stack)
{
    return (FALSE);
}

int StackDepth(stackADT stack)
{
    return (stack->height);
}

/*
 * Implementation notes: GetStackElement
 * -------------------------------------
 * Index 0 is the top of the stack, so the function steps down the
 * chain index times.
 */

stackElementT GetStackElement(stackADT stack, int index)
{
    frameT *frame;

    if (index < 0 || index >= stack->height) {
        Error("GetStackElement: index %d is outside the stack", index);
    }
    frame = stack->top;
    while (index-- > 0) {
        frame = frame->under;
    }
    return (frame->item);
}
