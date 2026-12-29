/*
 * File: stackbuf.c
 * ----------------
 * Two-stack implementation of the buffer.h interface, as
 * described in section 9.4 of the book: the characters before
 * the cursor are in one stack and those after it in another.
 *
 * Chapter 9, exercise 10: this version adds the function
 * BufferToString.
 */

#include <stdio.h>
#include "genlib.h"
#include "stack.h"
#include "buffer.h"

/*
 * Type: bufferCDT
 * ---------------
 * before holds the characters that precede the cursor and after
 * those that follow it.  In both stacks the character closest to
 * the cursor is on top.
 */

struct bufferCDT {
    stackADT before;
    stackADT after;
};

/* Exported entries */

bufferADT NewBuffer(void)
{
    bufferADT buffer;

    buffer = New(bufferADT);
    buffer->before = NewStack();
    buffer->after = NewStack();
    return (buffer);
}

void FreeBuffer(bufferADT buffer)
{
    FreeStack(buffer->before);
    FreeStack(buffer->after);
    FreeBlock(buffer);
}

void MoveCursorForward(bufferADT buffer)
{
    if (!StackIsEmpty(buffer->after)) {
        Push(buffer->before, Pop(buffer->after));
    }
}

void MoveCursorBackward(bufferADT buffer)
{
    if (!StackIsEmpty(buffer->before)) {
        Push(buffer->after, Pop(buffer->before));
    }
}

void MoveCursorToStart(bufferADT buffer)
{
    while (!StackIsEmpty(buffer->before)) {
        Push(buffer->after, Pop(buffer->before));
    }
}

void MoveCursorToEnd(bufferADT buffer)
{
    while (!StackIsEmpty(buffer->after)) {
        Push(buffer->before, Pop(buffer->after));
    }
}

void InsertCharacter(bufferADT buffer, char ch)
{
    Push(buffer->before, ch);
}

void DeleteCharacter(bufferADT buffer)
{
    if (!StackIsEmpty(buffer->after)) {
        (void) Pop(buffer->after);
    }
}

void DisplayBuffer(bufferADT buffer)
{
    int i;

    for (i = StackDepth(buffer->before) - 1; i >= 0; i--) {
        printf(" %c", GetStackElement(buffer->before, i));
    }
    for (i = 0; i < StackDepth(buffer->after); i++) {
        printf(" %c", GetStackElement(buffer->after, i));
    }
    printf("\n");
    for (i = 0; i < StackDepth(buffer->before); i++) {
        printf("  ");
    }
    printf("^\n");
}

/*
 * Implementation notes: BufferToString
 * ------------------------------------
 * The before stack has the first character of the buffer at its
 * bottom, so it is read from the bottom up; the after stack has
 * the next character on top, so it is read from the top down.
 */

string BufferToString(bufferADT buffer)
{
    string str;
    int i, n, nBefore, nAfter;

    nBefore = StackDepth(buffer->before);
    nAfter = StackDepth(buffer->after);
    str = NewArray(nBefore + nAfter + 1, char);
    n = 0;
    for (i = nBefore - 1; i >= 0; i--) {
        str[n++] = GetStackElement(buffer->before, i);
    }
    for (i = 0; i < nAfter; i++) {
        str[n++] = GetStackElement(buffer->after, i);
    }
    str[n] = '\0';
    return (str);
}
