/*
 * File: listbuf.c
 * ---------------
 * Linked-list implementation of the buffer.h interface, as
 * described in section 9.5 of the book: one cell per character,
 * preceded by a dummy cell.
 *
 * Chapter 9, exercise 6: this version adds the copy and paste
 * operations CopyFromBuffer and PasteIntoBuffer.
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
 * points to the dummy cell.  clip is a second linked list,
 * without dummy cell, that holds the characters saved by
 * CopyFromBuffer; it is NULL when nothing is saved.
 */

struct bufferCDT {
    cellT *start;
    cellT *cursor;
    cellT *clip;
};

/* Private function prototypes */

static void FreeList(cellT *list);

/* Exported entries */

bufferADT NewBuffer(void)
{
    bufferADT buffer;

    buffer = New(bufferADT);
    buffer->start = buffer->cursor = New(cellT *);
    buffer->start->link = NULL;
    buffer->clip = NULL;
    return (buffer);
}

void FreeBuffer(bufferADT buffer)
{
    FreeList(buffer->start);
    FreeList(buffer->clip);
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
 * Implementation notes: CopyFromBuffer, PasteIntoBuffer
 * -----------------------------------------------------
 * CopyFromBuffer releases the list saved before and builds a new
 * one by duplicating up to count cells starting with the one
 * after the cursor; tail points to the last cell of the copy so
 * that each new cell is appended in constant time.  Pasting
 * inserts the saved characters one after the other, which costs
 * constant time for each character in this representation.
 */

void CopyFromBuffer(bufferADT buffer, int count)
{
    cellT *cp, *copy, *tail;
    int i;

    FreeList(buffer->clip);
    buffer->clip = tail = NULL;
    cp = buffer->cursor->link;
    for (i = 0; i < count && cp != NULL; i++) {
        copy = New(cellT *);
        copy->ch = cp->ch;
        copy->link = NULL;
        if (tail == NULL) {
            buffer->clip = copy;
        } else {
            tail->link = copy;
        }
        tail = copy;
        cp = cp->link;
    }
}

void PasteIntoBuffer(bufferADT buffer)
{
    cellT *cp;

    for (cp = buffer->clip; cp != NULL; cp = cp->link) {
        InsertCharacter(buffer, cp->ch);
    }
}

/* Private functions */

/*
 * Function: FreeList
 * Usage: FreeList(list);
 * ----------------------
 * Frees all the cells of the list that begins with the given
 * cell.  The list may be empty (NULL).
 */

static void FreeList(cellT *list)
{
    cellT *next;

    while (list != NULL) {
        next = list->link;
        FreeBlock(list);
        list = next;
    }
}
