/*
 * File: interp.c
 * --------------
 * Expression interpreter of chapter 14: a read-eval-print loop
 * that reads an expression, evaluates it and prints its value.
 * This is the starting point of exercises 1, 2, 4 and 15; the
 * program is not one of the exercises itself.  It is written for
 * this repository after the description in the book.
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
