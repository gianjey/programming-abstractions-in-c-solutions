/*
 * File: stackbuf.c
 * ----------------
 * Chapter 9, exercise 2.  Two-stack implementation of the
 * buffer.h interface in which both stacks live in one array.
 * The before stack grows upward from the beginning of the array
 * and the after stack grows downward from its end, so the array
 * needs room for N characters only, wherever the cursor is.
 * The array is doubled when the two stacks meet.
 *
 * The cost of the operations is the same as in the two-stack
 * version of the book: insertion, deletion and single moves are
 * O(1) (insertion is O(1) on average because of the doubling),
 * the jumps to the start and to the end are O(N).
 */

#include <stdio.h>
#include "genlib.h"
#include "buffer.h"

#define InitialBufferSize 8

/*
 * Type: bufferCDT
 * ---------------
 * array has size elements.  The before stack occupies the
 * elements 0 .. nBefore-1, with its top at nBefore-1; the after
 * stack occupies size-nAfter .. size-1, with its top at
 * size-nAfter.  The free elements are those in between.
 */

struct bufferCDT {
    char *array;
    int size;
    int nBefore;
    int nAfter;
};

/* Private function prototypes */

static void ExpandBuffer(bufferADT buffer);

/* Exported entries */

bufferADT NewBuffer(void)
{
    bufferADT buffer;

    buffer = New(bufferADT);
    buffer->array = NewArray(InitialBufferSize, char);
    buffer->size = InitialBufferSize;
    buffer->nBefore = buffer->nAfter = 0;
    return (buffer);
}

void FreeBuffer(bufferADT buffer)
{
    FreeBlock(buffer->array);
    FreeBlock(buffer);
}

/*
 * Implementation notes: cursor motion
 * -----------------------------------
 * Moving the cursor pops a character from one stack and pushes
 * it on the other.  No room check is needed, because the total
 * number of characters does not change.
 */

void MoveCursorForward(bufferADT buffer)
{
    char ch;

    if (buffer->nAfter > 0) {
        ch = buffer->array[buffer->size - buffer->nAfter];
        buffer->nAfter--;
        buffer->array[buffer->nBefore++] = ch;
    }
}

void MoveCursorBackward(bufferADT buffer)
{
    char ch;

    if (buffer->nBefore > 0) {
        ch = buffer->array[--buffer->nBefore];
        buffer->nAfter++;
        buffer->array[buffer->size - buffer->nAfter] = ch;
    }
}

void MoveCursorToStart(bufferADT buffer)
{
    while (buffer->nBefore > 0) {
        MoveCursorBackward(buffer);
    }
}

void MoveCursorToEnd(bufferADT buffer)
{
    while (buffer->nAfter > 0) {
        MoveCursorForward(buffer);
    }
}

void InsertCharacter(bufferADT buffer, char ch)
{
    if (buffer->nBefore + buffer->nAfter == buffer->size) {
        ExpandBuffer(buffer);
    }
    buffer->array[buffer->nBefore++] = ch;
}

void DeleteCharacter(bufferADT buffer)
{
    if (buffer->nAfter > 0) buffer->nAfter--;
}

void DisplayBuffer(bufferADT buffer)
{
    int i;

    for (i = 0; i < buffer->nBefore; i++) {
        printf(" %c", buffer->array[i]);
    }
    for (i = buffer->size - buffer->nAfter; i < buffer->size; i++) {
        printf(" %c", buffer->array[i]);
    }
    printf("\n");
    for (i = 0; i < buffer->nBefore; i++) {
        printf("  ");
    }
    printf("^\n");
}

/* Private functions */

/*
 * Function: ExpandBuffer
 * Usage: ExpandBuffer(buffer);
 * ----------------------------
 * Doubles the size of the array.  The before stack is copied to
 * the beginning of the new array and the after stack to its end,
 * which leaves all the new free space between the two.
 */

static void ExpandBuffer(bufferADT buffer)
{
    char *array;
    int i, newSize;

    newSize = buffer->size * 2;
    array = NewArray(newSize, char);
    for (i = 0; i < buffer->nBefore; i++) {
        array[i] = buffer->array[i];
    }
    for (i = 1; i <= buffer->nAfter; i++) {
        array[newSize - i] = buffer->array[buffer->size - i];
    }
    FreeBlock(buffer->array);
    buffer->array = array;
    buffer->size = newSize;
}
