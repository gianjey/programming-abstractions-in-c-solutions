/*
 * File: eval.c
 * ------------
 * Exercise 14.4: evaluator of the interpreter extended with the
 * unary minus.  It is ../common/eval.c with one more kind of
 * expression in EvalExp.
 */

#include <stdio.h>
#include "genlib.h"
#include "strlib.h"
#include "exp.h"
#include "eval.h"
#include "symtab.h"

/*
 * Type: variableT
 * ---------------
 * The storage of one variable.  The symbol table maps the name of
 * a variable to a pointer to this record; the record is allocated
 * when the variable is set for the first time and updated in place
 * afterwards.
 */

typedef struct {
    int current;
} variableT;

/*
 * Type: arithmeticT
 * -----------------
 * One line of the table of arithmetic operators: the character of
 * the operator and the function that applies it to the values of
 * its two operands.
 */

typedef struct {
    char symbol;
    int (*apply)(int left, int right);
} arithmeticT;

/* Private function prototypes */

static int Add(int left, int right);
static int Subtract(int left, int right);
static int Multiply(int left, int right);
static int Divide(int left, int right);
static int Negate(expressionADT exp);
static int Assign(expressionADT target, expressionADT source);
static int Combine(char symbol, int left, int right);

/* Private data */

static symtabADT variables = NULL;

static const arithmeticT arithmeticTable[] = {
    { '+', Add },
    { '-', Subtract },
    { '*', Multiply },
    { '/', Divide }
};

#define NArithmetic \
    ((int) (sizeof arithmeticTable / sizeof arithmeticTable[0]))

/* Exported entries */

/*
 * Implementation notes: EvalExp
 * -----------------------------
 * A constant and a variable have their value at hand.  A unary
 * node is left to Negate.  For a binary operator there are two
 * cases.  The assignment evaluates only
 * its right side, because the left side is the name to store into
 * (see Assign).  Every other operator has its left operand
 * evaluated first, then its right operand, and the two values are
 * given to the function of the operator (see Combine).
 */

int EvalExp(expressionADT exp)
{
    exptypeT kind;
    int left, right;

    kind = ExpType(exp);
    if (kind == IntegerType) return (ExpInteger(exp));
    if (kind == IdentifierType) return (GetIdentifierValue(ExpIdentifier(exp)));
    if (kind == UnaryType) return (Negate(exp));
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

int GetIdentifierValue(string name)
{
    variableT *var;

    var = Lookup(variables, name);
    if (var == UNDEFINED) Error("The variable %s has no value", name);
    return (var->current);
}

void SetIdentifierValue(string name, int value)
{
    variableT *var;

    var = Lookup(variables, name);
    if (var == UNDEFINED) {
        var = New(variableT *);
        Enter(variables, name, var);
    }
    var->current = value;
}

/* Private functions */

/*
 * Functions: Add, Subtract, Multiply, Divide
 * ------------------------------------------
 * The functions of the arithmetic operators.
 */

static int Add(int left, int right)
{
    return (left + right);
}

static int Subtract(int left, int right)
{
    return (left - right);
}

static int Multiply(int left, int right)
{
    return (left * right);
}

static int Divide(int left, int right)
{
    if (right == 0) Error("Division by zero");
    return (left / right);
}

/*
 * Function: Negate
 * Usage: value = Negate(exp);
 * ---------------------------
 * This function returns the value of a unary node, whose operator
 * can only be the minus sign.
 */

static int Negate(expressionADT exp)
{
    if (ExpOperator(exp) != '-') {
        Error("Illegal unary operator %c", ExpOperator(exp));
    }
    return (-EvalExp(ExpOperand(exp)));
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

static int Assign(expressionADT target, expressionADT source)
{
    int value;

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

static int Combine(char symbol, int left, int right)
{
    int i;

    for (i = 0; i < NArithmetic; i++) {
        if (arithmeticTable[i].symbol == symbol) {
            return (arithmeticTable[i].apply(left, right));
        }
    }
    Error("The operator %c cannot be evaluated", symbol);
    return (0);
}
