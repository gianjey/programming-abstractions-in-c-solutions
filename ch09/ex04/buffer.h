/*
 * File: buffer.h
 * --------------
 * Interface for the editor buffer abstraction of Chapter 9.  The
 * names and the behavior of the exported functions follow the
 * buffer.h interface given in the book (Figure 9-1); the text of
 * this file is my own.
 *
 * Extension for exercise 4: the predicates CursorAtStart and
 * CursorAtEnd, which let a client find out whether the cursor
 * can still move.
 *
 * A buffer is a sequence of characters together with a cursor
 * that always sits between two characters (or before the first
 * one, or after the last one).
 */

#ifndef _buffer_h
#define _buffer_h

#include "genlib.h"

/*
 * Type: bufferADT
 * ---------------
 * Abstract type of an editor buffer.  The concrete structure is
 * defined by each implementation.
 */

typedef struct bufferCDT *bufferADT;

/*
 * Function: NewBuffer
 * Usage: buffer = NewBuffer();
 * ----------------------------
 * Allocates a new, empty buffer.
 */

bufferADT NewBuffer(void);

/*
 * Function: FreeBuffer
 * Usage: FreeBuffer(buffer);
 * --------------------------
 * Releases all the storage held by the buffer.
 */

void FreeBuffer(bufferADT buffer);

/*
 * Functions: MoveCursorForward, MoveCursorBackward
 * Usage: MoveCursorForward(buffer);
 *        MoveCursorBackward(buffer);
 * ----------------------------------
 * Move the cursor one character toward the end or toward the
 * start of the buffer.  At the corresponding boundary the call
 * does nothing.
 */

void MoveCursorForward(bufferADT buffer);
void MoveCursorBackward(bufferADT buffer);

/*
 * Functions: MoveCursorToStart, MoveCursorToEnd
 * Usage: MoveCursorToStart(buffer);
 *        MoveCursorToEnd(buffer);
 * -------------------------------
 * Move the cursor before the first character or after the last.
 */

void MoveCursorToStart(bufferADT buffer);
void MoveCursorToEnd(bufferADT buffer);

/*
 * Functions: CursorAtStart, CursorAtEnd
 * Usage: if (CursorAtStart(buffer)) . . .
 *        if (CursorAtEnd(buffer)) . . .
 * ---------------------------------------
 * CursorAtStart returns TRUE if the cursor is before the first
 * character of the buffer; CursorAtEnd returns TRUE if it is
 * after the last one.  In an empty buffer both are TRUE.
 */

bool CursorAtStart(bufferADT buffer);
bool CursorAtEnd(bufferADT buffer);

/*
 * Function: InsertCharacter
 * Usage: InsertCharacter(buffer, ch);
 * -----------------------------------
 * Inserts ch at the cursor position and leaves the cursor just
 * after the new character.
 */

void InsertCharacter(bufferADT buffer, char ch);

/*
 * Function: DeleteCharacter
 * Usage: DeleteCharacter(buffer);
 * -------------------------------
 * Deletes the character that follows the cursor.  At the end of
 * the buffer the call does nothing.
 */

void DeleteCharacter(bufferADT buffer);

/*
 * Function: DisplayBuffer
 * Usage: DisplayBuffer(buffer);
 * -----------------------------
 * Prints the contents of the buffer on one line, each character
 * preceded by a space, and on the next line a caret (^) under
 * the cursor position.
 */

void DisplayBuffer(bufferADT buffer);

#endif
