/*
 * File: ex06.c
 * ------------
 * Exercise 14.6: test program for Unparse (unparse.c), the function
 * that displays an expression tree in standard mathematical form
 * with only the parentheses that the precedence rules require.
 * The program reads expressions, parses them and unparses the
 * resulting trees, so superfluous parentheses in the input
 * disappear in the output.  Enter "quit" to stop.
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

/* Main program */

int main(void)
{
    scannerADT scanner;
    expressionADT exp;
    string line;

    printf("This program unparses expressions.\n");
    scanner = NewScanner();
    SetScannerSpaceOption(scanner, IgnoreSpaces);
    while (TRUE) {
        printf("=> ");
        line = GetLine();
        if (line == NULL || StringEqual(line, "quit")) break;
        try {
            SetScannerString(scanner, line);
            exp = ParseExp(scanner);
            Unparse(exp);
            printf("\n");
          except(ErrorException)
            printf("Error: %s\n", (string) GetExceptionValue());
        } endtry
    }
    return (0);
}
