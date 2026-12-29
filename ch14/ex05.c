/*
 * File: ex05.c
 * ------------
 * Exercise 14.5: this program reads expressions written in the
 * usual mathematical form and writes them in reverse Polish
 * notation (RPN), in which each operator follows its two operands.
 * Enter "quit" to stop.
 */

#include <stdio.h>
#include "genlib.h"
#include "strlib.h"
#include "simpio.h"
#include "exception.h"
#include "exp.h"
#include "parser.h"
#include "scanadt.h"

/* Private function prototypes */

static void DisplayRPN(expressionADT exp);
static void DisplayRPNItems(expressionADT exp, bool *first);

/* Main program */

int main(void)
{
    scannerADT scanner;
    expressionADT exp;
    string line;

    printf("This program converts expressions to RPN.\n");
    scanner = NewScanner();
    SetScannerSpaceOption(scanner, IgnoreSpaces);
    while (TRUE) {
        printf("=> ");
        line = GetLine();
        if (line == NULL || StringEqual(line, "quit")) break;
        try {
            SetScannerString(scanner, line);
            exp = ParseExp(scanner);
            DisplayRPN(exp);
          except(ErrorException)
            printf("Error: %s\n", (string) GetExceptionValue());
        } endtry
    }
    return (0);
}

/*
 * Function: DisplayRPN
 * Usage: DisplayRPN(exp);
 * -----------------------
 * This function displays the expression in RPN on one line, with
 * one space between items.
 */

static void DisplayRPN(expressionADT exp)
{
    bool first;

    first = TRUE;
    DisplayRPNItems(exp, &first);
    printf("\n");
}

/*
 * Function: DisplayRPNItems
 * Usage: DisplayRPNItems(exp, &first);
 * ------------------------------------
 * This function does the work of DisplayRPN.  RPN is a postorder
 * walk of the expression tree: the left operand, then the right
 * operand, then the operator.  Parentheses are never needed
 * because the order of the items fixes the order of evaluation.
 * The flag first is TRUE until the first item has been printed and
 * is used to put the spaces between the items only.
 */

static void DisplayRPNItems(expressionADT exp, bool *first)
{
    if (ExpType(exp) == CompoundType) {
        DisplayRPNItems(ExpLHS(exp), first);
        DisplayRPNItems(ExpRHS(exp), first);
    }
    if (!*first) printf(" ");
    *first = FALSE;
    switch (ExpType(exp)) {
      case IntegerType:
        printf("%d", ExpInteger(exp));
        break;
      case IdentifierType:
        printf("%s", ExpIdentifier(exp));
        break;
      case CompoundType:
        printf("%c", ExpOperator(exp));
        break;
    }
}
