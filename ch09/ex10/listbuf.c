/*
 * File: listbuf.c
 * ---------------
 * Linked-list implementation of the buffer.h interface, as
 * described in section 9.5 of the book: one cell per character,
 * preceded by a dummy cell.
 *
 * Chapter 9, exercise 10: this version adds the function
 * BufferToString.
 */

#include <stdio.h>
#include "genlib.h"
#include "buffer.h"

/*
 * Type: cellT
 * -----------
 * A cell holds one character and the link to the next cell.
 */

typedef struct cellT {
    char ch;
    struct cellT *link;
} cellT;

/*
 * Type: bufferCDT
 * ---------------
 * start points to the dummy cell that begins the list.  cursor
 * points to the cell that holds the character just before the
 * cursor; when the cursor is at the beginning of the buffer it
 * points to the dummy cell.
 */

struct bufferCDT {
    cellT *start;
    cellT *cursor;
};

/* Exported entries */

bufferADT NewBuffer(void)
{
    bufferADT buffer;

    buffer = New(bufferADT);
    buffer->start = buffer->cursor = New(cellT *);
    buffer->start->link = NULL;
    return (buffer);
}

void FreeBuffer(bufferADT buffer)
{
    cellT *cp, *next;

    cp = buffer->start;
    while (cp != NULL) {
        next = cp->link;
        FreeBlock(cp);
        cp = next;
    }
    FreeBlock(buffer);
}

void MoveCursorForward(bufferADT buffer)
{
    if (buffer->cursor->link != NULL) {
        buffer->cursor = buffer->cursor->link;
    }
}

void MoveCursorBackward(bufferADT buffer)
{
    cellT *cp;

    if (buffer->cursor != buffer->start) {
        cp = buffer->start;
        while (cp->link != buffer->cursor) {
            cp = cp->link;
        }
        buffer->cursor = cp;
    }
}

void MoveCursorToStart(bufferADT buffer)
{
    buffer->cursor = buffer->start;
}

void MoveCursorToEnd(bufferADT buffer)
{
    while (buffer->cursor->link != NULL) {
        buffer->cursor = buffer->cursor->link;
    }
}

void InsertCharacter(bufferADT buffer, char ch)
{
    cellT *cp;

    cp = New(cellT *);
    cp->ch = ch;
    cp->link = buffer->cursor->link;
    buffer->cursor->link = cp;
    buffer->cursor = cp;
}

void DeleteCharacter(bufferADT buffer)
{
    cellT *cp;

    if (buffer->cursor->link != NULL) {
        cp = buffer->cursor->link;
        buffer->cursor->link = cp->link;
        FreeBlock(cp);
    }
}

void DisplayBuffer(bufferADT buffer)
{
    cellT *cp;

    for (cp = buffer->start->link; cp != NULL; cp = cp->link) {
        printf(" %c", cp->ch);
    }
    printf("\n");
    for (cp = buffer->start; cp != buffer->cursor; cp = cp->link) {
        printf("  ");
    }
    printf("^\n");
}

/*
 * Implementation notes: BufferToString
 * ------------------------------------
 * The list does not record its length, so the function goes
 * through it twice: once to count the characters and once to
 * copy them.
 */

string BufferToString(bufferADT buffer)
{
    cellT *cp;
    string str;
    int n;

    n = 0;
    for (cp = buffer->start->link; cp != NULL; cp = cp->link) {
        n++;
    }
    str = NewArray(n + 1, char);
    n = 0;
    for (cp = buffer->start->link; cp != NULL; cp = cp->link) {
        str[n++] = cp->ch;
    }
    str[n] = '\0';
    return (str);
}
