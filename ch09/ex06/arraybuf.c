/*
 * File: arraybuf.c
 * ----------------
 * Array implementation of the buffer.h interface.  The
 * characters are kept in a dynamically allocated array that is
 * doubled whenever an insertion finds it full, so the buffer has
 * no fixed size limit.
 *
 * Chapter 9, exercise 6: this version adds the copy and paste
 * operations CopyFromBuffer and PasteIntoBuffer.
 */

#include <stdio.h>
#include "genlib.h"
#include "buffer.h"

/*
 * Constant: InitialBufferSize
 * ---------------------------
 * Number of characters allocated for a new buffer.  It is kept
 * small on purpose so that the expansion code is used often.
 */

#define InitialBufferSize 8

/*
 * Type: bufferCDT
 * ---------------
 * text points to a dynamic array of size characters, of which
 * the first length are in use.  cursor is the index of the
 * character that follows the cursor (0 <= cursor <= length).
 * clip points to a dynamic array with the clipLength characters
 * saved by CopyFromBuffer; it is NULL when clipLength is 0.
 */

struct bufferCDT {
    char *text;
    int size;
    int length;
    int cursor;
    char *clip;
    int clipLength;
};

/* Private function prototypes */

static void ExpandBuffer(bufferADT buffer);

/* Exported entries */

bufferADT NewBuffer(void)
{
    bufferADT buffer;

    buffer = New(bufferADT);
    buffer->text = NewArray(InitialBufferSize, char);
    buffer->size = InitialBufferSize;
    buffer->length = buffer->cursor = 0;
    buffer->clip = NULL;
    buffer->clipLength = 0;
    return (buffer);
}

void FreeBuffer(bufferADT buffer)
{
    FreeBlock(buffer->text);
    if (buffer->clip != NULL) FreeBlock(buffer->clip);
    FreeBlock(buffer);
}

void MoveCursorForward(bufferADT buffer)
{
    if (buffer->cursor < buffer->length) buffer->cursor++;
}

void MoveCursorBackward(bufferADT buffer)
{
    if (buffer->cursor > 0) buffer->cursor--;
}

void MoveCursorToStart(bufferADT buffer)
{
    buffer->cursor = 0;
}

void MoveCursorToEnd(bufferADT buffer)
{
    buffer->cursor = buffer->length;
}

/*
 * Implementation notes: InsertCharacter, DeleteCharacter
 * ------------------------------------------------------
 * Both functions shift the characters that follow the cursor by
 * one position, to open or to close a gap.  InsertCharacter
 * first makes sure there is room for one more character.
 */

void InsertCharacter(bufferADT buffer, char ch)
{
    int i;

    if (buffer->length == buffer->size) ExpandBuffer(buffer);
    for (i = buffer->length; i > buffer->cursor; i--) {
        buffer->text[i] = buffer->text[i - 1];
    }
    buffer->text[buffer->cursor] = ch;
    buffer->length++;
    buffer->cursor++;
}

void DeleteCharacter(bufferADT buffer)
{
    int i;

    if (buffer->cursor < buffer->length) {
        for (i = buffer->cursor + 1; i < buffer->length; i++) {
            buffer->text[i - 1] = buffer->text[i];
        }
        buffer->length--;
    }
}

void DisplayBuffer(bufferADT buffer)
{
    int i;

    for (i = 0; i < buffer->length; i++) {
        printf(" %c", buffer->text[i]);
    }
    printf("\n");
    for (i = 0; i < buffer->cursor; i++) {
        printf("  ");
    }
    printf("^\n");
}

/*
 * Implementation notes: CopyFromBuffer, PasteIntoBuffer
 * -----------------------------------------------------
 * The saved text is a separate dynamic array, reallocated at
 * each copy.  PasteIntoBuffer does not insert the characters one
 * by one, which would shift the tail of the buffer once for each
 * of them: it expands the array until the result fits, moves the
 * tail by clipLength positions in one pass and copies the saved
 * characters into the gap.
 */

void CopyFromBuffer(bufferADT buffer, int count)
{
    int i;

    if (buffer->clip != NULL) FreeBlock(buffer->clip);
    buffer->clip = NULL;
    buffer->clipLength = 0;
    if (count > buffer->length - buffer->cursor) {
        count = buffer->length - buffer->cursor;
    }
    if (count <= 0) return;
    buffer->clip = NewArray(count, char);
    for (i = 0; i < count; i++) {
        buffer->clip[i] = buffer->text[buffer->cursor + i];
    }
    buffer->clipLength = count;
}

void PasteIntoBuffer(bufferADT buffer)
{
    int i, n;

    n = buffer->clipLength;
    if (n == 0) return;
    while (buffer->length + n > buffer->size) {
        ExpandBuffer(buffer);
    }
    for (i = buffer->length - 1; i >= buffer->cursor; i--) {
        buffer->text[i + n] = buffer->text[i];
    }
    for (i = 0; i < n; i++) {
        buffer->text[buffer->cursor + i] = buffer->clip[i];
    }
    buffer->length += n;
    buffer->cursor += n;
}

/* Private functions */

/*
 * Function: ExpandBuffer
 * Usage: ExpandBuffer(buffer);
 * ----------------------------
 * Doubles the capacity of the character array: a new array is
 * allocated, the characters are copied and the old array is
 * freed.  Doubling keeps the average cost of the copies constant
 * for each inserted character.
 */

static void ExpandBuffer(bufferADT buffer)
{
    char *array;
    int i, newSize;

    newSize = buffer->size * 2;
    array = NewArray(newSize, char);
    for (i = 0; i < buffer->length; i++) {
        array[i] = buffer->text[i];
    }
    FreeBlock(buffer->text);
    buffer->text = array;
    buffer->size = newSize;
}
