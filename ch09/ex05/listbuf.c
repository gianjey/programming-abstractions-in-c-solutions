/*
 * File: listbuf.c
 * ---------------
 * Linked-list implementation of the buffer.h interface.  The
 * representation is the one described in section 9.5 of the
 * book (one cell per character, preceded by a dummy cell); the
 * code was written for this repository.
 *
 * Chapter 9, exercise 5: this version adds the word operations
 * MoveCursorForwardWord, MoveCursorBackwardWord and DeleteWord.
 */

#include <stdio.h>
#include <ctype.h>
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
 * dummy is the dummy cell that begins the list: it is stored in
 * the buffer structure itself, its letter field is not used and
 * its next field leads to the cell of the first character.
 * cursor points to the cell that holds the character just before
 * the cursor; when the cursor is at the beginning of the buffer
 * it points to the dummy cell.
 */

struct bufferCDT {
    cellT dummy;
    cellT *cursor;
};

/* Private function prototypes */

static cellT *InsertAfter(cellT *place, char ch);
static void RemoveAfter(cellT *place);
static void FreeList(cellT *list);
static bool IsWordChar(char ch);

/* Exported entries */

/*
 * Implementation notes: NewBuffer
 * -------------------------------
 * The dummy cell is part of the buffer structure, so an empty
 * buffer needs a single allocation: its dummy cell has no
 * successor and the cursor refers to the dummy cell.
 */

bufferADT NewBuffer(void)
{
    bufferADT buffer;

    buffer = New(bufferADT);
    buffer->dummy.next = NULL;
    buffer->cursor = &buffer->dummy;
    return (buffer);
}

void FreeBuffer(bufferADT buffer)
{
    FreeList(buffer->dummy.next);
    FreeBlock(buffer);
}

void MoveCursorForward(bufferADT buffer)
{
    cellT *ahead;

    ahead = buffer->cursor->next;
    if (ahead != NULL) buffer->cursor = ahead;
}

/*
 * Implementation notes: MoveCursorBackward
 * ----------------------------------------
 * A cell does not know which cell comes before it, so the list
 * has to be searched from the dummy cell for the one whose
 * successor is the cursor cell.  This is what makes the
 * operation linear in this representation.
 */

void MoveCursorBackward(bufferADT buffer)
{
    cellT *cp;

    if (buffer->cursor == &buffer->dummy) return;
    for (cp = &buffer->dummy; cp->next != buffer->cursor; cp = cp->next) {
        /* Empty */
    }
    buffer->cursor = cp;
}

void MoveCursorToStart(bufferADT buffer)
{
    buffer->cursor = &buffer->dummy;
}

void MoveCursorToEnd(bufferADT buffer)
{
    cellT *cp;

    for (cp = buffer->cursor; cp->next != NULL; cp = cp->next) {
        /* Empty */
    }
    buffer->cursor = cp;
}

/*
 * Implementation notes: InsertCharacter, DeleteCharacter
 * ------------------------------------------------------
 * Both operations change only the pointer that leads out of the
 * cursor cell, which exists even at the beginning of the buffer
 * thanks to the dummy cell.  The private functions InsertAfter
 * and RemoveAfter do the pointer work.
 */

void InsertCharacter(bufferADT buffer, char ch)
{
    buffer->cursor = InsertAfter(buffer->cursor, ch);
}

void DeleteCharacter(bufferADT buffer)
{
    if (buffer->cursor->next != NULL) RemoveAfter(buffer->cursor);
}

/*
 * Implementation notes: DisplayBuffer
 * -----------------------------------
 * One pass over the list prints the characters and, by counting
 * them, finds how many precede the cursor: that is the count
 * reached at the cursor cell, or zero if the cursor refers to
 * the dummy cell, which the loop never visits.  The caret goes
 * two columns further for each of those characters.
 */

void DisplayBuffer(bufferADT buffer)
{
    cellT *cp;
    int count, before;

    count = before = 0;
    for (cp = buffer->dummy.next; cp != NULL; cp = cp->next) {
        printf(" %c", cp->letter);
        count++;
        if (cp == buffer->cursor) before = count;
    }
    printf("\n%*s^\n", 2 * before, "");
}

/*
 * Implementation notes: MoveCursorForwardWord, DeleteWord
 * -------------------------------------------------------
 * The character after the cursor is in the cell cursor->next, so
 * going forward is a matter of following or removing links.
 */

void MoveCursorForwardWord(bufferADT buffer)
{
    while (buffer->cursor->next != NULL
           && !IsWordChar(buffer->cursor->next->letter)) {
        buffer->cursor = buffer->cursor->next;
    }
    while (buffer->cursor->next != NULL
           && IsWordChar(buffer->cursor->next->letter)) {
        buffer->cursor = buffer->cursor->next;
    }
}

void DeleteWord(bufferADT buffer)
{
    while (buffer->cursor->next != NULL
           && !IsWordChar(buffer->cursor->next->letter)) {
        DeleteCharacter(buffer);
    }
    while (buffer->cursor->next != NULL
           && IsWordChar(buffer->cursor->next->letter)) {
        DeleteCharacter(buffer);
    }
}

/*
 * Implementation notes: MoveCursorBackwardWord
 * --------------------------------------------
 * The links cannot be followed backward, so the function walks
 * from the start of the list up to the cursor and remembers the
 * last place at which a word begins.  A word begins after the
 * cell cp when the next cell holds a word character and cp is
 * the dummy cell or holds a character that is not part of a
 * word.  The cell remembered at the end is the new cursor; if no
 * word begins before the cursor, that is the dummy cell.  One
 * pass is enough, so the function is O(N) like
 * MoveCursorBackward.
 */

void MoveCursorBackwardWord(bufferADT buffer)
{
    cellT *cp, *wordStart;

    wordStart = &buffer->dummy;
    for (cp = &buffer->dummy; cp != buffer->cursor; cp = cp->next) {
        if (IsWordChar(cp->next->letter)
            && (cp == &buffer->dummy || !IsWordChar(cp->letter))) {
            wordStart = cp;
        }
    }
    buffer->cursor = wordStart;
}

/* Private functions */

/*
 * Function: InsertAfter
 * Usage: cp = InsertAfter(place, ch);
 * -----------------------------------
 * Allocates a cell for the character ch, links it into the list
 * right after the cell place and returns the new cell.
 */

static cellT *InsertAfter(cellT *place, char ch)
{
    cellT *fresh;

    fresh = New(cellT *);
    fresh->letter = ch;
    fresh->next = place->next;
    place->next = fresh;
    return (fresh);
}

/*
 * Function: RemoveAfter
 * Usage: RemoveAfter(place);
 * --------------------------
 * Unlinks and frees the cell that follows the cell place.  The
 * caller guarantees that such a cell exists.
 */

static void RemoveAfter(cellT *place)
{
    cellT *doomed;

    doomed = place->next;
    place->next = doomed->next;
    FreeBlock(doomed);
}

/*
 * Function: FreeList
 * Usage: FreeList(list);
 * ----------------------
 * Frees all the cells of the list that begins with the given
 * cell.  The list may be empty (NULL).  Each cell is detached
 * from the front of the list before it is freed, so no freed
 * cell is ever looked at.
 */

static void FreeList(cellT *list)
{
    cellT *doomed;

    while (list != NULL) {
        doomed = list;
        list = list->next;
        FreeBlock(doomed);
    }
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
