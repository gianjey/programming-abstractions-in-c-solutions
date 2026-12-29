/*
 * File: dlistbuf.c
 * ----------------
 * Chapter 9, exercise 12.  Implementation of the buffer.h
 * interface with a doubly linked list, following the design
 * outlined in the section "Doubly linked lists" of the book.
 * Every operation of the interface except DisplayBuffer and
 * FreeBuffer runs in constant time.
 */

#include <stdio.h>
#include "genlib.h"
#include "buffer.h"

/*
 * Type: cellT
 * -----------
 * A cell holds one character, a pointer to the previous cell and
 * a pointer to the next one.
 */

typedef struct cellT {
    char ch;
    struct cellT *prev;
    struct cellT *next;
} cellT;

/*
 * Type: bufferCDT
 * ---------------
 * start points to a dummy cell.  The list is circular: the next
 * field of the last cell points back to the dummy cell and the
 * prev field of the dummy cell points to the last cell, so no
 * pointer in the structure is ever NULL.  In the empty buffer
 * the dummy cell points to itself in both directions.
 *
 * cursor points to the cell of the character just before the
 * cursor, or to the dummy cell at the beginning of the buffer.
 */

struct bufferCDT {
    cellT *start;
    cellT *cursor;
};

/* Exported entries */

bufferADT NewBuffer(void)
{
    bufferADT buffer;
    cellT *dummy;

    buffer = New(bufferADT);
    dummy = New(cellT *);
    dummy->prev = dummy->next = dummy;
    buffer->start = buffer->cursor = dummy;
    return (buffer);
}

/*
 * Implementation notes: FreeBuffer
 * --------------------------------
 * The character cells are freed first, going around the ring
 * until the dummy cell comes up again; the dummy cell is freed
 * last, so no freed cell is ever looked at.
 */

void FreeBuffer(bufferADT buffer)
{
    cellT *cp, *next;

    cp = buffer->start->next;
    while (cp != buffer->start) {
        next = cp->next;
        FreeBlock(cp);
        cp = next;
    }
    FreeBlock(buffer->start);
    FreeBlock(buffer);
}

void MoveCursorForward(bufferADT buffer)
{
    if (buffer->cursor->next != buffer->start) {
        buffer->cursor = buffer->cursor->next;
    }
}

void MoveCursorBackward(bufferADT buffer)
{
    if (buffer->cursor != buffer->start) {
        buffer->cursor = buffer->cursor->prev;
    }
}

void MoveCursorToStart(bufferADT buffer)
{
    buffer->cursor = buffer->start;
}

void MoveCursorToEnd(bufferADT buffer)
{
    buffer->cursor = buffer->start->prev;
}

/*
 * Implementation notes: InsertCharacter, DeleteCharacter
 * ------------------------------------------------------
 * Because the list is circular and has a dummy cell, the cell
 * before and the cell after the affected position always exist,
 * and the same four pointer assignments (two for a deletion)
 * work at the beginning, in the middle and at the end.
 */

void InsertCharacter(bufferADT buffer, char ch)
{
    cellT *cp;

    cp = New(cellT *);
    cp->ch = ch;
    cp->prev = buffer->cursor;
    cp->next = buffer->cursor->next;
    cp->prev->next = cp;
    cp->next->prev = cp;
    buffer->cursor = cp;
}

void DeleteCharacter(bufferADT buffer)
{
    cellT *cp;

    cp = buffer->cursor->next;
    if (cp != buffer->start) {
        cp->prev->next = cp->next;
        cp->next->prev = cp->prev;
        FreeBlock(cp);
    }
}

void DisplayBuffer(bufferADT buffer)
{
    cellT *cp;

    for (cp = buffer->start->next; cp != buffer->start; cp = cp->next) {
        printf(" %c", cp->ch);
    }
    printf("\n");
    for (cp = buffer->start; cp != buffer->cursor; cp = cp->next) {
        printf("  ");
    }
    printf("^\n");
}
