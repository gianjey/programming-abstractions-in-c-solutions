/*
 * File: randword.h
 * ----------------
 * Chapter 3, programming exercise 13.
 * This interface exports functions for choosing a word at random
 * from a dictionary kept in a data file.
 */

#ifndef _randword_h
#define _randword_h

#include "genlib.h"

/*
 * Function: InitDictionary
 * Usage: InitDictionary(filename);
 * --------------------------------
 * Reads the list of words in the named data file, which contains
 * one word per line, and keeps it inside the package.  Blank
 * lines are skipped.  This function must be called before
 * ChooseRandomWord; calling it again replaces the old list.  It
 * is an error if the file cannot be opened, contains no words,
 * or contains more words than the package can hold (1000).
 */

void InitDictionary(string filename);

/*
 * Function: ChooseRandomWord
 * Usage: word = ChooseRandomWord();
 * ---------------------------------
 * Returns a word chosen at random from the dictionary, exactly as
 * it is written in the file.  The string belongs to the package
 * and must not be changed by the client.  The choice is made with
 * the random.h library; a client that wants a different sequence
 * of words on each run should call Randomize once at the start.
 */

string ChooseRandomWord(void);

#endif
