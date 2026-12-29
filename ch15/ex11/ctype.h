/*
 * File: ctype.h
 * -------------
 * Chapter 15, exercise 11.
 * This interface is a simplified version of the ANSI ctype.h
 * interface.  It exports five of the functions that classify
 * characters.  A program that includes this file with
 *
 *     #include "ctype.h"
 *
 * gets these definitions instead of the ones of the standard
 * library.  As in the standard interface, the argument must be
 * a character code between 0 and 255 or the constant EOF.  The
 * implementation assumes that the character set is ASCII.
 */

#ifndef _simple_ctype_h
#define _simple_ctype_h

#include "genlib.h"

/*
 * Functions: isdigit, islower, isupper, isalpha, isalnum
 * Usage: if (isdigit(ch)) . . .
 * ------------------------------------------------------
 * These functions return TRUE if ch is, respectively, a decimal
 * digit, a lowercase letter, an uppercase letter, a letter of
 * either case, and a letter or a digit.
 */

bool isdigit(int ch);
bool islower(int ch);
bool isupper(int ch);
bool isalpha(int ch);
bool isalnum(int ch);

#endif
