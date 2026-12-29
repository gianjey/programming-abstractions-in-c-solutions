/*
 * File: listbuf.c
 * ---------------
 * Linked-list implementation of the buffer.h interface, as
 * described in section 9.5 of the book: one cell per character,
 * preceded by a dummy cell.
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

/* Private function prototypes */

static bool IsWordChar(char ch);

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
 * Implementation notes: MoveCursorForwardWord, DeleteWord
 * -------------------------------------------------------
 * The character after the cursor is in the cell cursor->link, so
 * going forward is a matter of following or removing links.
 */

void MoveCursorForwardWord(bufferADT buffer)
{
    while (buffer->cursor->link != NULL
           && !IsWordChar(buffer->cursor->link->ch)) {
        buffer->cursor = buffer->cursor->link;
    }
    while (buffer->cursor->link != NULL
           && IsWordChar(buffer->cursor->link->ch)) {
        buffer->cursor = buffer->cursor->link;
    }
}

void DeleteWord(bufferADT buffer)
{
    while (buffer->cursor->link != NULL
           && !IsWordChar(buffer->cursor->link->ch)) {
        DeleteCharacter(buffer);
    }
    while (buffer->cursor->link != NULL
           && IsWordChar(buffer->cursor->link->ch)) {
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

    wordStart = buffer->start;
    for (cp = buffer->start; cp != buffer->cursor; cp = cp->link) {
        if (IsWordChar(cp->link->ch)
            && (cp == buffer->start || !IsWordChar(cp->ch))) {
            wordStart = cp;
        }
    }
    buffer->cursor = wordStart;
}

/* Private functions */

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
