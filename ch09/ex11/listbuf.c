/*
 * File: listbuf.c
 * ---------------
 * Chapter 9, exercise 11.  Linked-list implementation of the
 * buffer.h interface that does not use a dummy cell.  The list
 * has exactly one cell per character, and a cursor placed before
 * the first character is represented by NULL.  The price is a
 * special case in every function that looks at the cursor.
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
 * start points to the cell of the first character, or is NULL
 * if the buffer is empty.  cursor points to the cell of the
 * character just before the cursor, or is NULL if the cursor is
 * at the beginning of the buffer.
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
    buffer->start = buffer->cursor = NULL;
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

/*
 * Implementation notes: MoveCursorForward
 * ---------------------------------------
 * The cell that follows the cursor is the first cell of the list
 * when the cursor is NULL and cursor->link otherwise.
 */

void MoveCursorForward(bufferADT buffer)
{
    if (buffer->cursor == NULL) {
        if (buffer->start != NULL) buffer->cursor = buffer->start;
    } else if (buffer->cursor->link != NULL) {
        buffer->cursor = buffer->cursor->link;
    }
}

/*
 * Implementation notes: MoveCursorBackward
 * ----------------------------------------
 * There are three cases: the cursor is already at the beginning
 * (nothing to do), it follows the first character (it becomes
 * NULL), or it is further on, in which case the function looks
 * for the cell whose link is the cursor cell.
 */

void MoveCursorBackward(bufferADT buffer)
{
    cellT *cp;

    if (buffer->cursor == NULL) return;
    if (buffer->cursor == buffer->start) {
        buffer->cursor = NULL;
    } else {
        cp = buffer->start;
        while (cp->link != buffer->cursor) {
            cp = cp->link;
        }
        buffer->cursor = cp;
    }
}

void MoveCursorToStart(bufferADT buffer)
{
    buffer->cursor = NULL;
}

void MoveCursorToEnd(bufferADT buffer)
{
    if (buffer->cursor == NULL) buffer->cursor = buffer->start;
    if (buffer->cursor == NULL) return;
    while (buffer->cursor->link != NULL) {
        buffer->cursor = buffer->cursor->link;
    }
}

/*
 * Implementation notes: InsertCharacter, DeleteCharacter
 * ------------------------------------------------------
 * At the beginning of the buffer the pointer to update is the
 * start field of the buffer; elsewhere it is the link field of
 * the cursor cell.
 */

void InsertCharacter(bufferADT buffer, char ch)
{
    cellT *cp;

    cp = New(cellT *);
    cp->ch = ch;
    if (buffer->cursor == NULL) {
        cp->link = buffer->start;
        buffer->start = cp;
    } else {
        cp->link = buffer->cursor->link;
        buffer->cursor->link = cp;
    }
    buffer->cursor = cp;
}

void DeleteCharacter(bufferADT buffer)
{
    cellT *cp;

    if (buffer->cursor == NULL) {
        cp = buffer->start;
        if (cp != NULL) {
            buffer->start = cp->link;
            FreeBlock(cp);
        }
    } else {
        cp = buffer->cursor->link;
        if (cp != NULL) {
            buffer->cursor->link = cp->link;
            FreeBlock(cp);
        }
    }
}

void DisplayBuffer(bufferADT buffer)
{
    cellT *cp;

    for (cp = buffer->start; cp != NULL; cp = cp->link) {
        printf(" %c", cp->ch);
    }
    printf("\n");
    if (buffer->cursor != NULL) {
        for (cp = buffer->start; cp != buffer->cursor; cp = cp->link) {
            printf("  ");
        }
        printf("  ");
    }
    printf("^\n");
}
