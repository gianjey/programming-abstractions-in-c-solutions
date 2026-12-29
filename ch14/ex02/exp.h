/*
 * File: exp.h
 * -----------
 * Exercise 14.2: expression trees whose integer nodes hold a
 * bigintADT instead of an int.  It is ../common/exp.h with the
 * types of NewIntegerExp and ExpInteger changed.
 *
 * Abstract type for expression trees.  The interface (type names,
 * constructor and selector functions) follows the exp.h interface
 * of chapter 14 of the book; the implementation in exp.c was
 * written for this repository.
 */

#ifndef _exp_h
#define _exp_h

#include "genlib.h"
#include "bigint.h"

/*
 * Type: expressionADT
 * -------------------
 * An expression is an integer constant, an identifier, or two
 * expressions joined by an operator.
 */

typedef struct expressionCDT *expressionADT;

/*
 * Type: exptypeT
 * --------------
 * This type tells the three kinds of expression apart.
 */

typedef enum {
    IntegerType,
    IdentifierType,
    CompoundType
} exptypeT;

/* Constructor functions */

/*
 * Function: NewIntegerExp
 * Usage: exp = NewIntegerExp(n);
 * ------------------------------
 * This function creates an integer node with the value n.
 */

expressionADT NewIntegerExp(bigintADT n);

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

bigintADT ExpInteger(expressionADT exp);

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
 * This function returns the operator of a compound node.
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

#endif
