/*
 * File: interp.c
 * --------------
 * Exercise 14.2: the expression interpreter turned into an
 * extended-precision calculator.  Integers are values of type
 * bigintADT (bigint.h) instead of int; exp, parser and eval in this
 * folder are changed accordingly, while the scanner and the symbol
 * table come unchanged from ../common.
 *
 * The main program is a read-eval-print loop
 * that reads an expression, evaluates it and prints its value.
 *
 * Enter "quit" (or end the input) to stop.  An error in a line is
 * reported and the loop goes on.
 */

#include <stdio.h>
#include "genlib.h"
#include "strlib.h"
#include "simpio.h"
#include "exception.h"
#include "bigint.h"
#include "exp.h"
#include "eval.h"
#include "parser.h"
#include "scanadt.h"

#define Prompt "=> "
#define QuitCommand "quit"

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
 * This function does the work for one line: it parses the line as
 * an expression, evaluates it and displays the value.  An error in
 * the expression leaves the function through Error.
 */

static void Answer(scannerADT scanner, string line)
{
    SetScannerString(scanner, line);
    printf("%s\n", BigIntToString(EvalExp(ParseExp(scanner))));
}
