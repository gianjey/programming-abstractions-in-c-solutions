/*
 * File: readsexp.h
 * ----------------
 * Exercise 14.12: interface of the s-expression reader.
 */

#ifndef _readsexp_h
#define _readsexp_h

#include "genlib.h"
#include "scanadt.h"
#include "sexp.h"

/*
 * Function: ReadSexp
 * Usage: sx = ReadSexp(scanner);
 * ------------------------------
 * This function reads the next s-expression from the tokens of
 * the scanner (which must ignore spaces) and leaves the following
 * tokens unread.  The legal forms are given by the grammar
 *
 *     S -> integer          a numeric atom
 *     S -> identifier       a symbolic atom
 *     S -> ( )              the empty list NIL
 *     S -> ( L )            the list of the s-expressions in L
 *     L -> S
 *     L -> S L
 *
 * The function calls Error if the tokens do not match it.
 */

sexpADT ReadSexp(scannerADT scanner);

#endif
