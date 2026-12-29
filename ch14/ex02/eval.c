/*
 * File: eval.c
 * ------------
 * Exercise 14.2: evaluator of the extended-precision interpreter.
 * It is ../common/eval.c with bigintADT in place of int: the
 * functions in the table of arithmetic operators are those of
 * bigint.h.
 */

#include <stdio.h>
#include "genlib.h"
#include "strlib.h"
#include "bigint.h"
#include "exp.h"
#include "eval.h"
#include "symtab.h"

/*
 * Type: arithmeticT
 * -----------------
 * One line of the table of arithmetic operators: the character of
 * the operator and the function that applies it to the values of
 * its two operands.
 */

typedef struct {
    char symbol;
    bigintADT (*apply)(bigintADT left, bigintADT right);
} arithmeticT;

/* Private function prototypes */

static bigintADT Divide(bigintADT left, bigintADT right);
static bigintADT Assign(expressionADT target, expressionADT source);
static bigintADT Combine(char symbol, bigintADT left, bigintADT right);

/*
 * Private data
 * ------------
 * The symbol table maps the name of a variable to its value.  A
 * bigintADT is a pointer to a value that never changes, so it can
 * be stored in the table as it is.
 */

static symtabADT variables = NULL;

static const arithmeticT arithmeticTable[] = {
    { '+', AddBigInt },
    { '-', SubtractBigInt },
    { '*', MultiplyBigInt },
    { '/', Divide }
};

#define NArithmetic \
    ((int) (sizeof arithmeticTable / sizeof arithmeticTable[0]))

/* Exported entries */

/*
 * Implementation notes: EvalExp
 * -----------------------------
 * A constant and a variable have their value at hand.  For an
 * operator there are two cases.  The assignment evaluates only
 * its right side, because the left side is the name to store into
 * (see Assign).  Every other operator has its left operand
 * evaluated first, then its right operand, and the two values are
 * given to the function of the operator (see Combine).
 */

bigintADT EvalExp(expressionADT exp)
{
    exptypeT kind;
    bigintADT left, right;

    kind = ExpType(exp);
    if (kind == IntegerType) return (ExpInteger(exp));
    if (kind == IdentifierType) return (GetIdentifierValue(ExpIdentifier(exp)));
    if (kind != CompoundType) Error("This kind of expression has no value");
    if (ExpOperator(exp) == '=') return (Assign(ExpLHS(exp), ExpRHS(exp)));
    left = EvalExp(ExpLHS(exp));
    right = EvalExp(ExpRHS(exp));
    return (Combine(ExpOperator(exp), left, right));
}

void InitVariableTable(void)
{
    variables = NewSymbolTable();
}

bigintADT GetIdentifierValue(string name)
{
    void *found;

    found = Lookup(variables, name);
    if (found == UNDEFINED) Error("The variable %s has no value", name);
    return (found);
}

void SetIdentifierValue(string name, bigintADT value)
{
    Enter(variables, name, value);
}

/* Private functions */

/*
 * Function: Divide
 * Usage: quotient = Divide(left, right);
 * --------------------------------------
 * The function of the operator /.  The other three operators use
 * the functions of bigint.h directly; the division needs this one
 * to refuse a zero divisor.
 */

static bigintADT Divide(bigintADT left, bigintADT right)
{
    if (BigIntIsZero(right)) Error("Division by zero");
    return (DivideBigInt(left, right));
}

/*
 * Function: Assign
 * Usage: value = Assign(target, source);
 * --------------------------------------
 * This function evaluates the expression source, stores its value
 * in the variable named by the expression target, which must be an
 * identifier, and returns the value.  The target is checked before
 * the source is evaluated.
 */

static bigintADT Assign(expressionADT target, expressionADT source)
{
    bigintADT value;

    if (ExpType(target) != IdentifierType) {
        Error("The left side of = must be a variable");
    }
    value = EvalExp(source);
    SetIdentifierValue(ExpIdentifier(target), value);
    return (value);
}

/*
 * Function: Combine
 * Usage: value = Combine(symbol, left, right);
 * --------------------------------------------
 * This function applies the arithmetic operator symbol to the
 * values left and right, using the function found in the table.
 */

static bigintADT Combine(char symbol, bigintADT left, bigintADT right)
{
    int i;

    for (i = 0; i < NArithmetic; i++) {
        if (arithmeticTable[i].symbol == symbol) {
            return (arithmeticTable[i].apply(left, right));
        }
    }
    Error("The operator %c cannot be evaluated", symbol);
    return (NULL);
}
