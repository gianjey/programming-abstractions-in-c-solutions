/*
 * File: parser.h
 * --------------
 * This interface exports the parser of the expression
 * interpreter.  It follows the parser.h interface of Chapter 14
 * of the book.
 */

#ifndef _parser_h
#define _parser_h

#include "exp.h"
#include "scanadt.h"

/*
 * Function: ParseExp
 * Usage: exp = ParseExp(scanner);
 * -------------------------------
 * This function reads an expression from the scanner, which
 * must ignore spaces, and returns its expression tree.  All the
 * tokens of the scanner must be used up; anything that does not
 * fit the grammar is reported with Error.
 */

expressionADT ParseExp(scannerADT scanner);

#endif
