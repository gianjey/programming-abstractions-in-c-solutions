/*
 * File: parser.c
 * --------------
 * Exercises 14.9 and 14.10: parser extended with the power
 * operator ^, which the differentiation rules need.  It is
 * ../common/parser.c with one more operator.
 *
 * This file implements the parser.h interface with a recursive-
 * descent parser driven by operator precedence, the technique
 * described in chapter 14 of the book.
 *
 * Operators:   =       precedence 1, groups right to left
 *              + -     precedence 2, group left to right
 *              * /     precedence 3, group left to right
 *              ^       precedence 4, groups right to left
 */

#include <stdio.h>
#include <ctype.h>
#include "genlib.h"
#include "strlib.h"
#include "scanadt.h"
#include "exp.h"
#include "parser.h"

/* Private function prototypes */

static bool IsRightAssociative(string token);
static bool IsInteger(string token);

/* Exported entries */

expressionADT ParseExp(scannerADT scanner)
{
    expressionADT exp;

    exp = ReadE(scanner, 0);
    if (MoreTokensExist(scanner)) {
        Error("ParseExp: %s unexpected", ReadToken(scanner));
    }
    return (exp);
}

/*
 * Implementation notes: ReadE
 * ---------------------------
 * After reading a term, the function keeps absorbing operators
 * as long as they bind more tightly than prec.  The right operand
 * of an operator is read by a recursive call at the precedence of
 * that operator, which makes operators of equal precedence group
 * to the left.  For a right-associative operator (= and ^)
 * the recursive call uses a precedence one lower, so that
 * a = b = 3 is read as a = (b = 3).
 */

expressionADT ReadE(scannerADT scanner, int prec)
{
    expressionADT exp, rhs;
    string token;
    int newPrec;

    exp = ReadT(scanner);
    while (TRUE) {
        token = ReadToken(scanner);
        newPrec = Precedence(token);
        if (newPrec <= prec) break;
        if (IsRightAssociative(token)) {
            rhs = ReadE(scanner, newPrec - 1);
        } else {
            rhs = ReadE(scanner, newPrec);
        }
        exp = NewCompoundExp(token[0], exp, rhs);
    }
    SaveToken(scanner, token);
    return (exp);
}

expressionADT ReadT(scannerADT scanner)
{
    expressionADT exp;
    string token;

    exp = NULL;
    token = ReadToken(scanner);
    if (StringEqual(token, "(")) {
        exp = ReadE(scanner, 0);
        if (!StringEqual(ReadToken(scanner), ")")) {
            Error("Unbalanced parentheses");
        }
    } else if (isdigit((unsigned char) token[0])) {
        if (!IsInteger(token)) Error("Illegal number %s", token);
        exp = NewIntegerExp(StringToInteger(token));
    } else if (isalpha((unsigned char) token[0])) {
        exp = NewIdentifierExp(token);
    } else if (StringEqual(token, "")) {
        Error("Expression is incomplete");
    } else {
        Error("Illegal term in expression: %s", token);
    }
    return (exp);
}

int Precedence(string token)
{
    if (StringLength(token) != 1) return (0);
    switch (token[0]) {
      case '=': return (1);
      case '+': case '-': return (2);
      case '*': case '/': return (3);
      case '^': return (4);
      default:  return (0);
    }
}

/* Private functions */

/*
 * Function: IsRightAssociative
 * Usage: if (IsRightAssociative(token)) . . .
 * -------------------------------------------
 * This function returns TRUE for the operators that group from
 * right to left.
 */

static bool IsRightAssociative(string token)
{
    return (StringEqual(token, "=") || StringEqual(token, "^"));
}

/*
 * Function: IsInteger
 * Usage: if (IsInteger(token)) . . .
 * ----------------------------------
 * This function returns TRUE if token consists only of digits.
 */

static bool IsInteger(string token)
{
    int i;

    for (i = 0; token[i] != '\0'; i++) {
        if (!isdigit((unsigned char) token[i])) return (FALSE);
    }
    return (i > 0);
}
