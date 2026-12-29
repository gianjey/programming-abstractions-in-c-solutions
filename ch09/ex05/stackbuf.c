/*
 * File: stackbuf.c
 * ----------------
 * Two-stack implementation of the buffer.h interface, as
 * described in section 9.4 of the book: the characters before
 * the cursor are in one stack and those after it in another.
 *
 * Chapter 9, exercise 5: this version adds the word operations
 * MoveCursorForwardWord, MoveCursorBackwardWord and DeleteWord.
 */

#include <stdio.h>
#include <ctype.h>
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

/* Private function prototypes */

static bool IsWordChar(char ch);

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
 * Implementation notes: word operations
 * -------------------------------------
 * The character next to the cursor is the top of one of the two
 * stacks, so each function looks at the top (GetStackElement
 * with index 0) and transfers or discards characters one at a
 * time.  The cost is proportional to the length of the text
 * crossed, not to the size of the buffer.
 */

void MoveCursorForwardWord(bufferADT buffer)
{
    while (!StackIsEmpty(buffer->after)
           && !IsWordChar(GetStackElement(buffer->after, 0))) {
        Push(buffer->before, Pop(buffer->after));
    }
    while (!StackIsEmpty(buffer->after)
           && IsWordChar(GetStackElement(buffer->after, 0))) {
        Push(buffer->before, Pop(buffer->after));
    }
}

void MoveCursorBackwardWord(bufferADT buffer)
{
    while (!StackIsEmpty(buffer->before)
           && !IsWordChar(GetStackElement(buffer->before, 0))) {
        Push(buffer->after, Pop(buffer->before));
    }
    while (!StackIsEmpty(buffer->before)
           && IsWordChar(GetStackElement(buffer->before, 0))) {
        Push(buffer->after, Pop(buffer->before));
    }
}

void DeleteWord(bufferADT buffer)
{
    while (!StackIsEmpty(buffer->after)
           && !IsWordChar(GetStackElement(buffer->after, 0))) {
        (void) Pop(buffer->after);
    }
    while (!StackIsEmpty(buffer->after)
           && IsWordChar(GetStackElement(buffer->after, 0))) {
        (void) Pop(buffer->after);
    }
}

/* Private functions */

/*
 * Function: IsWordChar
 * Usage: if (IsWordChar(ch)) . . .
 * --------------------------------
 * Returns TRUE if ch can be part of a word, which means that it
 * is a letter or a digit.
 */

static bool IsWordChar(char ch)
{
    return (isalnum((unsigned char) ch) != 0);
}
