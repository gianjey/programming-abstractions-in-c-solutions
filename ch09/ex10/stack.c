/*
 * File: stack.c
 * -------------
 * Implementation of the stack.h interface, written for this
 * repository.  The characters are stored in a heap array that is
 * replaced by a larger one each time it fills up, so a stack is
 * never full.
 */

#include <stdio.h>
#include <string.h>
#include "genlib.h"
#include "stack.h"

/*
 * Constants: FirstLimit, GrowthFactor
 * -----------------------------------
 * A new stack has room for FirstLimit elements; every time the
 * room is exhausted it is multiplied by GrowthFactor.
 */

#define FirstLimit 8
#define GrowthFactor 2

/*
 * Type: stackCDT
 * --------------
 * store is the array of elements and limit the number of
 * elements it has room for.  height is the number of elements on
 * the stack: store[0] is the bottom one and store[height - 1]
 * the top one.
 */

struct stackCDT {
    stackElementT *store;
    int height;
    int limit;
};

/* Private function prototypes */

static void Enlarge(stackADT stack);

/* Exported entries */

stackADT NewStack(void)
{
    stackADT stack;

    stack = New(stackADT);
    stack->limit = FirstLimit;
    stack->height = 0;
    stack->store = NewArray(stack->limit, stackElementT);
    return (stack);
}

void FreeStack(stackADT stack)
{
    FreeBlock(stack->store);
    FreeBlock(stack);
}

void Push(stackADT stack, stackElementT element)
{
    if (stack->height >= stack->limit) Enlarge(stack);
    stack->store[stack->height] = element;
    stack->height++;
}

stackElementT Pop(stackADT stack)
{
    if (stack->height < 1) Error("Pop: there is nothing on the stack");
    stack->height--;
    return (stack->store[stack->height]);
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
 * The index counts from the top of the stack and the array from
 * the bottom, so the two positions always add up to height - 1.
 */

stackElementT GetStackElement(stackADT stack, int index)
{
    int slot;

    slot = stack->height - 1 - index;
    if (slot < 0 || slot >= stack->height) {
        Error("GetStackElement: index %d is outside the stack", index);
    }
    return (stack->store[slot]);
}

/* Private functions */

/*
 * Function: Enlarge
 * Usage: Enlarge(stack);
 * ----------------------
 * Replaces the array of the stack with one GrowthFactor times
 * larger that holds the same elements.
 */

static void Enlarge(stackADT stack)
{
    stackElementT *bigger;

    stack->limit *= GrowthFactor;
    bigger = NewArray(stack->limit, stackElementT);
    memcpy(bigger, stack->store, stack->height * sizeof(stackElementT));
    FreeBlock(stack->store);
    stack->store = bigger;
}
