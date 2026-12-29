/*
 * File: eval.c
 * ------------
 * Chapter 15, exercise 14.
 * This file implements the eval.h interface: the evaluator of
 * the interpreter of Chapter 14 of the book, rewritten for this
 * repository so that it computes values of type valueT, which
 * are integers or sets of integers:
 *
 * - a set expression is evaluated by evaluating its elements,
 *   which must all be integers, and collecting them in a set;
 * - the operators +, * and - applied to two sets compute their
 *   union, intersection and difference; applied to two integers
 *   they keep their arithmetic meaning (and so does /);
 * - an operator applied to an integer and a set is an error;
 * - a variable can hold a value of either type.
 *
 * What an operator does is not written into the code that
 * walks the expression tree: it is looked up in a table that
 * gives, for each operator, the function to apply to two
 * integers and the function to apply to two sets.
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
 * Type: operationT
 * ----------------
 * This record gives the meaning of an operator: the function
 * that combines two integers and the function that combines two
 * sets.  The second is NULL if the operator cannot be applied
 * to sets.  The functions of set.h have exactly the type
 * required and appear in the table as they are.
 */

typedef struct {
    char symbol;
    int (*onIntegers)(int left, int right);
    setADT (*onSets)(setADT left, setADT right);
} operationT;

/* Private function prototypes */

static valueT EvalOperation(expressionADT exp);
static valueT EvalAssignment(expressionADT target, expressionADT source);
static valueT EvalSetExp(expressionADT exp);
static const operationT *MeaningOf(char op);
static int Sum(int left, int right);
static int Difference(int left, int right);
static int Product(int left, int right);
static int Quotient(int left, int right);
static valueT IntegerResult(int n);
static valueT SetResult(setADT set);

/*
 * Private data: operations, variables
 * -----------------------------------
 * The array operations is the table of the operators that are
 * evaluated in the ordinary way (assignment is not one of
 * them).  The symbol table variables associates the name of
 * each variable that has been assigned with a pointer to its
 * current value.
 */

static const operationT operations[] = {
    { '+', Sum,        Union },
    { '-', Difference, SetDifference },
    { '*', Product,    Intersection },
    { '/', Quotient,   NULL }
};

#define NOperations ((int) (sizeof operations / sizeof operations[0]))

static symtabADT variables;

/* Exported entries */

valueT EvalExp(expressionADT exp)
{
    switch (ExpType(exp)) {
      case ConstantType:
        return (IntegerResult(ExpInteger(exp)));
      case IdentifierType:
        return (GetIdentifierValue(ExpIdentifier(exp)));
      case SetType:
        return (EvalSetExp(exp));
      case CompoundType:
        break;
    }
    if (ExpOperator(exp) == '=') {
        return (EvalAssignment(ExpLHS(exp), ExpRHS(exp)));
    }
    return (EvalOperation(exp));
}

void InitVariableTable(void)
{
    variables = NewSymbolTable();
}

valueT GetIdentifierValue(string name)
{
    valueT *stored;

    stored = Lookup(variables, name);
    if (stored == UNDEFINED) Error("The variable %s has no value", name);
    return (*stored);
}

void SetIdentifierValue(string name, valueT value)
{
    valueT *stored;

    stored = Lookup(variables, name);
    if (stored == UNDEFINED) {
        stored = New(valueT *);
        Enter(variables, name, stored);
    }
    *stored = value;
}

/* Private functions */

/*
 * Function: EvalOperation
 * Usage: value = EvalOperation(exp);
 * ----------------------------------
 * This function evaluates an expression whose operator is not
 * the assignment.  The two operands are evaluated, the left one
 * first, and must turn out to have the same type, which selects
 * the column of the table of operations.
 */

static valueT EvalOperation(expressionADT exp)
{
    const operationT *meaning;
    valueT left, right;
    char op;

    op = ExpOperator(exp);
    left = EvalExp(ExpLHS(exp));
    right = EvalExp(ExpRHS(exp));
    if (left.type != right.type) {
        Error("The operands of %c must be two integers or two sets", op);
    }
    meaning = MeaningOf(op);
    if (left.type == IntegerValue) {
        return (IntegerResult(meaning->onIntegers(left.value.intRep,
                                                   right.value.intRep)));
    }
    if (meaning->onSets == NULL) {
        Error("The operator %c is not defined for sets", op);
    }
    return (SetResult(meaning->onSets(left.value.setRep,
                                      right.value.setRep)));
}

/*
 * Function: EvalAssignment
 * Usage: value = EvalAssignment(target, source);
 * ----------------------------------------------
 * This function evaluates target = source.  The target is not
 * evaluated: it must be the name of a variable, which receives
 * the value of the source.  That value is also the value of the
 * whole expression.  The sets produced by the evaluator are
 * never modified afterwards, so the variable and the result can
 * share the same set.
 */

static valueT EvalAssignment(expressionADT target, expressionADT source)
{
    valueT value;

    if (ExpType(target) != IdentifierType) {
        Error("The left side of = must be a variable");
    }
    value = EvalExp(source);
    SetIdentifierValue(ExpIdentifier(target), value);
    return (value);
}

/*
 * Function: EvalSetExp
 * Usage: value = EvalSetExp(exp);
 * -------------------------------
 * This function evaluates a set expression.  Each element may
 * be any expression whose value is an integer.  Duplicates are
 * discarded by the set package.  If an element is not an
 * integer, the unfinished set is freed before the error is
 * reported.
 */

static valueT EvalSetExp(expressionADT exp)
{
    setADT set;
    valueT element;
    int i;

    set = NewIntSet();
    for (i = 0; i < ExpNElements(exp); i++) {
        element = EvalExp(ExpElement(exp, i));
        if (element.type != IntegerValue) {
            FreeSet(set);
            Error("The elements of a set must be integers");
        }
        AddIntElement(set, element.value.intRep);
    }
    return (SetResult(set));
}

/*
 * Function: MeaningOf
 * Usage: meaning = MeaningOf(op);
 * -------------------------------
 * This function returns the entry of the table of operations
 * for the operator op.  The parser produces no other operators,
 * so the error at the end can only be caused by an expression
 * tree built in some other way.
 */

static const operationT *MeaningOf(char op)
{
    int i;

    for (i = 0; i < NOperations; i++) {
        if (operations[i].symbol == op) return (&operations[i]);
    }
    Error("The evaluator has no operator %c", op);
    return (NULL);
}

/*
 * Functions: Sum, Difference, Product, Quotient
 * ---------------------------------------------
 * These functions are the meanings of +, -, * and / for two
 * integers.
 */

static int Sum(int left, int right)
{
    return (left + right);
}

static int Difference(int left, int right)
{
    return (left - right);
}

static int Product(int left, int right)
{
    return (left * right);
}

static int Quotient(int left, int right)
{
    if (right == 0) Error("Division by zero");
    return (left / right);
}

/*
 * Functions: IntegerResult, SetResult
 * Usage: value = IntegerResult(n);
 *        value = SetResult(set);
 * -----------------------------------
 * These functions wrap an integer and a set in a valueT.
 */

static valueT IntegerResult(int n)
{
    valueT value;

    value.type = IntegerValue;
    value.value.intRep = n;
    return (value);
}

static valueT SetResult(setADT set)
{
    valueT value;

    value.type = SetValue;
    value.value.setRep = set;
    return (value);
}
