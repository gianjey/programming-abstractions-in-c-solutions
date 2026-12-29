/*
 * File: eval.c
 * ------------
 * Chapter 15, exercise 14.
 * This file implements the eval.h interface.  It has the same
 * organization as the evaluator of Chapter 14 of the book, but
 * it computes values of type valueT, which are integers or sets
 * of integers:
 *
 * - a set expression is evaluated by evaluating its elements,
 *   which must all be integers, and collecting them in a set;
 * - the operators +, * and - applied to two sets compute their
 *   union, intersection and difference; applied to two integers
 *   they keep their arithmetic meaning (and so does /);
 * - an operator applied to an integer and a set is an error;
 * - a variable can hold a value of either type.
 *
 * The variables are kept in a symbol table (the symtab.h of
 * exercise 8) and the sets are those of set.h.
 */

#include <stdio.h>
#include "genlib.h"
#include "strlib.h"
#include "exp.h"
#include "eval.h"
#include "set.h"
#include "symtab.h"

/*
 * Private variable: variableTable
 * -------------------------------
 * This table associates the name of each variable with a
 * pointer to a valueT.
 */

static symtabADT variableTable;

/* Private function prototypes */

static valueT EvalSet(expressionADT exp);
static valueT EvalCompound(expressionADT exp);
static valueT EvalIntegerOp(char op, int lhs, int rhs);
static valueT EvalSetOp(char op, setADT lhs, setADT rhs);
static valueT NewIntegerValue(int n);
static valueT NewSetValue(setADT set);

/* Exported entries */

valueT EvalExp(expressionADT exp)
{
    switch (ExpType(exp)) {
      case ConstantType:
        return (NewIntegerValue(ExpInteger(exp)));
      case IdentifierType:
        return (GetIdentifierValue(ExpIdentifier(exp)));
      case CompoundType:
        return (EvalCompound(exp));
      case SetType:
        return (EvalSet(exp));
    }
    Error("EvalExp: Illegal expression type");
    return (NewIntegerValue(0));
}

void InitVariableTable(void)
{
    variableTable = NewSymbolTable();
}

valueT GetIdentifierValue(string name)
{
    valueT *vp;

    vp = Lookup(variableTable, name);
    if (vp == UNDEFINED) Error("%s is undefined", name);
    return (*vp);
}

void SetIdentifierValue(string name, valueT value)
{
    valueT *vp;

    vp = Lookup(variableTable, name);
    if (vp == UNDEFINED) {
        vp = New(valueT *);
        Enter(variableTable, name, vp);
    }
    *vp = value;
}

/* Private functions */

/*
 * Function: EvalSet
 * Usage: value = EvalSet(exp);
 * ----------------------------
 * This function evaluates a set expression.  Each element may
 * be any expression whose value is an integer.  Duplicates are
 * discarded by the set package.  If an element is not an
 * integer, the unfinished set is freed before the error is
 * reported.
 */

static valueT EvalSet(expressionADT exp)
{
    setADT set;
    valueT element;
    int i, n;

    set = NewIntSet();
    n = ExpNElements(exp);
    for (i = 0; i < n; i++) {
        element = EvalExp(ExpElement(exp, i));
        if (element.type != IntegerValue) {
            FreeSet(set);
            Error("The elements of a set must be integers");
        }
        AddIntElement(set, element.value.intRep);
    }
    return (NewSetValue(set));
}

/*
 * Function: EvalCompound
 * Usage: value = EvalCompound(exp);
 * ---------------------------------
 * This function evaluates an expression with an operator.  The
 * assignment operator is a special case because its left
 * operand is not evaluated: it must be the name of a variable,
 * which receives the value of the right operand.  For the other
 * operators both operands are evaluated and the operation is
 * chosen according to their types.
 */

static valueT EvalCompound(expressionADT exp)
{
    char op;
    valueT lhs, rhs;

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
    if (lhs.type != rhs.type) {
        Error("The operands of %c must be two integers or two sets", op);
    }
    if (lhs.type == IntegerValue) {
        return (EvalIntegerOp(op, lhs.value.intRep, rhs.value.intRep));
    }
    return (EvalSetOp(op, lhs.value.setRep, rhs.value.setRep));
}

/*
 * Functions: EvalIntegerOp, EvalSetOp
 * Usage: value = EvalIntegerOp(op, lhs, rhs);
 *        value = EvalSetOp(op, lhs, rhs);
 * -----------------------------------
 * These functions apply an operator to two integers and to two
 * sets.  The set operations return a new set and leave their
 * operands alone, so the sets stored in variables never change.
 */

static valueT EvalIntegerOp(char op, int lhs, int rhs)
{
    switch (op) {
      case '+': return (NewIntegerValue(lhs + rhs));
      case '-': return (NewIntegerValue(lhs - rhs));
      case '*': return (NewIntegerValue(lhs * rhs));
      case '/':
        if (rhs == 0) Error("Division by zero");
        return (NewIntegerValue(lhs / rhs));
    }
    Error("Illegal operator");
    return (NewIntegerValue(0));
}

static valueT EvalSetOp(char op, setADT lhs, setADT rhs)
{
    switch (op) {
      case '+': return (NewSetValue(Union(lhs, rhs)));
      case '*': return (NewSetValue(Intersection(lhs, rhs)));
      case '-': return (NewSetValue(SetDifference(lhs, rhs)));
      case '/': Error("The operator / is not defined for sets");
    }
    Error("Illegal operator");
    return (NewIntegerValue(0));
}

/*
 * Functions: NewIntegerValue, NewSetValue
 * Usage: value = NewIntegerValue(n);
 *        value = NewSetValue(set);
 * ---------------------------------------
 * These functions wrap an integer and a set in a valueT.
 */

static valueT NewIntegerValue(int n)
{
    valueT value;

    value.type = IntegerValue;
    value.value.intRep = n;
    return (value);
}

static valueT NewSetValue(setADT set)
{
    valueT value;

    value.type = SetValue;
    value.value.setRep = set;
    return (value);
}
