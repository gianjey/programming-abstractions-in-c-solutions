/*
 * File: lexicon.h
 * ---------------
 * Interface to the lexicon abstraction used by the solutions of
 * chapter 8.  A lexicon is a list of words: it can tell whether a
 * string is one of its words, but stores no definitions.
 *
 * The names and prototypes are those of the lexicon.h interface
 * given in the book (Figure 8-9), extended with the two
 * prefix functions of exercise 14;
 * the file itself was written for this repository.
 *
 * Letter case is not significant: words are stored in lower case
 * and every lookup ignores the case of its argument.
 */

#ifndef _lexicon_h
#define _lexicon_h

#include "genlib.h"

/*
 * Type: lexiconADT
 * ----------------
 * The abstract type of a lexicon.  Its representation is private
 * to lexicon.c.
 */

typedef struct lexiconCDT *lexiconADT;

/*
 * Function: NewLexicon
 * Usage: lexicon = NewLexicon();
 * ------------------------------
 * Creates a new lexicon that contains no words.
 */

lexiconADT NewLexicon(void);

/*
 * Function: FreeLexicon
 * Usage: FreeLexicon(lexicon);
 * ----------------------------
 * Frees the storage of the lexicon, including its words.
 */

void FreeLexicon(lexiconADT lexicon);

/*
 * Function: ClearLexicon
 * Usage: ClearLexicon(lexicon);
 * -----------------------------
 * Removes all the words, leaving the lexicon as it was when it was
 * created.
 */

void ClearLexicon(lexiconADT lexicon);

/*
 * Function: ReadLexiconFile
 * Usage: ReadLexiconFile(lexicon, filename);
 * ------------------------------------------
 * Replaces the contents of the lexicon with the words stored in
 * the named text file, which must contain one word per line.
 * Blank lines are skipped and repeated words are stored once.  If
 * the file cannot be opened, or memory runs out, the function
 * calls Error.
 */

void ReadLexiconFile(lexiconADT lexicon, string filename);

/*
 * Function: AddWordToLexicon
 * Usage: AddWordToLexicon(lexicon, word);
 * ---------------------------------------
 * Adds the word to the lexicon.  Adding a word that is already
 * present has no effect.
 */

void AddWordToLexicon(lexiconADT lexicon, string word);

/*
 * Function: WordsInLexicon
 * Usage: n = WordsInLexicon(lexicon);
 * -----------------------------------
 * Returns the number of words in the lexicon.
 */

long WordsInLexicon(lexiconADT lexicon);

/*
 * Function: IsWord
 * Usage: flag = IsWord(lexicon, word);
 * ------------------------------------
 * Returns TRUE if the word is in the lexicon.
 */

bool IsWord(lexiconADT lexicon, string word);

/*
 * Function: IsPrefix
 * Usage: flag = IsPrefix(lexicon, prefix);
 * ----------------------------------------
 * Returns TRUE if prefix is a word of the lexicon or the beginning
 * of at least one of its words.  The empty string is a prefix of
 * every word, so it is a prefix unless the lexicon is empty.
 */

bool IsPrefix(lexiconADT lexicon, string prefix);

/*
 * Function: GetWordFromPrefix
 * Usage: word = GetWordFromPrefix(lexicon, prefix);
 * -------------------------------------------------
 * Returns a word of the lexicon that begins with prefix, or NULL
 * if there is none.  The word returned is the first one in
 * alphabetical order, which is prefix itself when prefix is a
 * word.  The result is a newly allocated copy that the client may
 * free.
 */

string GetWordFromPrefix(lexiconADT lexicon, string prefix);

#endif
