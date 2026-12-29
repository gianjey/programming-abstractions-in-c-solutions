/*
 * File: printsexp.h
 * -----------------
 * Exercise 14.13: interface of the s-expression printer.
 */

#ifndef _printsexp_h
#define _printsexp_h

#include "genlib.h"
#include "sexp.h"

/*
 * Function: PrintSexp
 * Usage: PrintSexp(sx);
 * ---------------------
 * This function displays sx on the screen in parenthesized list
 * notation, for example ((1 2) (buckle my shoe)).  The empty list
 * is displayed as ().  No newline is printed.
 */

void PrintSexp(sexpADT sx);

#endif
