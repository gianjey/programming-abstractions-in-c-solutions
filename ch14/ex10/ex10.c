/*
 * File: ex10.c
 * ------------
 * Exercise 14.10: test program for Simplify (simplify.c).  It reads
 * an expression and displays it simplified; then, if the name of a
 * variable is given, it displays the derivative with respect to
 * that variable as Differentiate (exercise 9) returns it and after
 * simplification.  The power operator is written ^.  Enter "quit"
 * as the expression to stop.
 *
 * The parser with ^ and the Differentiate function come from
 * ../ex09, Unparse from ../ex06.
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
#include "diff.h"
#include "simplify.h"

/* Main program */

int main(void)
{
    scannerADT scanner;
    expressionADT exp, derivative;
    string line, var;

    scanner = NewScanner();
    SetScannerSpaceOption(scanner, IgnoreSpaces);
    while (TRUE) {
        printf("Expression: ");
        line = GetLine();
        if (line == NULL || StringEqual(line, "quit")) break;
        try {
            SetScannerString(scanner, line);
            exp = ParseExp(scanner);
            printf("Simplified: ");
            Unparse(Simplify(exp));
            printf("\nDifferentiate with respect to (empty line to skip): ");
            var = GetLine();
            if (var != NULL && !StringEqual(var, "")) {
                derivative = Differentiate(exp, var);
                printf("Derivative: ");
                Unparse(derivative);
                printf("\nSimplified: ");
                Unparse(Simplify(derivative));
                printf("\n");
            }
          except(ErrorException)
            printf("Error: %s\n", (string) GetExceptionValue());
        } endtry
    }
    return (0);
}
