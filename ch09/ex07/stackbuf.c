/*
 * File: stackbuf.c
 * ----------------
 * Two-stack implementation of the buffer.h interface, as
 * described in section 9.4 of the book: the characters before
 * the cursor are in one stack and those after it in another.
 *
 * Chapter 9, exercise 6: this version adds the copy and paste
 * operations CopyFromBuffer and PasteIntoBuffer.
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
 * the cursor is on top.  clip points to a dynamic array with
 * the clipLength characters saved by CopyFromBuffer, in text
 * order; it is NULL when clipLength is 0.
 */

struct bufferCDT {
    stackADT before;
    stackADT after;
    char *clip;
    int clipLength;
};

/* Exported entries */

bufferADT NewBuffer(void)
{
    bufferADT buffer;

    buffer = New(bufferADT);
    buffer->before = NewStack();
    buffer->after = NewStack();
    buffer->clip = NULL;
    buffer->clipLength = 0;
    return (buffer);
}

void FreeBuffer(bufferADT buffer)
{
    FreeStack(buffer->before);
    FreeStack(buffer->after);
    if (buffer->clip != NULL) FreeBlock(buffer->clip);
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
 * Implementation notes: CopyFromBuffer, PasteIntoBuffer
 * -----------------------------------------------------
 * The characters that follow the cursor are the top elements of
 * the after stack, which GetStackElement can read without
 * popping them: index 0 is the character next to the cursor.
 * Pasting pushes the saved characters on the before stack, which
 * is what typing them would do.
 */

void CopyFromBuffer(bufferADT buffer, int count)
{
    int i;

    if (buffer->clip != NULL) FreeBlock(buffer->clip);
    buffer->clip = NULL;
    buffer->clipLength = 0;
    if (count > StackDepth(buffer->after)) {
        count = StackDepth(buffer->after);
    }
    if (count <= 0) return;
    buffer->clip = NewArray(count, char);
    for (i = 0; i < count; i++) {
        buffer->clip[i] = GetStackElement(buffer->after, i);
    }
    buffer->clipLength = count;
}

void PasteIntoBuffer(bufferADT buffer)
{
    int i;

    for (i = 0; i < buffer->clipLength; i++) {
        Push(buffer->before, buffer->clip[i]);
    }
}
