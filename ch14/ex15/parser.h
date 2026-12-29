/*
 * File: parser.h
 * --------------
 * Exercise 14.15: interface to the expression parser of the
 * interpreter that represents expressions as s-expressions.  The
 * functions are those of the parser.h interface of the chapter,
 * but they return a sexpADT instead of an expressionADT:
 *
 *     an integer constant   becomes a numeric atom
 *     a variable            becomes a symbolic atom
 *     lhs op rhs            becomes the list (op lhs rhs), whose
 *                           first element is the atom named op
 *
 * For example y = 3 * (x + 1) becomes (= y (* 3 (+ x 1))).
 */

#ifndef _parser_h
#define _parser_h

#include "sexp.h"
#include "scanadt.h"

/*
 * Function: ParseExp
 * Usage: exp = ParseExp(scanner);
 * -------------------------------
 * This function parses all the tokens left in the scanner as
 * one expression and returns its s-expression.  It calls Error if the
 * tokens do not form exactly one legal expression.
 */

sexpADT ParseExp(scannerADT scanner);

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

sexpADT ReadE(scannerADT scanner, int prec);
sexpADT ReadT(scannerADT scanner);

/*
 * Function: Precedence
 * Usage: prec = Precedence(token);
 * --------------------------------
 * This function returns the precedence of an operator token,
 * or 0 if the token is not an operator.
 */

int Precedence(string token);

#endif
