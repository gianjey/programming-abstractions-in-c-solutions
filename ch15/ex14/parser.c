/*
 * File: parser.c
 * --------------
 * Chapter 15, exercise 14.
 * This file implements the parser.h interface.  Like the parser
 * of Chapter 14 of the book it works by recursive descent and
 * settles the grouping of the operators by comparing their
 * precedence; the code was written for this repository, around
 * a table that describes the operators.  The language is the
 * one of Chapter 14 with one more form of operand, the set:
 *
 *     formula  ->  operand
 *     formula  ->  formula operator formula
 *
 *     operand  ->  integer
 *     operand  ->  identifier
 *     operand  ->  ( formula )
 *     operand  ->  - operand
 *     operand  ->  { }
 *     operand  ->  { list }
 *
 *     list     ->  formula
 *     list     ->  formula , list
 *
 * The elements of a set are full formulas, so that a set can be
 * written as {0, 2, 2 * 2, n + 1}.  The rule for a minus sign
 * in front of an operand is a small extension that makes it
 * possible to write negative numbers.
 */

#include <stdio.h>
#include <ctype.h>
#include "genlib.h"
#include "strlib.h"
#include "scanadt.h"
#include "exp.h"
#include "parser.h"

/*
 * Constant: MaxDigits
 * -------------------
 * This is the largest number of digits accepted in an integer;
 * any number that has no more digits than this fits in an int.
 */

#define MaxDigits 9

/*
 * Type: operatorT
 * ---------------
 * This record describes a binary operator: the character that
 * denotes it, its strength (an operator with a greater strength
 * takes its operands first) and the direction in which a chain
 * of operators of that strength is grouped.
 */

typedef struct {
    char symbol;
    int strength;
    bool groupsRight;
} operatorT;

/*
 * Private data: operators
 * -----------------------
 * This is the table of the operators.  Every strength is
 * greater than zero, which is the level used when no operator
 * is waiting for its right operand.
 */

static const operatorT operators[] = {
    { '=', 1, TRUE },
    { '+', 2, FALSE },
    { '-', 2, FALSE },
    { '*', 3, FALSE },
    { '/', 3, FALSE }
};

#define NOperators ((int) (sizeof operators / sizeof operators[0]))

/* Private function prototypes */

static expressionADT ParseFormula(scannerADT scanner, int floor);
static expressionADT ParseOperand(scannerADT scanner);
static expressionADT ParseBraces(scannerADT scanner);
static expressionADT ParseNumber(string token);
static const operatorT *TakeOperator(scannerADT scanner, int floor);
static bool Accept(scannerADT scanner, string expected);

/* Exported entries */

expressionADT ParseExp(scannerADT scanner)
{
    expressionADT exp;

    exp = ParseFormula(scanner, 0);
    if (MoreTokensExist(scanner)) {
        Error("Unexpected %s after the expression", ReadToken(scanner));
    }
    return (exp);
}

/* Private functions */

/*
 * Function: ParseFormula
 * Usage: exp = ParseFormula(scanner, floor);
 * ------------------------------------------
 * This function reads an operand and then as many operators,
 * each with its right operand, as are stronger than floor.  The
 * floor is the level of the operator that is waiting, to the
 * left, for the formula being read (0 if there is none): a
 * weaker or equal operator must be left for that one to take
 * first.  The right operand of an operator is itself a formula,
 * read with the strength of the operator as its floor, so that
 * it stops at the next operator of the same strength and the
 * chain is grouped from the left.  For an operator that groups
 * from the right the floor is one less, which lets the right
 * operand swallow the rest of the chain: a = b = 3.
 */

static expressionADT ParseFormula(scannerADT scanner, int floor)
{
    expressionADT left, right;
    const operatorT *op;
    int rightFloor;

    left = ParseOperand(scanner);
    while ((op = TakeOperator(scanner, floor)) != NULL) {
        rightFloor = op->groupsRight ? op->strength - 1 : op->strength;
        right = ParseFormula(scanner, rightFloor);
        left = NewCompoundExp(op->symbol, left, right);
    }
    return (left);
}

/*
 * Function: ParseOperand
 * Usage: exp = ParseOperand(scanner);
 * -----------------------------------
 * This function reads an operand.  Its first token decides
 * which rule of the grammar applies; a token of the scanner is
 * either a single special character or a run of letters and
 * digits, so looking at the first character is enough.
 */

static expressionADT ParseOperand(scannerADT scanner)
{
    expressionADT exp;
    string token;

    token = ReadToken(scanner);
    switch (token[0]) {
      case '\0':
        Error("The expression is incomplete");
        return (NULL);
      case '(':
        exp = ParseFormula(scanner, 0);
        if (!Accept(scanner, ")")) Error("A closing parenthesis is missing");
        return (exp);
      case '{':
        return (ParseBraces(scanner));
      case '-':
        exp = ParseOperand(scanner);
        return (NewCompoundExp('-', NewIntegerExp(0), exp));
    }
    if (isdigit((unsigned char) token[0])) return (ParseNumber(token));
    if (!isalpha((unsigned char) token[0])) {
        Error("An operand cannot begin with %s", token);
    }
    return (NewIdentifierExp(token));
}

/*
 * Function: ParseBraces
 * Usage: exp = ParseBraces(scanner);
 * ----------------------------------
 * This function reads the rest of a set after its opening
 * brace: either the closing brace at once, or formulas
 * separated by commas and followed by the closing brace.  Each
 * element is read with floor 0 and ends at the comma or at the
 * brace, because neither of them is an operator.
 */

static expressionADT ParseBraces(scannerADT scanner)
{
    expressionADT exp;

    exp = NewSetExp();
    if (Accept(scanner, "}")) return (exp);
    do {
        AddSetExpElement(exp, ParseFormula(scanner, 0));
    } while (Accept(scanner, ","));
    if (!Accept(scanner, "}")) Error("Missing , or } in a set");
    return (exp);
}

/*
 * Function: ParseNumber
 * Usage: exp = ParseNumber(token);
 * --------------------------------
 * This function converts a token that begins with a digit into
 * an integer constant.  The token is rejected if it contains
 * anything but digits or has too many of them.
 */

static expressionADT ParseNumber(string token)
{
    int i, value;

    value = 0;
    for (i = 0; token[i] != '\0'; i++) {
        if (i == MaxDigits || !isdigit((unsigned char) token[i])) {
            Error("Illegal number %s", token);
        }
        value = 10 * value + (token[i] - '0');
    }
    return (NewIntegerExp(value));
}

/*
 * Function: TakeOperator
 * Usage: op = TakeOperator(scanner, floor);
 * -----------------------------------------
 * This function looks at the next token.  If it is an operator
 * stronger than floor, the function consumes it and returns its
 * description.  Otherwise the token is given back to the
 * scanner and the function returns NULL.
 */

static const operatorT *TakeOperator(scannerADT scanner, int floor)
{
    string token;
    int i;

    token = ReadToken(scanner);
    if (StringLength(token) == 1) {
        for (i = 0; i < NOperators; i++) {
            if (operators[i].symbol == token[0]
                && operators[i].strength > floor) {
                return (&operators[i]);
            }
        }
    }
    SaveToken(scanner, token);
    return (NULL);
}

/*
 * Function: Accept
 * Usage: if (Accept(scanner, ",")) . . .
 * --------------------------------------
 * This function consumes the next token and returns TRUE if the
 * token is the expected one.  If it is anything else, the token
 * stays in the scanner and the function returns FALSE.
 */

static bool Accept(scannerADT scanner, string expected)
{
    string token;

    token = ReadToken(scanner);
    if (StringEqual(token, expected)) return (TRUE);
    SaveToken(scanner, token);
    return (FALSE);
}
