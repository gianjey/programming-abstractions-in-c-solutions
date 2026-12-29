/*
 * File: arraybuf.c
 * ----------------
 * Array implementation of the buffer.h interface.  The
 * characters are kept in a dynamically allocated array that is
 * doubled whenever an insertion finds it full, so the buffer has
 * no fixed size limit.
 *
 * Chapter 9, exercise 5: this version adds the word operations
 * MoveCursorForwardWord, MoveCursorBackwardWord and DeleteWord.
 */

#include <stdio.h>
#include <ctype.h>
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
 */

struct bufferCDT {
    char *text;
    int size;
    int length;
    int cursor;
};

/* Private function prototypes */

static bool IsWordChar(char ch);
static void ExpandBuffer(bufferADT buffer);

/* Exported entries */

bufferADT NewBuffer(void)
{
    bufferADT buffer;

    buffer = New(bufferADT);
    buffer->text = NewArray(InitialBufferSize, char);
    buffer->size = InitialBufferSize;
    buffer->length = buffer->cursor = 0;
    return (buffer);
}

void FreeBuffer(bufferADT buffer)
{
    FreeBlock(buffer->text);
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
 * Implementation notes: word operations
 * -------------------------------------
 * The word motions only change the cursor index.  DeleteWord
 * first finds the index at which the deleted text ends and then
 * closes the gap with a single pass over the rest of the array,
 * so it takes linear time like DeleteCharacter.
 */

void MoveCursorForwardWord(bufferADT buffer)
{
    while (buffer->cursor < buffer->length
           && !IsWordChar(buffer->text[buffer->cursor])) {
        buffer->cursor++;
    }
    while (buffer->cursor < buffer->length
           && IsWordChar(buffer->text[buffer->cursor])) {
        buffer->cursor++;
    }
}

void MoveCursorBackwardWord(bufferADT buffer)
{
    while (buffer->cursor > 0
           && !IsWordChar(buffer->text[buffer->cursor - 1])) {
        buffer->cursor--;
    }
    while (buffer->cursor > 0
           && IsWordChar(buffer->text[buffer->cursor - 1])) {
        buffer->cursor--;
    }
}

void DeleteWord(bufferADT buffer)
{
    int i, end, n;

    end = buffer->cursor;
    while (end < buffer->length && !IsWordChar(buffer->text[end])) {
        end++;
    }
    while (end < buffer->length && IsWordChar(buffer->text[end])) {
        end++;
    }
    n = end - buffer->cursor;
    for (i = end; i < buffer->length; i++) {
        buffer->text[i - n] = buffer->text[i];
    }
    buffer->length -= n;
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
