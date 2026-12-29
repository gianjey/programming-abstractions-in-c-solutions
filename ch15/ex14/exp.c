/*
 * File: exp.c
 * -----------
 * Chapter 15, exercise 14.
 * This file implements the exp.h interface, which is the one of
 * Chapter 14 of the book with a fourth kind of expression for
 * sets.  The representation was designed for this repository.
 *
 * Every node, whatever its kind, has the same fields; the kind
 * decides which of them carry information.  The subexpressions
 * of a node are kept in a dynamic array, so that the two
 * operands of an operator and the elements of a set (of which
 * there can be any number) are stored in the same way:
 *
 *   kind             number   name   op   parts
 *   ---------------  ------   ----   --   ------------------
 *   ConstantType     value    -      -    none
 *   IdentifierType   -        name   -    none
 *   CompoundType     -        -      op   left and right operand
 *   SetType          -        -      -    the elements, in order
 */

#include <stdio.h>
#include "genlib.h"
#include "strlib.h"
#include "exp.h"

/*
 * Type: expressionCDT
 * -------------------
 * This is the concrete type of an expression node.  The array
 * parts has room for capacity subexpressions, of which the
 * first nParts exist; it is NULL in a node that has none.
 */

struct expressionCDT {
    exptypeT kind;
    int number;
    string name;
    char op;
    expressionADT *parts;
    int nParts, capacity;
};

/* Private function prototypes */

static expressionADT NewNode(exptypeT kind);
static void AppendPart(expressionADT exp, expressionADT part);
static void Require(expressionADT exp, exptypeT kind, string caller);

/* Exported entries */

expressionADT NewIntegerExp(int n)
{
    expressionADT exp;

    exp = NewNode(ConstantType);
    exp->number = n;
    return (exp);
}

expressionADT NewIdentifierExp(string id)
{
    expressionADT exp;

    exp = NewNode(IdentifierType);
    exp->name = CopyString(id);
    return (exp);
}

expressionADT NewCompoundExp(char op, expressionADT lhs, expressionADT rhs)
{
    expressionADT exp;

    exp = NewNode(CompoundType);
    exp->op = op;
    AppendPart(exp, lhs);
    AppendPart(exp, rhs);
    return (exp);
}

expressionADT NewSetExp(void)
{
    return (NewNode(SetType));
}

void AddSetExpElement(expressionADT exp, expressionADT element)
{
    Require(exp, SetType, "AddSetExpElement");
    AppendPart(exp, element);
}

exptypeT ExpType(expressionADT exp)
{
    return (exp->kind);
}

int ExpInteger(expressionADT exp)
{
    Require(exp, ConstantType, "ExpInteger");
    return (exp->number);
}

string ExpIdentifier(expressionADT exp)
{
    Require(exp, IdentifierType, "ExpIdentifier");
    return (exp->name);
}

char ExpOperator(expressionADT exp)
{
    Require(exp, CompoundType, "ExpOperator");
    return (exp->op);
}

expressionADT ExpLHS(expressionADT exp)
{
    Require(exp, CompoundType, "ExpLHS");
    return (exp->parts[0]);
}

expressionADT ExpRHS(expressionADT exp)
{
    Require(exp, CompoundType, "ExpRHS");
    return (exp->parts[1]);
}

int ExpNElements(expressionADT exp)
{
    Require(exp, SetType, "ExpNElements");
    return (exp->nParts);
}

expressionADT ExpElement(expressionADT exp, int i)
{
    Require(exp, SetType, "ExpElement");
    if (i < 0 || i >= exp->nParts) {
        Error("ExpElement: The set expression has no element %d", i);
    }
    return (exp->parts[i]);
}

/* Private functions */

/*
 * Function: NewNode
 * Usage: exp = NewNode(kind);
 * ---------------------------
 * This function allocates a node of the given kind in which no
 * field carries information yet.
 */

static expressionADT NewNode(exptypeT kind)
{
    expressionADT exp;

    exp = New(expressionADT);
    exp->kind = kind;
    exp->number = 0;
    exp->name = NULL;
    exp->op = '\0';
    exp->parts = NULL;
    exp->nParts = exp->capacity = 0;
    return (exp);
}

/*
 * Function: AppendPart
 * Usage: AppendPart(exp, part);
 * -----------------------------
 * This function adds a subexpression after those the node
 * already has.  When the array is full, it is replaced by one
 * that is twice as long (the first array has room for two
 * subexpressions, which is all that an operator needs).
 */

static void AppendPart(expressionADT exp, expressionADT part)
{
    expressionADT *longer;
    int i;

    if (exp->nParts == exp->capacity) {
        exp->capacity = (exp->capacity == 0) ? 2 : 2 * exp->capacity;
        longer = NewArray(exp->capacity, expressionADT);
        for (i = 0; i < exp->nParts; i++) {
            longer[i] = exp->parts[i];
        }
        if (exp->parts != NULL) FreeBlock(exp->parts);
        exp->parts = longer;
    }
    exp->parts[exp->nParts++] = part;
}

/*
 * Function: Require
 * Usage: Require(exp, CompoundType, "ExpOperator");
 * -------------------------------------------------
 * This function reports an error, in the name of the exported
 * function caller, if the node is not of the kind that the
 * function is defined for.
 */

static void Require(expressionADT exp, exptypeT kind, string caller)
{
    static string kindNames[] = {
        "an integer constant", "an identifier",
        "an expression with an operator", "a set expression"
    };

    if (exp->kind != kind) {
        Error("%s: The argument is not %s", caller, kindNames[kind]);
    }
}
