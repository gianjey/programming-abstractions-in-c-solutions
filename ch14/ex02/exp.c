/*
 * File: exp.c
 * -----------
 * Exercise 14.2: this file implements the exp.h interface of this
 * folder, in which integer nodes hold a bigintADT.
 */

#include <stdio.h>
#include "genlib.h"
#include "strlib.h"
#include "bigint.h"
#include "exp.h"

/*
 * Type: expressionCDT
 * -------------------
 * A node is a tagged union: the type field says which member of
 * the union value is in use.  The whole record is declared in one
 * piece so that the union can never be used without its tag.
 */

struct expressionCDT {
    exptypeT type;
    union {
        bigintADT intRep;
        string idRep;
        struct {
            char op;
            expressionADT lhs;
            expressionADT rhs;
        } compoundRep;
    } value;
};

/* Constructor functions */

expressionADT NewIntegerExp(bigintADT n)
{
    expressionADT exp;

    exp = New(expressionADT);
    exp->type = IntegerType;
    exp->value.intRep = n;
    return (exp);
}

expressionADT NewIdentifierExp(string id)
{
    expressionADT exp;

    exp = New(expressionADT);
    exp->type = IdentifierType;
    exp->value.idRep = CopyString(id);
    return (exp);
}

expressionADT NewCompoundExp(char op,
                             expressionADT lhs,
                             expressionADT rhs)
{
    expressionADT exp;

    exp = New(expressionADT);
    exp->type = CompoundType;
    exp->value.compoundRep.op = op;
    exp->value.compoundRep.lhs = lhs;
    exp->value.compoundRep.rhs = rhs;
    return (exp);
}

/* Selector functions */

exptypeT ExpType(expressionADT exp)
{
    return (exp->type);
}

bigintADT ExpInteger(expressionADT exp)
{
    if (ExpType(exp) != IntegerType) {
        Error("Integer expression required");
    }
    return (exp->value.intRep);
}

string ExpIdentifier(expressionADT exp)
{
    if (ExpType(exp) != IdentifierType) {
        Error("Identifier expression required");
    }
    return (exp->value.idRep);
}

char ExpOperator(expressionADT exp)
{
    if (ExpType(exp) != CompoundType) {
        Error("Compound expression required");
    }
    return (exp->value.compoundRep.op);
}

expressionADT ExpLHS(expressionADT exp)
{
    if (ExpType(exp) != CompoundType) {
        Error("Compound expression required");
    }
    return (exp->value.compoundRep.lhs);
}

expressionADT ExpRHS(expressionADT exp)
{
    if (ExpType(exp) != CompoundType) {
        Error("Compound expression required");
    }
    return (exp->value.compoundRep.rhs);
}
