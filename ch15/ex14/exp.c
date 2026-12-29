/*
 * File: exp.c
 * -----------
 * Chapter 15, exercise 14.
 * This file implements the exp.h interface.  An expression is a
 * tagged union, as in Chapter 14 of the book; the new variant
 * for set expressions holds a dynamic array of pointers to the
 * element expressions.
 */

#include <stdio.h>
#include "genlib.h"
#include "strlib.h"
#include "exp.h"

/*
 * Constant: InitialSetSize
 * ------------------------
 * This is the initial size of the array of elements of a set
 * expression.  The array doubles when it is full.
 */

#define InitialSetSize 4

/*
 * Type: expressionCDT
 * -------------------
 * This is the concrete type of an expression node.  The field
 * type says which member of the union is in use.
 */

struct expressionCDT {
    exptypeT type;
    union {
        int constantRep;
        string identifierRep;
        struct {
            char op;
            expressionADT lhs;
            expressionADT rhs;
        } compoundRep;
        struct {
            expressionADT *elements;
            int nElements;
            int size;
        } setRep;
    } value;
};

/* Exported entries */

expressionADT NewIntegerExp(int n)
{
    expressionADT exp;

    exp = New(expressionADT);
    exp->type = ConstantType;
    exp->value.constantRep = n;
    return (exp);
}

expressionADT NewIdentifierExp(string id)
{
    expressionADT exp;

    exp = New(expressionADT);
    exp->type = IdentifierType;
    exp->value.identifierRep = CopyString(id);
    return (exp);
}

expressionADT NewCompoundExp(char op, expressionADT lhs, expressionADT rhs)
{
    expressionADT exp;

    exp = New(expressionADT);
    exp->type = CompoundType;
    exp->value.compoundRep.op = op;
    exp->value.compoundRep.lhs = lhs;
    exp->value.compoundRep.rhs = rhs;
    return (exp);
}

expressionADT NewSetExp(void)
{
    expressionADT exp;

    exp = New(expressionADT);
    exp->type = SetType;
    exp->value.setRep.elements = NewArray(InitialSetSize, expressionADT);
    exp->value.setRep.nElements = 0;
    exp->value.setRep.size = InitialSetSize;
    return (exp);
}

void AddSetExpElement(expressionADT exp, expressionADT element)
{
    expressionADT *array;
    int i, n;

    if (exp->type != SetType) Error("Set expression required");
    n = exp->value.setRep.nElements;
    if (n == exp->value.setRep.size) {
        array = NewArray(2 * n, expressionADT);
        for (i = 0; i < n; i++) {
            array[i] = exp->value.setRep.elements[i];
        }
        FreeBlock(exp->value.setRep.elements);
        exp->value.setRep.elements = array;
        exp->value.setRep.size = 2 * n;
    }
    exp->value.setRep.elements[n] = element;
    exp->value.setRep.nElements = n + 1;
}

exptypeT ExpType(expressionADT exp)
{
    return (exp->type);
}

int ExpInteger(expressionADT exp)
{
    if (exp->type != ConstantType) Error("Integer expression required");
    return (exp->value.constantRep);
}

string ExpIdentifier(expressionADT exp)
{
    if (exp->type != IdentifierType) Error("Identifier expression required");
    return (exp->value.identifierRep);
}

char ExpOperator(expressionADT exp)
{
    if (exp->type != CompoundType) Error("Compound expression required");
    return (exp->value.compoundRep.op);
}

expressionADT ExpLHS(expressionADT exp)
{
    if (exp->type != CompoundType) Error("Compound expression required");
    return (exp->value.compoundRep.lhs);
}

expressionADT ExpRHS(expressionADT exp)
{
    if (exp->type != CompoundType) Error("Compound expression required");
    return (exp->value.compoundRep.rhs);
}

int ExpNElements(expressionADT exp)
{
    if (exp->type != SetType) Error("Set expression required");
    return (exp->value.setRep.nElements);
}

expressionADT ExpElement(expressionADT exp, int i)
{
    if (exp->type != SetType) Error("Set expression required");
    if (i < 0 || i >= exp->value.setRep.nElements) {
        Error("ExpElement: Index is out of range");
    }
    return (exp->value.setRep.elements[i]);
}
