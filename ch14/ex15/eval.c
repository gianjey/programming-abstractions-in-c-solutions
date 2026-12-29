/*
 * File: eval.c
 * ------------
 * Exercise 14.15: this file implements the eval.h interface of this
 * folder: the evaluator of expressions stored as s-expressions.
 */

#include <stdio.h>
#include "genlib.h"
#include "strlib.h"
#include "sexp.h"
#include "eval.h"
#include "symtab.h"

/*
 * Private variable: variableTable
 * -------------------------------
 * This table maps each variable name to a pointer to its value.
 */

static symtabADT variableTable = NULL;

/* Private function prototypes */

static int EvalCompound(sexpADT exp);
static sexpADT Operand(sexpADT exp, int n);

/* Exported entries */

/*
 * Implementation notes: EvalExp
 * -----------------------------
 * The type of the s-expression plays the role that the type of
 * the node had in the expression trees: a number is a constant,
 * an atom is a variable and a list is an operator applied to its
 * operands.
 */

int EvalExp(sexpADT exp)
{
    switch (SexpType(exp)) {
      case NumberType:
        return (SexpToNumber(exp));
      case AtomType:
        return (GetIdentifierValue(AtomToString(exp)));
      case DtprType:
        return (EvalCompound(exp));
      case NilType:
        break;
    }
    Error("Illegal expression");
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
 * This function evaluates a list of the form (op lhs rhs).  The
 * assignment is a special case because its first operand is the
 * name to store into and must not be evaluated.
 */

static int EvalCompound(sexpADT exp)
{
    string op;
    int lhs, rhs;

    if (SexpType(Car(exp)) != AtomType
        || StringLength(AtomToString(Car(exp))) != 1) {
        Error("Illegal operator");
    }
    op = AtomToString(Car(exp));
    if (op[0] == '=') {
        if (SexpType(Operand(exp, 1)) != AtomType) {
            Error("The left side of = must be a variable");
        }
        rhs = EvalExp(Operand(exp, 2));
        SetIdentifierValue(AtomToString(Operand(exp, 1)), rhs);
        return (rhs);
    }
    lhs = EvalExp(Operand(exp, 1));
    rhs = EvalExp(Operand(exp, 2));
    switch (op[0]) {
      case '+': return (lhs + rhs);
      case '-': return (lhs - rhs);
      case '*': return (lhs * rhs);
      case '/':
        if (rhs == 0) Error("Division by zero");
        return (lhs / rhs);
      default:
        Error("Illegal operator %s", op);
    }
    return (0);
}

/*
 * Function: Operand
 * Usage: sx = Operand(exp, n);
 * ----------------------------
 * This function returns element number n of the list exp, where
 * element 0 is the operator, 1 the left operand and 2 the right
 * operand.  It calls Error if the list is too short.
 */

static sexpADT Operand(sexpADT exp, int n)
{
    int i;

    for (i = 0; i < n; i++) {
        exp = Cdr(exp);
    }
    return (Car(exp));
}
