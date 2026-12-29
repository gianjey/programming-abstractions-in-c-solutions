/*
 * File: interp.c
 * --------------
 * Chapter 15, exercise 14.
 * This program is an expression interpreter like the one of
 * Chapter 14 of the book, with sets of integers as a second
 * data type.  It reads an expression, evaluates it and displays
 * the result, over and over, until the user enters the word
 * quit.  The interfaces exp.h, parser.h and eval.h are those of
 * Chapter 14, extended for sets; the modules behind them and
 * this main module were written for this repository.
 *
 * A set is written as a list of expressions between curly
 * braces, for example {1, 2 + 3, n}.  Between two sets the
 * operators +, * and - compute the union, the intersection and
 * the difference.  Integer arithmetic works as before and can
 * be used anywhere, including inside the braces.
 *
 * An error in a line (a syntax error, an undefined variable, an
 * integer combined with a set) is reported and the interpreter
 * goes on with the next line.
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
#include "set.h"
#include "iterator.h"

/* Private function prototypes */

static string NextCommand(void);
static void RunCommand(scannerADT scanner, string line);
static void PrintValue(valueT value);
static void PrintIntSet(setADT set);

/* Main program */

int main(void)
{
    scannerADT scanner;
    string line;

    InitVariableTable();
    scanner = NewScanner();
    SetScannerSpaceOption(scanner, IgnoreSpaces);
    while ((line = NextCommand()) != NULL) {
        RunCommand(scanner, line);
        FreeBlock(line);
    }
    FreeScanner(scanner);
    return (0);
}

/*
 * Function: NextCommand
 * Usage: line = NextCommand();
 * ----------------------------
 * This function displays the prompt and returns the line typed
 * by the user.  The result is NULL when the interpreter must
 * stop, which happens when the line is the word quit and when
 * the input comes to an end.
 */

static string NextCommand(void)
{
    string line;

    printf("=> ");
    line = ReadLine(stdin);
    if (line != NULL && StringEqual(line, "quit")) {
        FreeBlock(line);
        line = NULL;
    }
    return (line);
}

/*
 * Function: RunCommand
 * Usage: RunCommand(scanner, line);
 * ---------------------------------
 * This function carries out one line of input: the line is
 * parsed, the resulting expression is evaluated and its value
 * is displayed.  A line with nothing on it is ignored.  The
 * parser and the evaluator give up on a line by calling Error;
 * the call is intercepted here, so that the message is shown
 * and the interpreter can go on with the next line.
 */

static void RunCommand(scannerADT scanner, string line)
{
    SetScannerString(scanner, line);
    if (!MoreTokensExist(scanner)) return;
    try {
        PrintValue(EvalExp(ParseExp(scanner)));
        printf("\n");
      except(ErrorException)
        printf("Error: %s\n", (string) GetExceptionValue());
    } endtry
}

/*
 * Function: PrintValue
 * Usage: PrintValue(value);
 * -------------------------
 * This function displays a value of the interpreter: an integer
 * in decimal, a set in the usual notation.
 */

static void PrintValue(valueT value)
{
    if (value.type == SetValue) {
        PrintIntSet(value.value.setRep);
    } else {
        printf("%d", value.value.intRep);
    }
}

/*
 * Function: PrintIntSet
 * Usage: PrintIntSet(set);
 * ------------------------
 * This function displays the elements of an integer set, in
 * increasing order, between braces and separated by commas.
 */

static void PrintIntSet(setADT set)
{
    iteratorADT iterator;
    int element, count;

    printf("{");
    count = 0;
    iterator = NewIterator(set);
    while (StepIterator(iterator, &element)) {
        if (count++ > 0) printf(", ");
        printf("%d", element);
    }
    FreeIterator(iterator);
    printf("}");
}
