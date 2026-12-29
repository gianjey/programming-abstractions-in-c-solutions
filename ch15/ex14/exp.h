/*
 * File: exp.h
 * -----------
 * This interface defines the abstract type of an expression
 * tree.  It follows the exp.h interface of Chapter 14 of the
 * book and adds a fourth kind of node (Chapter 15, exercise
 * 14): a set expression, which stands for a list of element
 * expressions written between curly braces.
 */

#ifndef _exp_h
#define _exp_h

#include "genlib.h"

/*
 * Type: expressionADT
 * -------------------
 * This is the abstract type of an expression.
 */

typedef struct expressionCDT *expressionADT;

/*
 * Type: exptypeT
 * --------------
 * This type lists the kinds of expression nodes: an integer
 * constant, an identifier, two subexpressions joined by an
 * operator, and a set written out element by element.
 */

typedef enum {
    ConstantType,
    IdentifierType,
    CompoundType,
    SetType
} exptypeT;

/*
 * Functions: NewIntegerExp, NewIdentifierExp, NewCompoundExp
 * Usage: exp = NewIntegerExp(n);
 *        exp = NewIdentifierExp(id);
 *        exp = NewCompoundExp(op, lhs, rhs);
 * ----------------------------------------------------------
 * These functions create the three kinds of nodes of the
 * original interface.
 */

expressionADT NewIntegerExp(int n);
expressionADT NewIdentifierExp(string id);
expressionADT NewCompoundExp(char op, expressionADT lhs, expressionADT rhs);

/*
 * Functions: NewSetExp, AddSetExpElement
 * Usage: exp = NewSetExp();
 *        AddSetExpElement(exp, element);
 * --------------------------------------
 * NewSetExp creates a set expression with no elements, which
 * stands for the empty set.  AddSetExpElement appends an
 * element expression to a set expression.
 */

expressionADT NewSetExp(void);
void AddSetExpElement(expressionADT exp, expressionADT element);

/*
 * Function: ExpType
 * Usage: type = ExpType(exp);
 * ---------------------------
 * This function returns the kind of the expression node.
 */

exptypeT ExpType(expressionADT exp);

/*
 * Functions: ExpInteger, ExpIdentifier, ExpOperator, ExpLHS, ExpRHS
 * Usage: n = ExpInteger(exp);
 *        id = ExpIdentifier(exp);
 *        op = ExpOperator(exp);
 *        lhs = ExpLHS(exp);
 *        rhs = ExpRHS(exp);
 * -----------------------------------------------------------------
 * These functions select the parts of an expression.  Each one
 * may be applied only to a node of the appropriate kind.
 */

int ExpInteger(expressionADT exp);
string ExpIdentifier(expressionADT exp);
char ExpOperator(expressionADT exp);
expressionADT ExpLHS(expressionADT exp);
expressionADT ExpRHS(expressionADT exp);

/*
 * Functions: ExpNElements, ExpElement
 * Usage: n = ExpNElements(exp);
 *        element = ExpElement(exp, i);
 * -----------------------------------
 * These functions apply to set expressions.  ExpNElements
 * returns the number of element expressions and ExpElement
 * returns the one at index i, counting from 0.
 */

int ExpNElements(expressionADT exp);
expressionADT ExpElement(expressionADT exp, int i);

#endif
