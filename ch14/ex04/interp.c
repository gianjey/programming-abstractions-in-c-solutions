/*
 * File: interp.c
 * --------------
 * Exercise 14.4: the expression interpreter with the unary minus
 * operator, as in -x or 2 * -(y + 1).  The changes are in exp
 * (a new node type for unary operators), parser.c (ReadT) and
 * eval.c (EvalExp) of this folder; the scanner and the symbol table
 * come unchanged from ../common.
 *
 * The main program is a read-eval-print loop that reads an
 * expression, evaluates it and prints its value.
 *
 * Enter "quit" (or end the input) to stop.  An error in a line is
 * reported and the loop goes on.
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

/* Main program */

int main(void)
{
    scannerADT scanner;
    expressionADT exp;
    string line;
    int value;

    InitVariableTable();
    scanner = NewScanner();
    SetScannerSpaceOption(scanner, IgnoreSpaces);
    while (TRUE) {
        printf("=> ");
        line = GetLine();
        if (line == NULL || StringEqual(line, "quit")) break;
        try {
            SetScannerString(scanner, line);
            exp = ParseExp(scanner);
            value = EvalExp(exp);
            printf("%d\n", value);
          except(ErrorException)
            printf("Error: %s\n", (string) GetExceptionValue());
        } endtry
    }
    return (0);
}
