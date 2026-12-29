/*
 * File: interp.c
 * --------------
 * Chapter 15, exercise 14.
 * This program is the expression interpreter of Chapter 14 of
 * the book, extended with sets of integers as a second data
 * type.  It reads an expression, evaluates it and displays the
 * result, over and over, until the user enters the word quit.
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

static void PrintValue(valueT value);
static void PrintIntSet(setADT set);

/* Main program */

int main(void)
{
    scannerADT scanner;
    expressionADT exp;
    string line;
    valueT value;

    InitVariableTable();
    scanner = NewScanner();
    SetScannerSpaceOption(scanner, IgnoreSpaces);
    while (TRUE) {
        printf("=> ");
        line = ReadLine(stdin);
        if (line == NULL || StringEqual(line, "quit")) break;
        SetScannerString(scanner, line);
        if (MoreTokensExist(scanner)) {
            try {
                exp = ParseExp(scanner);
                value = EvalExp(exp);
                PrintValue(value);
                printf("\n");
              except(ErrorException)
                printf("Error: %s\n", (string) GetExceptionValue());
            } endtry
        }
        FreeBlock(line);
    }
    return (0);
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
    switch (value.type) {
      case IntegerValue: printf("%d", value.value.intRep); break;
      case SetValue: PrintIntSet(value.value.setRep); break;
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
