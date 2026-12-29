/*
 * File: stackbuf.c
 * ----------------
 * Two-stack implementation of the buffer.h interface, as
 * described in section 9.4 of the book: the characters before
 * the cursor are in one stack and those after it in another.
 *
 * Chapter 9, exercise 8: this version adds the search operation
 * SearchBuffer.
 */

#include <stdio.h>
#include <string.h>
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
 * Implementation notes: SearchBuffer
 * ----------------------------------
 * The text after the cursor is read in place with
 * GetStackElement: element i of the after stack is the character
 * i positions beyond the cursor.  Nothing is moved until a match
 * is found; the cursor is then advanced past the match by
 * transferring i + n characters to the before stack.
 */

bool SearchBuffer(bufferADT buffer, string str)
{
    int i, j, n, depth;

    n = strlen(str);
    depth = StackDepth(buffer->after);
    for (i = 0; i + n <= depth; i++) {
        for (j = 0; j < n; j++) {
            if (GetStackElement(buffer->after, i + j) != str[j]) break;
        }
        if (j == n) {
            for (j = 0; j < i + n; j++) {
                Push(buffer->before, Pop(buffer->after));
            }
            return (TRUE);
        }
    }
    return (FALSE);
}
