/*
 * File: ex09.c
 * ------------
 * Exercise 14.9: test program for Differentiate (diff.c).  It reads
 * an expression and the name of a variable, then displays the first
 * and the second derivative with respect to that variable (using
 * Unparse from exercise 6) and, given a value for the variable,
 * evaluates the expression and both derivatives.  The power
 * operator is written ^, for example x ^ 2 + 2 * x - 3.  Enter
 * "quit" as the expression to stop.
 *
 * The derivatives are displayed exactly as the rules produce them,
 * without any simplification; exercise 10 deals with that.
 */

#include <stdio.h>
#include "genlib.h"
#include "strlib.h"
#include "simpio.h"
#include "exception.h"
#include "exp.h"
#include "eval.h"
#include "parser.h"
#include "scanadt.h"
#include "unparse.h"
#include "diff.h"

/* Main program */

int main(void)
{
    scannerADT scanner;
    expressionADT exp, d1, d2;
    string line, var, valueLine;

    InitVariableTable();
    scanner = NewScanner();
    SetScannerSpaceOption(scanner, IgnoreSpaces);
    while (TRUE) {
        printf("Expression: ");
        line = GetLine();
        if (line == NULL || StringEqual(line, "quit")) break;
        try {
            SetScannerString(scanner, line);
            exp = ParseExp(scanner);
            printf("Variable: ");
            var = GetLine();
            if (var == NULL) Error("Missing variable name");
            d1 = Differentiate(exp, var);
            d2 = Differentiate(d1, var);
            printf("First derivative:  ");
            Unparse(d1);
            printf("\nSecond derivative: ");
            Unparse(d2);
            printf("\nValue of %s (empty line to skip): ", var);
            valueLine = GetLine();
            if (valueLine != NULL && !StringEqual(valueLine, "")) {
                SetIdentifierValue(var, StringToInteger(valueLine));
                printf("Expression:        %d\n", EvalExp(exp));
                printf("First derivative:  %d\n", EvalExp(d1));
                printf("Second derivative: %d\n", EvalExp(d2));
            }
          except(ErrorException)
            printf("Error: %s\n", (string) GetExceptionValue());
        } endtry
    }
    return (0);
}
