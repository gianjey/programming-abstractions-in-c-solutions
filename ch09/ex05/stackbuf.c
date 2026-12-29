/*
 * File: stackbuf.c
 * ----------------
 * Two-stack implementation of the buffer.h interface.  The
 * representation is the one described in section 9.4 of the
 * book (the characters before the cursor in one stack, those
 * after it in another); the code was written for this
 * repository.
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
 * left holds the characters that precede the cursor and right
 * those that follow it.  In both stacks the character closest to
 * the cursor is on top.
 */

struct bufferCDT {
    stackADT left;
    stackADT right;
};

/* Private function prototypes */

static bool Shift(stackADT from, stackADT to);
static bool IsWordChar(char ch);

/* Exported entries */

bufferADT NewBuffer(void)
{
    bufferADT buffer;

    buffer = New(bufferADT);
    buffer->left = NewStack();
    buffer->right = NewStack();
    return (buffer);
}

void FreeBuffer(bufferADT buffer)
{
    FreeStack(buffer->right);
    FreeStack(buffer->left);
    FreeBlock(buffer);
}

/*
 * Implementation notes: cursor motion
 * -----------------------------------
 * Moving the cursor over a character means transferring that
 * character from the top of one stack to the top of the other,
 * which is the job of the private function Shift.  Shift reports
 * whether there was a character to transfer, so the jumps to the
 * two ends of the buffer simply repeat it until it fails.
 */

void MoveCursorForward(bufferADT buffer)
{
    (void) Shift(buffer->right, buffer->left);
}

void MoveCursorBackward(bufferADT buffer)
{
    (void) Shift(buffer->left, buffer->right);
}

void MoveCursorToStart(bufferADT buffer)
{
    while (Shift(buffer->left, buffer->right)) {
        /* Empty */
    }
}

void MoveCursorToEnd(bufferADT buffer)
{
    while (Shift(buffer->right, buffer->left)) {
        /* Empty */
    }
}

void InsertCharacter(bufferADT buffer, char ch)
{
    Push(buffer->left, ch);
}

void DeleteCharacter(bufferADT buffer)
{
    if (StackDepth(buffer->right) > 0) (void) Pop(buffer->right);
}

/*
 * Implementation notes: DisplayBuffer
 * -----------------------------------
 * The text is the left stack read from its bottom to its top
 * followed by the right stack read from its top to its bottom.
 * Each character is printed after a space, so the caret of the
 * second line is preceded by two spaces for every character of
 * the left stack.
 */

void DisplayBuffer(bufferADT buffer)
{
    int i, nLeft, nRight;

    nLeft = StackDepth(buffer->left);
    nRight = StackDepth(buffer->right);
    for (i = nLeft; i > 0; i--) {
        printf(" %c", GetStackElement(buffer->left, i - 1));
    }
    for (i = 0; i < nRight; i++) {
        printf(" %c", GetStackElement(buffer->right, i));
    }
    printf("\n%*s^\n", 2 * nLeft, "");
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
    while (!StackIsEmpty(buffer->right)
           && !IsWordChar(GetStackElement(buffer->right, 0))) {
        (void) Shift(buffer->right, buffer->left);
    }
    while (!StackIsEmpty(buffer->right)
           && IsWordChar(GetStackElement(buffer->right, 0))) {
        (void) Shift(buffer->right, buffer->left);
    }
}

void MoveCursorBackwardWord(bufferADT buffer)
{
    while (!StackIsEmpty(buffer->left)
           && !IsWordChar(GetStackElement(buffer->left, 0))) {
        (void) Shift(buffer->left, buffer->right);
    }
    while (!StackIsEmpty(buffer->left)
           && IsWordChar(GetStackElement(buffer->left, 0))) {
        (void) Shift(buffer->left, buffer->right);
    }
}

void DeleteWord(bufferADT buffer)
{
    while (!StackIsEmpty(buffer->right)
           && !IsWordChar(GetStackElement(buffer->right, 0))) {
        (void) Pop(buffer->right);
    }
    while (!StackIsEmpty(buffer->right)
           && IsWordChar(GetStackElement(buffer->right, 0))) {
        (void) Pop(buffer->right);
    }
}

/* Private functions */

/*
 * Function: Shift
 * Usage: moved = Shift(from, to);
 * -------------------------------
 * Transfers the top element of the stack from to the top of the
 * stack to and returns TRUE.  If from is empty nothing happens
 * and the function returns FALSE.
 */

static bool Shift(stackADT from, stackADT to)
{
    if (StackIsEmpty(from)) return (FALSE);
    Push(to, Pop(from));
    return (TRUE);
}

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
