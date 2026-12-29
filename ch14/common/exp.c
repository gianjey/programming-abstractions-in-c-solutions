/*
 * File: exp.c
 * -----------
 * Expression trees behind the exp.h interface, written for this
 * repository.
 *
 * A node is a plain record, not a union: it has one field for each
 * piece of data that some kind of node needs, and a node uses only
 * the fields of its own kind.  The others stay at zero.  This costs
 * a few bytes per node and in return every node can be created by
 * one function (BlankNode) and checked by one function (Checked).
 *
 *     kind             fields in use
 *     IntegerType      number
 *     IdentifierType   name
 *     CompoundType     symbol, side[LEFT], side[RIGHT]
 */

#include <stdio.h>
#include "genlib.h"
#include "strlib.h"
#include "exp.h"

enum { LEFT, RIGHT, NSides };

struct expressionCDT {
    exptypeT kind;
    int number;
    string name;
    char symbol;
    expressionADT side[NSides];
};

/* Private function prototypes */

static expressionADT BlankNode(exptypeT kind);
static expressionADT Checked(expressionADT exp, exptypeT kind, string caller);

/* Constructor functions */

expressionADT NewIntegerExp(int n)
{
    expressionADT node = BlankNode(IntegerType);

    node->number = n;
    return (node);
}

expressionADT NewIdentifierExp(string id)
{
    expressionADT node = BlankNode(IdentifierType);

    node->name = CopyString(id);
    return (node);
}

expressionADT NewCompoundExp(char op,
                             expressionADT lhs,
                             expressionADT rhs)
{
    expressionADT node = BlankNode(CompoundType);

    node->symbol = op;
    node->side[LEFT] = lhs;
    node->side[RIGHT] = rhs;
    return (node);
}

/* Selector functions */

exptypeT ExpType(expressionADT exp)
{
    return (exp->kind);
}

int ExpInteger(expressionADT exp)
{
    return (Checked(exp, IntegerType, "ExpInteger")->number);
}

string ExpIdentifier(expressionADT exp)
{
    return (Checked(exp, IdentifierType, "ExpIdentifier")->name);
}

char ExpOperator(expressionADT exp)
{
    return (Checked(exp, CompoundType, "ExpOperator")->symbol);
}

expressionADT ExpLHS(expressionADT exp)
{
    return (Checked(exp, CompoundType, "ExpLHS")->side[LEFT]);
}

expressionADT ExpRHS(expressionADT exp)
{
    return (Checked(exp, CompoundType, "ExpRHS")->side[RIGHT]);
}

/* Private functions */

/*
 * Function: BlankNode
 * Usage: node = BlankNode(kind);
 * ------------------------------
 * This function allocates a node of the given kind with all its
 * data fields cleared.  The constructors then fill in the fields
 * that their kind of node uses.
 */

static expressionADT BlankNode(exptypeT kind)
{
    expressionADT node;
    int i;

    node = New(expressionADT);
    node->kind = kind;
    node->number = 0;
    node->name = NULL;
    node->symbol = '\0';
    for (i = 0; i < NSides; i++) {
        node->side[i] = NULL;
    }
    return (node);
}

/*
 * Function: Checked
 * Usage: node = Checked(exp, kind, caller);
 * -----------------------------------------
 * This function returns exp itself after checking that it is a
 * node of the given kind.  If it is not, the selector named by
 * caller has been applied to the wrong kind of node, which is
 * reported as an error.
 */

static expressionADT Checked(expressionADT exp, exptypeT kind, string caller)
{
    if (exp->kind != kind) {
        Error("%s applied to the wrong kind of expression", caller);
    }
    return (exp);
}
