/*
 * File: eval.c
 * ------------
 * Exercise 14.15: evaluator behind the eval.h interface of this
 * folder, for expressions stored as s-expressions.  It is
 * ../common/eval.c changed to take its operands from lists of the
 * form (op lhs rhs) instead of expression trees.
 */

#include <stdio.h>
#include "genlib.h"
#include "strlib.h"
#include "sexp.h"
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
static int Assign(sexpADT target, sexpADT source);
static int Combine(char symbol, int left, int right);
static string OperatorName(sexpADT list);
static sexpADT Element(sexpADT list, int n);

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
 * The type of the s-expression says what the expression is: a
 * number is a constant, an atom is a variable and a list is an
 * operator followed by its two operands.  A constant and a
 * variable have their value at hand.  For an operator there are
 * two cases.  The assignment evaluates only its right side,
 * because the left side is the name to store into (see Assign).
 * Every other operator has its left operand evaluated first, then
 * its right operand, and the two values are given to the function
 * of the operator (see Combine).
 */

int EvalExp(sexpADT exp)
{
    sexpTypeT kind;
    string op;
    int left, right;

    kind = SexpType(exp);
    if (kind == NumberType) return (SexpToNumber(exp));
    if (kind == AtomType) return (GetIdentifierValue(AtomToString(exp)));
    if (kind != DtprType) Error("Illegal expression");
    op = OperatorName(exp);
    if (op[0] == '=') return (Assign(Element(exp, 1), Element(exp, 2)));
    left = EvalExp(Element(exp, 1));
    right = EvalExp(Element(exp, 2));
    return (Combine(op[0], left, right));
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
 * Function: Assign
 * Usage: value = Assign(target, source);
 * --------------------------------------
 * This function evaluates the expression source, stores its value
 * in the variable named by the expression target, which must be an
 * atom, and returns the value.  The target is checked before
 * the source is evaluated.
 */

static int Assign(sexpADT target, sexpADT source)
{
    int value;

    if (SexpType(target) != AtomType) {
        Error("The left side of = must be a variable");
    }
    value = EvalExp(source);
    SetIdentifierValue(AtomToString(target), value);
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

/*
 * Function: OperatorName
 * Usage: op = OperatorName(list);
 * -------------------------------
 * This function returns the name of the operator that begins the
 * list, which must be an atom with a name of one character.
 */

static string OperatorName(sexpADT list)
{
    sexpADT head;

    head = Car(list);
    if (SexpType(head) != AtomType || StringLength(AtomToString(head)) != 1) {
        Error("Illegal operator");
    }
    return (AtomToString(head));
}

/*
 * Function: Element
 * Usage: sx = Element(list, n);
 * -----------------------------
 * This function returns element number n of the list, counting
 * from 0: element 0 is the operator, 1 the left operand and 2 the
 * right operand.  A list that is too short is reported by Cdr or
 * Car as an error.
 */

static sexpADT Element(sexpADT list, int n)
{
    while (n > 0) {
        list = Cdr(list);
        n--;
    }
    return (Car(list));
}
