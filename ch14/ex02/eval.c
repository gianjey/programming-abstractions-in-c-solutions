/*
 * File: eval.c
 * ------------
 * Exercise 14.2: evaluator of the extended-precision interpreter.
 * Every value is a bigintADT and the arithmetic is done by the
 * functions of bigint.h.
 */

#include <stdio.h>
#include "genlib.h"
#include "strlib.h"
#include "bigint.h"
#include "exp.h"
#include "eval.h"
#include "symtab.h"

/*
 * Private variable: variableTable
 * -------------------------------
 * This table maps each variable name to its value.  A bigintADT
 * is a pointer to an immutable value, so it can be stored in the
 * table as it is.
 */

static symtabADT variableTable = NULL;

/* Private function prototypes */

static bigintADT EvalCompound(expressionADT exp);

/* Exported entries */

bigintADT EvalExp(expressionADT exp)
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
    return (NULL);
}

void InitVariableTable(void)
{
    variableTable = NewSymbolTable();
}

bigintADT GetIdentifierValue(string name)
{
    bigintADT value;

    value = Lookup(variableTable, name);
    if (value == UNDEFINED) Error("%s is undefined", name);
    return (value);
}

void SetIdentifierValue(string name, bigintADT value)
{
    Enter(variableTable, name, value);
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

static bigintADT EvalCompound(expressionADT exp)
{
    char op;
    bigintADT lhs, rhs;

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
      case '+': return (AddBigInt(lhs, rhs));
      case '-': return (SubtractBigInt(lhs, rhs));
      case '*': return (MultiplyBigInt(lhs, rhs));
      case '/':
        if (BigIntIsZero(rhs)) Error("Division by zero");
        return (DivideBigInt(lhs, rhs));
      default:
        Error("Illegal operator %c", op);
    }
    return (NULL);
}
