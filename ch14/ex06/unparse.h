/*
 * File: unparse.h
 * ---------------
 * Exercise 14.6: interface of the function that turns an expression
 * tree back into text.  Exercises 3, 8, 9 and 10 use it to display
 * their results.
 */

#ifndef _unparse_h
#define _unparse_h

#include "genlib.h"
#include "exp.h"

/*
 * Function: Unparse
 * Usage: Unparse(exp);
 * --------------------
 * This function displays exp on the screen in the usual
 * mathematical notation, with a space on each side of every
 * operator.  Parentheses appear only where the tree could not be
 * read back correctly without them.  No newline is printed.
 */

void Unparse(expressionADT exp);

#endif
