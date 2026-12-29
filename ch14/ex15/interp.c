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

#define Prompt "=> "
#define QuitCommand "quit"
#define ShowCommand "show"

/*
 * Private variable: showing
 * -------------------------
 * TRUE while the internal form of the expressions is displayed.
 */

static bool showing = FALSE;

/* Private function prototypes */

static string NextLine(void);
static void Answer(scannerADT scanner, string line);

/* Main program */

int main(void)
{
    scannerADT scanner;
    string line;

    scanner = NewScanner();
    SetScannerSpaceOption(scanner, IgnoreSpaces);
    InitVariableTable();
    while ((line = NextLine()) != NULL) {
        try {
            Answer(scanner, line);
          except(ErrorException)
            printf("Error: %s\n", (string) GetExceptionValue());
        } endtry
    }
    return (0);
}

/*
 * Function: NextLine
 * Usage: line = NextLine();
 * -------------------------
 * This function shows the prompt and returns the line typed by
 * the user, or NULL when the session is over: at the end of the
 * input or when the line is the quit command.
 */

static string NextLine(void)
{
    string line;

    printf(Prompt);
    line = GetLine();
    if (line != NULL && StringEqual(line, QuitCommand)) line = NULL;
    return (line);
}

/*
 * Function: Answer
 * Usage: Answer(scanner, line);
 * -----------------------------
 * This function does the work for one line.  The show command
 * switches the display of the internal form.  Any other line is
 * parsed as an expression, which is displayed as a list if that
 * is asked for, then evaluated; the value is displayed last.  An
 * error in the expression leaves the function through Error.
 */

static void Answer(scannerADT scanner, string line)
{
    sexpADT list;

    if (StringEqual(line, ShowCommand)) {
        showing = !showing;
        printf("Internal form display is %s.\n", showing ? "on" : "off");
        return;
    }
    SetScannerString(scanner, line);
    list = ParseExp(scanner);
    if (showing) {
        PrintSexp(list);
        printf("\n");
    }
    printf("%d\n", EvalExp(list));
}
