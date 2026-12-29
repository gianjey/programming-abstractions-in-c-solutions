/*
 * File: ex03.c
 * ------------
 * Exercise 14.3: ChangeVariable, a function that builds a copy of
 * an expression tree in which one variable is renamed.  It is
 * written as a client of exp.h: it uses only the constructor and
 * selector functions.
 *
 * The test program reads an expression and the two names and
 * displays the tree before and after the change (with Unparse from
 * exercise 6).  Enter "quit" as the expression to stop.
 */

#include <stdio.h>
#include "genlib.h"
#include "strlib.h"
#include "simpio.h"
#include "exception.h"
#include "exp.h"
#include "parser.h"
#include "scanadt.h"
#include "unparse.h"

/* Function prototypes */

expressionADT ChangeVariable(expressionADT exp,
                             string oldName,
                             string newName);

/* Main program */

int main(void)
{
    scannerADT scanner;
    expressionADT exp, newExp;
    string line, oldName, newName;

    scanner = NewScanner();
    SetScannerSpaceOption(scanner, IgnoreSpaces);
    while (TRUE) {
        printf("Expression: ");
        line = GetLine();
        if (line == NULL || StringEqual(line, "quit")) break;
        try {
            SetScannerString(scanner, line);
            exp = ParseExp(scanner);
            printf("Variable to replace: ");
            oldName = GetLine();
            printf("New name: ");
            newName = GetLine();
            if (oldName == NULL || newName == NULL) {
                Error("Missing variable name");
            }
            newExp = ChangeVariable(exp, oldName, newName);
            printf("Original: ");
            Unparse(exp);
            printf("\nChanged:  ");
            Unparse(newExp);
            printf("\n");
          except(ErrorException)
            printf("Error: %s\n", (string) GetExceptionValue());
        } endtry
    }
    return (0);
}

/*
 * Function: ChangeVariable
 * Usage: newExp = ChangeVariable(exp, oldName, newName);
 * ------------------------------------------------------
 * This function returns a new expression equal to exp except that
 * every identifier named oldName is named newName.  The result
 * shares no nodes with exp, which is left unchanged.  The function
 * follows the recursive structure of expressions: constants are
 * copied, identifiers are copied or renamed, and a compound is
 * rebuilt from the converted subexpressions.
 */

expressionADT ChangeVariable(expressionADT exp,
                             string oldName,
                             string newName)
{
    switch (ExpType(exp)) {
      case IntegerType:
        return (NewIntegerExp(ExpInteger(exp)));
      case IdentifierType:
        if (StringEqual(ExpIdentifier(exp), oldName)) {
            return (NewIdentifierExp(newName));
        }
        return (NewIdentifierExp(ExpIdentifier(exp)));
      case CompoundType:
        return (NewCompoundExp(ExpOperator(exp),
                    ChangeVariable(ExpLHS(exp), oldName, newName),
                    ChangeVariable(ExpRHS(exp), oldName, newName)));
    }
    Error("Illegal expression type");
    return (NULL);
}
