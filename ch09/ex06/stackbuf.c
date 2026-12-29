/*
 * File: stackbuf.c
 * ----------------
 * Two-stack implementation of the buffer.h interface.  The
 * representation is the one described in section 9.4 of the
 * book (the characters before the cursor in one stack, those
 * after it in another); the code was written for this
 * repository.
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
 * left holds the characters that precede the cursor and right
 * those that follow it.  In both stacks the character closest to
 * the cursor is on top.  clip points to a dynamic array with
 * the clipLength characters saved by CopyFromBuffer, in text
 * order; it is NULL when clipLength is 0.
 */

struct bufferCDT {
    stackADT left;
    stackADT right;
    char *clip;
    int clipLength;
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
    buffer->clip = NULL;
    buffer->clipLength = 0;
    return (buffer);
}

void FreeBuffer(bufferADT buffer)
{
    if (buffer->clip != NULL) FreeBlock(buffer->clip);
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
 * Implementation notes: CopyFromBuffer, PasteIntoBuffer
 * -----------------------------------------------------
 * The characters that follow the cursor are the top elements of
 * the right stack, which GetStackElement can read without
 * popping them: index 0 is the character next to the cursor.
 * Pasting pushes the saved characters on the left stack, which
 * is what typing them would do.
 */

void CopyFromBuffer(bufferADT buffer, int count)
{
    int i;

    if (buffer->clip != NULL) FreeBlock(buffer->clip);
    buffer->clip = NULL;
    buffer->clipLength = 0;
    if (count > StackDepth(buffer->right)) {
        count = StackDepth(buffer->right);
    }
    if (count <= 0) return;
    buffer->clip = NewArray(count, char);
    for (i = 0; i < count; i++) {
        buffer->clip[i] = GetStackElement(buffer->right, i);
    }
    buffer->clipLength = count;
}

void PasteIntoBuffer(bufferADT buffer)
{
    int i;

    for (i = 0; i < buffer->clipLength; i++) {
        Push(buffer->left, buffer->clip[i]);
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
