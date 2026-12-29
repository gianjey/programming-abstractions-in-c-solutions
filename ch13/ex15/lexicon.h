/*
 * File: lexicon.h
 * ---------------
 * Chapter 13, programming exercise 15.
 *
 * This file is the interface to the lexicon abstraction, a list
 * of words that can only be asked whether it contains a given
 * word.  The type and the prototypes are those of the lexicon.h
 * interface in Figure 8-9 of the book (Chapter 8, exercise 12);
 * the comments are new.  In the implementation supplied here a
 * word is a nonempty sequence of the letters A to Z, and upper
 * and lower case are not distinguished.
 */

#ifndef _lexicon_h
#define _lexicon_h

#include "genlib.h"

/*
 * Type: lexiconADT
 * ----------------
 * This is the abstract type for a lexicon.
 */

typedef struct lexiconCDT *lexiconADT;

/*
 * Function: NewLexicon
 * Usage: lexicon = NewLexicon();
 * ------------------------------
 * This function creates an empty lexicon.
 */

lexiconADT NewLexicon(void);

/*
 * Function: FreeLexicon
 * Usage: FreeLexicon(lexicon);
 * ----------------------------
 * This function frees all the storage used by the lexicon.
 */

void FreeLexicon(lexiconADT lexicon);

/*
 * Function: ClearLexicon
 * Usage: ClearLexicon(lexicon);
 * -----------------------------
 * This function removes every word, leaving the lexicon as it
 * was when it was created.
 */

void ClearLexicon(lexiconADT lexicon);

/*
 * Function: ReadLexiconFile
 * Usage: ReadLexiconFile(lexicon, filename);
 * ------------------------------------------
 * This function replaces the contents of the lexicon with the
 * words in the named file, which must contain one word per line
 * (blank lines are ignored).  It calls Error if the file cannot
 * be opened or if a line is not a legal word.
 */

void ReadLexiconFile(lexiconADT lexicon, string filename);

/*
 * Function: AddWordToLexicon
 * Usage: AddWordToLexicon(lexicon, word);
 * ---------------------------------------
 * This function adds a word to the lexicon; adding a word that
 * is already there has no effect.  It calls Error if the word is
 * empty or contains a character that is not a letter.
 */

void AddWordToLexicon(lexiconADT lexicon, string word);

/*
 * Function: WordsInLexicon
 * Usage: n = WordsInLexicon(lexicon);
 * -----------------------------------
 * This function returns the number of different words in the
 * lexicon.
 */

long WordsInLexicon(lexiconADT lexicon);

/*
 * Function: IsWord
 * Usage: if (IsWord(lexicon, word)) . . .
 * ---------------------------------------
 * This function returns TRUE if the word is in the lexicon.  A
 * string that could not be a word (the empty string, or one with
 * characters other than letters) simply gives FALSE.
 */

bool IsWord(lexiconADT lexicon, string word);

#endif
