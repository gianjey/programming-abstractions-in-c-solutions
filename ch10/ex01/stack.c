/*
 * File: stack.c
 * -------------
 * Chapter 10, exercise 1.
 *
 * Implementation of the stack.h interface in which the stack
 * is a linked list of blocks, each holding a fixed array of
 * BlockSize elements.  Compared with one cell per element, the
 * cost of the link pointers is divided by BlockSize.
 *
 * Design decisions:
 *
 * o The chain starts with the block that contains the top of
 *   the stack; every block after it is completely full.  A
 *   block is filled from index 0 upward, so in the first block
 *   the top element is at index (used - 1).
 *
 * o The stackCDT record holds the pointer to the chain, the
 *   number of elements used in the first block and the total
 *   depth, so that StackDepth runs in constant time.
 *
 * o A new block is pushed on the front of the chain when the
 *   first block is full (or when there is none).  When Pop
 *   empties the first block, the block leaves the chain but is
 *   kept as a single spare, and Push reuses it.  This avoids
 *   an allocation and a release on every operation when a
 *   client pushes and pops across a block boundary.  At most
 *   one spare block exists; a second one is freed at once.
 */

#include <stdio.h>
#include "genlib.h"
#include "stack.h"

/*
 * Constant: BlockSize
 * -------------------
 * The number of elements in a block.  The value 4 matches the
 * diagram of the exercise; a real client would use more.
 */

#define BlockSize 4

/*
 * Type: blockT
 * ------------
 * One block of the chain.
 */

typedef struct blockT {
    struct blockT *link;
    stackElementT elements[BlockSize];
} blockT;

/*
 * Type: stackCDT
 * --------------
 * start  -- first block of the chain (NULL for an empty stack)
 * used   -- number of elements stored in the first block
 * depth  -- total number of elements
 * spare  -- one unused block kept for the next Push, or NULL
 */

struct stackCDT {
    blockT *start;
    int used;
    int depth;
    blockT *spare;
};

/* Exported entries */

stackADT NewStack(void)
{
    stackADT stack;

    stack = New(stackADT);
    stack->start = NULL;
    stack->used = 0;
    stack->depth = 0;
    stack->spare = NULL;
    return (stack);
}

void FreeStack(stackADT stack)
{
    blockT *bp, *next;

    for (bp = stack->start; bp != NULL; bp = next) {
        next = bp->link;
        FreeBlock(bp);
    }
    if (stack->spare != NULL) FreeBlock(stack->spare);
    FreeBlock(stack);
}

void Push(stackADT stack, stackElementT element)
{
    blockT *bp;

    if (stack->start == NULL || stack->used == BlockSize) {
        if (stack->spare != NULL) {
            bp = stack->spare;
            stack->spare = NULL;
        } else {
            bp = New(blockT *);
        }
        bp->link = stack->start;
        stack->start = bp;
        stack->used = 0;
    }
    stack->start->elements[stack->used++] = element;
    stack->depth++;
}

stackElementT Pop(stackADT stack)
{
    stackElementT result;
    blockT *bp;

    if (StackIsEmpty(stack)) Error("Pop: the stack is empty");
    bp = stack->start;
    result = bp->elements[--stack->used];
    stack->depth--;
    if (stack->used == 0) {
        stack->start = bp->link;
        if (stack->start != NULL) stack->used = BlockSize;
        if (stack->spare == NULL) {
            stack->spare = bp;
        } else {
            FreeBlock(bp);
        }
    }
    return (result);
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

/*
 * Implementation notes: GetStackElement
 * -------------------------------------
 * The first block holds the elements at depths 0 to used - 1.
 * If the requested depth is beyond them, the function skips
 * whole blocks, each of which accounts for BlockSize elements.
 */

stackElementT GetStackElement(stackADT stack, int depth)
{
    blockT *bp;
    int n;

    if (depth < 0 || depth >= stack->depth) {
        Error("GetStackElement: depth out of range");
    }
    bp = stack->start;
    n = stack->used;
    while (depth >= n) {
        depth -= n;
        bp = bp->link;
        n = BlockSize;
    }
    return (bp->elements[n - 1 - depth]);
}
