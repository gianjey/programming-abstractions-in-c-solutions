/*
 * File: listbuf.c
 * ---------------
 * Chapter 9, exercise 11.  Linked-list implementation of the
 * buffer.h interface that does not use a dummy cell.  The list
 * has exactly one cell per character, and a cursor placed before
 * the first character is represented by NULL.  The price is that
 * every function that looks at the cursor has to test for NULL
 * and treat the beginning of the buffer as a case of its own.
 *
 * The file was written for this repository: it follows the
 * design the exercise prescribes, not the code of the book.
 */

#include <stdio.h>
#include "genlib.h"
#include "buffer.h"

/*
 * Type: cellT
 * -----------
 * A cell holds the pointer to the cell that follows it in the
 * list (NULL in the last cell) and one character.
 */

typedef struct cellT {
    struct cellT *next;
    char letter;
} cellT;

/*
 * Type: bufferCDT
 * ---------------
 * first points to the cell of the first character, or is NULL
 * if the buffer is empty.  cursor points to the cell of the
 * character just before the cursor, or is NULL if the cursor is
 * at the beginning of the buffer.
 */

struct bufferCDT {
    cellT *first;
    cellT *cursor;
};

/* Exported entries */

bufferADT NewBuffer(void)
{
    bufferADT buffer;

    buffer = New(bufferADT);
    buffer->first = NULL;
    buffer->cursor = NULL;
    return (buffer);
}

/*
 * Implementation notes: FreeBuffer
 * --------------------------------
 * The cells are taken off the front of the list one at a time;
 * each one is freed only after the first field has moved on to
 * its successor, so no freed cell is ever looked at.
 */

void FreeBuffer(bufferADT buffer)
{
    cellT *doomed;

    while (buffer->first != NULL) {
        doomed = buffer->first;
        buffer->first = doomed->next;
        FreeBlock(doomed);
    }
    FreeBlock(buffer);
}

/*
 * Implementation notes: MoveCursorForward
 * ---------------------------------------
 * The cell that follows the cursor is the first cell of the list
 * when the cursor is NULL and the successor of the cursor cell
 * otherwise.  If there is such a cell, it becomes the cursor.
 */

void MoveCursorForward(bufferADT buffer)
{
    cellT *ahead;

    if (buffer->cursor == NULL) {
        ahead = buffer->first;
    } else {
        ahead = buffer->cursor->next;
    }
    if (ahead != NULL) buffer->cursor = ahead;
}

/*
 * Implementation notes: MoveCursorBackward
 * ----------------------------------------
 * With a NULL cursor there is nothing to do.  Otherwise the list
 * is walked from its first cell up to the cursor cell while
 * behind trails one cell back.  When the cursor cell is the
 * first one the loop does not run at all and behind keeps its
 * initial value, NULL, which is precisely the representation of
 * the cursor at the beginning of the buffer.
 */

void MoveCursorBackward(bufferADT buffer)
{
    cellT *cp, *behind;

    if (buffer->cursor == NULL) return;
    behind = NULL;
    for (cp = buffer->first; cp != buffer->cursor; cp = cp->next) {
        behind = cp;
    }
    buffer->cursor = behind;
}

void MoveCursorToStart(bufferADT buffer)
{
    buffer->cursor = NULL;
}

/*
 * Implementation notes: MoveCursorToEnd
 * -------------------------------------
 * The function visits the cells that follow the cursor (all of
 * them if the cursor is NULL) and makes each one the cursor in
 * turn, so the cursor ends up on the last cell.  If the buffer
 * is empty nothing is visited and the cursor stays NULL.
 */

void MoveCursorToEnd(bufferADT buffer)
{
    cellT *cp;

    if (buffer->cursor == NULL) {
        cp = buffer->first;
    } else {
        cp = buffer->cursor->next;
    }
    while (cp != NULL) {
        buffer->cursor = cp;
        cp = cp->next;
    }
}

/*
 * Implementation notes: InsertCharacter, DeleteCharacter
 * ------------------------------------------------------
 * The pointer to update is the one that leads to the cell after
 * the cursor: the first field of the buffer when the cursor is
 * NULL, the next field of the cursor cell otherwise.  Once the
 * address of that pointer is in the variable link, the two cases
 * are handled by the same statements.
 */

void InsertCharacter(bufferADT buffer, char ch)
{
    cellT *fresh, **link;

    if (buffer->cursor == NULL) {
        link = &buffer->first;
    } else {
        link = &buffer->cursor->next;
    }
    fresh = New(cellT *);
    fresh->letter = ch;
    fresh->next = *link;
    *link = fresh;
    buffer->cursor = fresh;
}

void DeleteCharacter(bufferADT buffer)
{
    cellT *doomed, **link;

    if (buffer->cursor == NULL) {
        link = &buffer->first;
    } else {
        link = &buffer->cursor->next;
    }
    doomed = *link;
    if (doomed == NULL) return;
    *link = doomed->next;
    FreeBlock(doomed);
}

/*
 * Implementation notes: DisplayBuffer
 * -----------------------------------
 * One pass over the list prints the characters and, by counting
 * them, finds how many precede the cursor: that is the count
 * reached at the cursor cell.  A NULL cursor never matches a
 * cell, which leaves the number at zero, as it must be.  The
 * caret goes two columns further for each of those characters.
 */

void DisplayBuffer(bufferADT buffer)
{
    cellT *cp;
    int count, before;

    count = before = 0;
    for (cp = buffer->first; cp != NULL; cp = cp->next) {
        printf(" %c", cp->letter);
        count++;
        if (cp == buffer->cursor) before = count;
    }
    printf("\n%*s^\n", 2 * before, "");
}
