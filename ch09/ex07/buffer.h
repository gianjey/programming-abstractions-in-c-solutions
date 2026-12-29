/*
 * File: buffer.h
 * --------------
 * Interface for the editor buffer abstraction of Chapter 9.  The
 * names and the behavior of the exported functions follow the
 * buffer.h interface given in the book (Figure 9-1); the text of
 * this file is my own.
 *
 * Extension for exercise 6, used unchanged by exercise 7: the copy
 * and paste operations CopyFromBuffer and PasteIntoBuffer.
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

/*
 * Function: CopyFromBuffer
 * Usage: CopyFromBuffer(buffer, count);
 * -------------------------------------
 * Saves a copy of the count characters that follow the cursor in
 * a storage area that belongs to the buffer, replacing whatever
 * was saved there before.  If fewer than count characters follow
 * the cursor, only those are saved; if count is zero or negative
 * the saved text becomes empty.  The contents of the buffer and
 * the cursor do not change.
 */

void CopyFromBuffer(bufferADT buffer, int count);

/*
 * Function: PasteIntoBuffer
 * Usage: PasteIntoBuffer(buffer);
 * -------------------------------
 * Inserts the text saved by the last call to CopyFromBuffer at
 * the cursor position and leaves the cursor after the inserted
 * text.  The saved text is not changed, so it can be pasted any
 * number of times.  If nothing has been saved the call has no
 * effect.
 */

void PasteIntoBuffer(bufferADT buffer);

#endif
