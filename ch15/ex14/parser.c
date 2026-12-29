/*
 * File: parser.c
 * --------------
 * Chapter 15, exercise 14.
 * This file implements the parser.h interface with a recursive
 * descent parser organized like the one in Chapter 14 of the
 * book (ReadE reads an expression and uses operator precedence
 * to decide how far to go, ReadT reads a term).  The grammar of
 * a term has one more alternative for sets:
 *
 *     E  ->  T
 *     E  ->  E op E
 *
 *     T  ->  integer
 *     T  ->  identifier
 *     T  ->  ( E )
 *     T  ->  - T
 *     T  ->  { }
 *     T  ->  { L }
 *
 *     L  ->  E
 *     L  ->  E , L
 *
 * The elements of a set are full expressions, so that a set can
 * be written as {0, 2, 2 * 2, n + 1}.  The rule for a minus
 * sign in front of a term is a small extension that makes it
 * possible to write negative numbers.
 */

#include <stdio.h>
#include <ctype.h>
#include "genlib.h"
#include "strlib.h"
#include "scanadt.h"
#include "exp.h"
#include "parser.h"

/* Private function prototypes */

static expressionADT ReadE(scannerADT scanner, int prec);
static expressionADT ReadT(scannerADT scanner);
static expressionADT ReadSet(scannerADT scanner);
static int Precedence(string token);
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

/* Private functions */

/*
 * Function: ReadE
 * Usage: exp = ReadE(scanner, prec);
 * ----------------------------------
 * This function reads an expression: a term followed by any
 * number of operators and operands, as long as the operators
 * bind more tightly than prec, the precedence of the operator
 * that precedes the expression (0 if there is none).  A token
 * that is not an operator has precedence 0 and therefore ends
 * the expression; it is given back to the scanner.  The right
 * operand of = is read with a lower precedence, which makes
 * assignment group to the right as in C: a = b = 3.
 */

static expressionADT ReadE(scannerADT scanner, int prec)
{
    expressionADT exp, rhs;
    string token;
    int newPrec;

    exp = ReadT(scanner);
    while (TRUE) {
        token = ReadToken(scanner);
        newPrec = Precedence(token);
        if (newPrec <= prec) break;
        if (token[0] == '=') {
            rhs = ReadE(scanner, newPrec - 1);
        } else {
            rhs = ReadE(scanner, newPrec);
        }
        exp = NewCompoundExp(token[0], exp, rhs);
    }
    SaveToken(scanner, token);
    return (exp);
}

/*
 * Function: ReadT
 * Usage: exp = ReadT(scanner);
 * ----------------------------
 * This function reads a term.  The first token decides which
 * rule of the grammar applies.
 */

static expressionADT ReadT(scannerADT scanner)
{
    expressionADT exp;
    string token;

    token = ReadToken(scanner);
    if (StringEqual(token, "(")) {
        exp = ReadE(scanner, 0);
        if (!StringEqual(ReadToken(scanner), ")")) {
            Error("Unbalanced parentheses");
        }
    } else if (StringEqual(token, "{")) {
        exp = ReadSet(scanner);
    } else if (StringEqual(token, "-")) {
        exp = NewCompoundExp('-', NewIntegerExp(0), ReadT(scanner));
    } else if (isdigit((unsigned char) token[0])) {
        if (!IsInteger(token)) Error("Illegal number %s", token);
        exp = NewIntegerExp(StringToInteger(token));
    } else if (isalpha((unsigned char) token[0])) {
        exp = NewIdentifierExp(token);
    } else if (StringEqual(token, "")) {
        Error("The expression is incomplete");
    } else {
        Error("Illegal term in expression: %s", token);
    }
    return (exp);
}

/*
 * Function: ReadSet
 * Usage: exp = ReadSet(scanner);
 * ------------------------------
 * This function reads the rest of a set after its opening
 * brace: either the closing brace at once or a list of
 * expressions separated by commas and followed by the closing
 * brace.  Each element is read by ReadE with precedence 0, which
 * stops at the comma or at the brace because neither is an
 * operator.
 */

static expressionADT ReadSet(scannerADT scanner)
{
    expressionADT exp;
    string token;

    exp = NewSetExp();
    token = ReadToken(scanner);
    if (StringEqual(token, "}")) return (exp);
    SaveToken(scanner, token);
    while (TRUE) {
        AddSetExpElement(exp, ReadE(scanner, 0));
        token = ReadToken(scanner);
        if (StringEqual(token, "}")) break;
        if (!StringEqual(token, ",")) {
            Error("Missing , or } in a set");
        }
    }
    return (exp);
}

/*
 * Function: Precedence
 * Usage: prec = Precedence(token);
 * --------------------------------
 * This function returns the precedence of an operator, or 0 if
 * the token is not an operator.
 */

static int Precedence(string token)
{
    if (StringLength(token) > 1) return (0);
    switch (token[0]) {
      case '=': return (1);
      case '+': case '-': return (2);
      case '*': case '/': return (3);
      default:  return (0);
    }
}

/*
 * Function: IsInteger
 * Usage: if (IsInteger(token)) . . .
 * ----------------------------------
 * This function returns TRUE if the token consists of digits
 * only and is short enough to fit in an int.
 */

static bool IsInteger(string token)
{
    int i;

    for (i = 0; token[i] != '\0'; i++) {
        if (!isdigit((unsigned char) token[i])) return (FALSE);
    }
    return (i >= 1 && i <= 9);
}
