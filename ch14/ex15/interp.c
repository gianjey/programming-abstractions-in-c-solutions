/*
 * File: interp.c
 * --------------
 * Exercise 14.15: the expression interpreter of the chapter
 * rewritten to use s-expressions as its internal representation.
 * The parser (parser.c) turns y = 3 * (x + 1) into the list
 * (= y (* 3 (+ x 1))) and the evaluator (eval.c) works on such
 * lists.  The s-expression package is the one of exercise 11
 * (../ex11); the scanner and the symbol table come from ../common.
 *
 * The program is a read-eval-print loop.  Besides expressions it
 * accepts two commands: "show" turns on and off the display of
 * the internal form of each expression before its value (printed
 * with PrintSexp from exercise 13), and "quit" stops the program.
 */

#include <stdio.h>
#include "genlib.h"
#include "strlib.h"
#include "simpio.h"
#include "exception.h"
#include "sexp.h"
#include "eval.h"
#include "parser.h"
#include "scanadt.h"
#include "printsexp.h"

/* Main program */

int main(void)
{
    scannerADT scanner;
    sexpADT exp;
    string line;
    bool show;
    int value;

    InitVariableTable();
    scanner = NewScanner();
    SetScannerSpaceOption(scanner, IgnoreSpaces);
    show = FALSE;
    while (TRUE) {
        printf("=> ");
        line = GetLine();
        if (line == NULL || StringEqual(line, "quit")) break;
        if (StringEqual(line, "show")) {
            show = !show;
            printf("Internal form display is %s.\n", show ? "on" : "off");
            continue;
        }
        try {
            SetScannerString(scanner, line);
            exp = ParseExp(scanner);
            if (show) {
                PrintSexp(exp);
                printf("\n");
            }
            value = EvalExp(exp);
            printf("%d\n", value);
          except(ErrorException)
            printf("Error: %s\n", (string) GetExceptionValue());
        } endtry
    }
    return (0);
}
