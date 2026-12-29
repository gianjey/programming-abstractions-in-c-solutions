/*
 * File: parser.h
 * --------------
 * Interface to the expression parser.  The exported functions
 * follow the parser.h interface of chapter 14 of the book; the
 * implementation in parser.c was written for this repository.
 */

#ifndef _parser_h
#define _parser_h

#include "exp.h"
#include "scanadt.h"

/*
 * Function: ParseExp
 * Usage: exp = ParseExp(scanner);
 * -------------------------------
 * This function parses all the tokens left in the scanner as
 * one expression and returns its tree.  It calls Error if the
 * tokens do not form exactly one legal expression.
 */

expressionADT ParseExp(scannerADT scanner);

/*
 * Functions: ReadE, ReadT
 * Usage: exp = ReadE(scanner, prec);
 *        exp = ReadT(scanner);
 * ----------------------------------
 * ReadE reads the longest expression whose operators all have a
 * precedence greater than prec and leaves the rest of the tokens
 * in the scanner.  ReadT reads one term: an integer, an
 * identifier or an expression in parentheses.
 */

expressionADT ReadE(scannerADT scanner, int prec);
expressionADT ReadT(scannerADT scanner);

/*
 * Function: Precedence
 * Usage: prec = Precedence(token);
 * --------------------------------
 * This function returns the precedence of an operator token,
 * or 0 if the token is not an operator.
 */

int Precedence(string token);

#endif
