/*
 * File: buffer.h
 * --------------
 * Interface for the editor buffer abstraction of Chapter 9.  The
 * names and the behavior of the exported functions follow the
 * buffer.h interface given in the book (Figure 9-1); the text of
 * this file is my own.
 *
 * Extension for exercise 5: the word operations
 * MoveCursorForwardWord, MoveCursorBackwardWord and DeleteWord.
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
 * Functions: MoveCursorForwardWord, MoveCursorBackwardWord
 * Usage: MoveCursorForwardWord(buffer);
 *        MoveCursorBackwardWord(buffer);
 * ------------------------------------------
 * These functions move the cursor by one word.  A word is a
 * maximal run of letters and digits.  MoveCursorForwardWord
 * skips the non-alphanumeric characters that follow the cursor,
 * if any, and then the word after them, leaving the cursor at
 * the end of that word.  MoveCursorBackwardWord does the same
 * in the opposite direction and leaves the cursor at the
 * beginning of the preceding word.  If there is no word in the
 * given direction, the cursor ends up at the corresponding end
 * of the buffer.
 */

void MoveCursorForwardWord(bufferADT buffer);
void MoveCursorBackwardWord(bufferADT buffer);

/*
 * Function: DeleteWord
 * Usage: DeleteWord(buffer);
 * --------------------------
 * Deletes the characters that MoveCursorForwardWord would move
 * across: the non-alphanumeric characters after the cursor and
 * the word that follows them.  The cursor does not move.
 */

void DeleteWord(bufferADT buffer);

#endif
