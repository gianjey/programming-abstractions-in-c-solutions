/*
 * File: arraybuf.c
 * ----------------
 * Array implementation of the buffer.h interface, written for
 * this repository.  The characters are kept in a dynamically
 * allocated array whose size is doubled whenever an insertion
 * finds it full, so the buffer has no fixed size limit.
 *
 * Chapter 9, exercise 6: this version adds the copy and paste
 * operations CopyFromBuffer and PasteIntoBuffer.
 */

#include <stdio.h>
#include <string.h>
#include "genlib.h"
#include "buffer.h"

/*
 * Constant: StartingRoom
 * ----------------------
 * Number of characters a new buffer can hold before its array
 * has to be enlarged for the first time.  The value is small on
 * purpose, so that the enlargement code runs often.
 */

#define StartingRoom 8

/*
 * Type: bufferCDT
 * ---------------
 * chars is a heap array with room for room characters; the text
 * of the buffer is chars[0] .. chars[used - 1].  point is the
 * number of characters that lie before the cursor, so that
 * 0 <= point <= used and chars[point] is the character that
 * follows the cursor when there is one.
 * clip points to a dynamic array with the clipLength characters
 * saved by CopyFromBuffer; it is NULL when clipLength is 0.
 */

struct bufferCDT {
    char *chars;
    int room;
    int used;
    int point;
    char *clip;
    int clipLength;
};

/* Private function prototypes */

static void Reserve(bufferADT buffer, int needed);
static void OpenGap(bufferADT buffer, int width);
static void CloseGap(bufferADT buffer, int width);

/* Exported entries */

bufferADT NewBuffer(void)
{
    bufferADT buffer;

    buffer = New(bufferADT);
    buffer->room = StartingRoom;
    buffer->chars = NewArray(buffer->room, char);
    buffer->used = 0;
    buffer->point = 0;
    buffer->clip = NULL;
    buffer->clipLength = 0;
    return (buffer);
}

void FreeBuffer(bufferADT buffer)
{
    if (buffer->clip != NULL) FreeBlock(buffer->clip);
    FreeBlock(buffer->chars);
    FreeBlock(buffer);
}

void MoveCursorForward(bufferADT buffer)
{
    if (buffer->point != buffer->used) buffer->point++;
}

void MoveCursorBackward(bufferADT buffer)
{
    if (buffer->point != 0) buffer->point--;
}

void MoveCursorToStart(bufferADT buffer)
{
    buffer->point = 0;
}

void MoveCursorToEnd(bufferADT buffer)
{
    buffer->point = buffer->used;
}

/*
 * Implementation notes: InsertCharacter, DeleteCharacter
 * ------------------------------------------------------
 * The work is done by the two private functions OpenGap and
 * CloseGap, which slide the text that follows the cursor toward
 * the end of the array or back toward the cursor.  That text can
 * be as long as the whole buffer, which is what makes these two
 * operations linear in this representation.
 */

void InsertCharacter(bufferADT buffer, char ch)
{
    OpenGap(buffer, 1);
    buffer->chars[buffer->point] = ch;
    buffer->point++;
}

void DeleteCharacter(bufferADT buffer)
{
    if (buffer->point < buffer->used) CloseGap(buffer, 1);
}

/*
 * Implementation notes: DisplayBuffer
 * -----------------------------------
 * Each character takes two columns on the first line (a space
 * and the character), so the caret of the second line goes in
 * column 2 * point; the %*s conversion with an empty string
 * produces exactly that many spaces.
 */

void DisplayBuffer(bufferADT buffer)
{
    int i;

    for (i = 0; i < buffer->used; i++) {
        putchar(' ');
        putchar(buffer->chars[i]);
    }
    printf("\n%*s^\n", 2 * buffer->point, "");
}

/*
 * Implementation notes: CopyFromBuffer, PasteIntoBuffer
 * -----------------------------------------------------
 * The saved text is a separate dynamic array, reallocated at
 * each copy.  PasteIntoBuffer does not insert the characters one
 * by one, which would shift the tail of the buffer once for each
 * of them: it calls OpenGap once for the whole saved text, which
 * enlarges the array until the result fits and moves the tail by
 * clipLength positions in one pass, and then copies the saved
 * characters into the gap.
 */

void CopyFromBuffer(bufferADT buffer, int count)
{
    int i;

    if (buffer->clip != NULL) FreeBlock(buffer->clip);
    buffer->clip = NULL;
    buffer->clipLength = 0;
    if (count > buffer->used - buffer->point) {
        count = buffer->used - buffer->point;
    }
    if (count <= 0) return;
    buffer->clip = NewArray(count, char);
    for (i = 0; i < count; i++) {
        buffer->clip[i] = buffer->chars[buffer->point + i];
    }
    buffer->clipLength = count;
}

void PasteIntoBuffer(bufferADT buffer)
{
    int n;

    n = buffer->clipLength;
    if (n == 0) return;
    OpenGap(buffer, n);
    memcpy(buffer->chars + buffer->point, buffer->clip, n);
    buffer->point += n;
}

/* Private functions */

/*
 * Function: Reserve
 * Usage: Reserve(buffer, needed);
 * -------------------------------
 * Makes sure that the array has room for at least needed
 * characters.  When it does not, the room is doubled until it is
 * large enough and the text is moved to a new array of that
 * size.  Because the room grows geometrically, the characters
 * copied by all the enlargements together are at most twice the
 * final size, a constant amount for each inserted character.
 */

static void Reserve(bufferADT buffer, int needed)
{
    char *larger;
    int room;

    if (needed <= buffer->room) return;
    room = buffer->room;
    while (room < needed) {
        room *= 2;
    }
    larger = NewArray(room, char);
    memcpy(larger, buffer->chars, buffer->used);
    FreeBlock(buffer->chars);
    buffer->chars = larger;
    buffer->room = room;
}

/*
 * Function: OpenGap
 * Usage: OpenGap(buffer, width);
 * ------------------------------
 * Makes the text grow by width characters at the cursor: the
 * characters that follow the cursor move width positions toward
 * the end of the array (which is enlarged first if necessary)
 * and the length is updated.  The caller then stores the new
 * characters in chars[point] .. chars[point + width - 1].
 */

static void OpenGap(bufferADT buffer, int width)
{
    int tail;

    Reserve(buffer, buffer->used + width);
    tail = buffer->used - buffer->point;
    memmove(buffer->chars + buffer->point + width,
            buffer->chars + buffer->point, tail);
    buffer->used += width;
}

/*
 * Function: CloseGap
 * Usage: CloseGap(buffer, width);
 * -------------------------------
 * Removes the width characters that follow the cursor by moving
 * the rest of the text back over them.  The caller guarantees
 * that at least width characters follow the cursor.
 */

static void CloseGap(bufferADT buffer, int width)
{
    int tail;

    tail = buffer->used - buffer->point - width;
    memmove(buffer->chars + buffer->point,
            buffer->chars + buffer->point + width, tail);
    buffer->used -= width;
}
