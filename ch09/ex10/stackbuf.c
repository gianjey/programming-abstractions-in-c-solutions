/*
 * File: stackbuf.c
 * ----------------
 * Two-stack implementation of the buffer.h interface.  The
 * representation is the one described in section 9.4 of the
 * book (the characters before the cursor in one stack, those
 * after it in another); the code was written for this
 * repository.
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
 * Implementation notes: BufferToString
 * ------------------------------------
 * The left stack has the first character of the buffer at its
 * bottom, so it is read from the bottom up; the right stack has
 * the next character on top, so it is read from the top down.
 */

string BufferToString(bufferADT buffer)
{
    string str;
    int i, n, nLeft, nRight;

    nLeft = StackDepth(buffer->left);
    nRight = StackDepth(buffer->right);
    str = NewArray(nLeft + nRight + 1, char);
    n = 0;
    for (i = nLeft - 1; i >= 0; i--) {
        str[n++] = GetStackElement(buffer->left, i);
    }
    for (i = 0; i < nRight; i++) {
        str[n++] = GetStackElement(buffer->right, i);
    }
    str[n] = '\0';
    return (str);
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
