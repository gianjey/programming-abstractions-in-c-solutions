/*
 * File: eval.c
 * ------------
 * Exercise 14.1: evaluator of the interpreter extended with the %
 * operator (remainder, as in C).  It is ../common/eval.c with one
 * more case in EvalCompound.
 *
 * This file implements the eval.h interface.
 */

#include <stdio.h>
#include "genlib.h"
#include "strlib.h"
#include "exp.h"
#include "eval.h"
#include "symtab.h"

/*
 * Private variable: variableTable
 * -------------------------------
 * This table maps each variable name to a pointer to its value.
 */

static symtabADT variableTable = NULL;

/* Private function prototypes */

static int EvalCompound(expressionADT exp);

/* Exported entries */

int EvalExp(expressionADT exp)
{
    switch (ExpType(exp)) {
      case IntegerType:
        return (ExpInteger(exp));
      case IdentifierType:
        return (GetIdentifierValue(ExpIdentifier(exp)));
      case CompoundType:
        return (EvalCompound(exp));
    }
    Error("Illegal expression type");
    return (0);
}

void InitVariableTable(void)
{
    variableTable = NewSymbolTable();
}

int GetIdentifierValue(string name)
{
    int *ip;

    ip = Lookup(variableTable, name);
    if (ip == UNDEFINED) Error("%s is undefined", name);
    return (*ip);
}

void SetIdentifierValue(string name, int value)
{
    int *ip;

    ip = New(int *);
    *ip = value;
    Enter(variableTable, name, ip);
}

/* Private functions */

/*
 * Function: EvalCompound
 * Usage: n = EvalCompound(exp);
 * -----------------------------
 * This function evaluates a compound node.  The assignment is a
 * special case because its left operand is a name to store into
 * and must not be evaluated.
 */

static int EvalCompound(expressionADT exp)
{
    char op;
    int lhs, rhs;

    op = ExpOperator(exp);
    if (op == '=') {
        if (ExpType(ExpLHS(exp)) != IdentifierType) {
            Error("The left side of = must be a variable");
        }
        rhs = EvalExp(ExpRHS(exp));
        SetIdentifierValue(ExpIdentifier(ExpLHS(exp)), rhs);
        return (rhs);
    }
    lhs = EvalExp(ExpLHS(exp));
    rhs = EvalExp(ExpRHS(exp));
    switch (op) {
      case '+': return (lhs + rhs);
      case '-': return (lhs - rhs);
      case '*': return (lhs * rhs);
      case '/':
        if (rhs == 0) Error("Division by zero");
        return (lhs / rhs);
      case '%':
        if (rhs == 0) Error("Division by zero");
        return (lhs % rhs);
      default:
        Error("Illegal operator %c", op);
    }
    return (0);
}
