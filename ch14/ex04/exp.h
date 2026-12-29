/*
 * File: exp.h
 * -----------
 * Exercise 14.4: abstract type for expression trees, extended with
 * a fourth kind of node for unary operators.  It is ../common/exp.h
 * (which follows the exp.h interface of the book) plus the type
 * code UnaryType, the constructor NewUnaryExp and the selector
 * ExpOperand.
 */

#ifndef _exp_h
#define _exp_h

#include "genlib.h"

/*
 * Type: expressionADT
 * -------------------
 * An expression is an integer constant, an identifier, two
 * expressions joined by a binary operator, or a unary operator
 * applied to one expression.
 */

typedef struct expressionCDT *expressionADT;

/*
 * Type: exptypeT
 * --------------
 * This type tells the four kinds of expression apart.
 */

typedef enum {
    IntegerType,
    IdentifierType,
    CompoundType,
    UnaryType
} exptypeT;

/* Constructor functions */

/*
 * Function: NewIntegerExp
 * Usage: exp = NewIntegerExp(n);
 * ------------------------------
 * This function creates an integer node with the value n.
 */

expressionADT NewIntegerExp(int n);

/*
 * Function: NewIdentifierExp
 * Usage: exp = NewIdentifierExp(id);
 * ----------------------------------
 * This function creates an identifier node with the name id.
 */

expressionADT NewIdentifierExp(string id);

/*
 * Function: NewCompoundExp
 * Usage: exp = NewCompoundExp(op, lhs, rhs);
 * ------------------------------------------
 * This function creates a compound node that applies the
 * operator op to the subexpressions lhs and rhs.
 */

expressionADT NewCompoundExp(char op,
                             expressionADT lhs,
                             expressionADT rhs);

/*
 * Function: NewUnaryExp
 * Usage: exp = NewUnaryExp(op, operand);
 * --------------------------------------
 * This function creates a unary node that applies the operator
 * op to the single subexpression operand.
 */

expressionADT NewUnaryExp(char op, expressionADT operand);

/* Selector functions */

/*
 * Function: ExpType
 * Usage: tc = ExpType(exp);
 * -------------------------
 * This function returns the type of the expression.
 */

exptypeT ExpType(expressionADT exp);

/*
 * Function: ExpInteger
 * Usage: n = ExpInteger(exp);
 * ---------------------------
 * This function returns the value of an integer node.
 */

int ExpInteger(expressionADT exp);

/*
 * Function: ExpIdentifier
 * Usage: id = ExpIdentifier(exp);
 * -------------------------------
 * This function returns the name stored in an identifier node.
 */

string ExpIdentifier(expressionADT exp);

/*
 * Function: ExpOperator
 * Usage: op = ExpOperator(exp);
 * -----------------------------
 * This function returns the operator of a compound node or of
 * a unary node.
 */

char ExpOperator(expressionADT exp);

/*
 * Functions: ExpLHS, ExpRHS
 * Usage: lhs = ExpLHS(exp);
 *        rhs = ExpRHS(exp);
 * -------------------------
 * These functions return the left and right subexpressions of
 * a compound node.
 */

expressionADT ExpLHS(expressionADT exp);
expressionADT ExpRHS(expressionADT exp);

/*
 * Function: ExpOperand
 * Usage: operand = ExpOperand(exp);
 * ---------------------------------
 * This function returns the subexpression of a unary node.
 */

expressionADT ExpOperand(expressionADT exp);

#endif
