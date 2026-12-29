/*
 * File: ex08.c
 * ------------
 * Exercise 14.8: FoldConstants, the optimization that replaces
 * every subexpression made only of constants with its value.
 *
 * The test program reads expressions and displays them after
 * folding (with Unparse from exercise 6).  Enter "quit" to stop.
 *
 * The function works on the tree as the parser built it and does
 * not rearrange it.  In 24 * 60 * 60 * sec the three constants are
 * multiplied first, so the result is 86400 * sec; in
 * sec * 24 * 60 the tree is (sec * 24) * 60, no subtree is made
 * only of constants and nothing is folded.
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

/* Function prototypes */

expressionADT FoldConstants(expressionADT exp);

/* Main program */

int main(void)
{
    scannerADT scanner;
    expressionADT exp;
    string line;

    printf("This program folds the constants in expressions.\n");
    scanner = NewScanner();
    SetScannerSpaceOption(scanner, IgnoreSpaces);
    while (TRUE) {
        printf("=> ");
        line = GetLine();
        if (line == NULL || StringEqual(line, "quit")) break;
        try {
            SetScannerString(scanner, line);
            exp = ParseExp(scanner);
            Unparse(FoldConstants(exp));
            printf("\n");
          except(ErrorException)
            printf("Error: %s\n", (string) GetExceptionValue());
        } endtry
    }
    return (0);
}

/*
 * Function: FoldConstants
 * Usage: newExp = FoldConstants(exp);
 * -----------------------------------
 * This function returns a new expression in which every
 * subexpression composed entirely of constants is replaced by an
 * integer node holding its value.  The argument is not changed.
 *
 * The two operands of a compound are folded first.  If both become
 * integer nodes, the operator is applied here and the compound
 * turns into a constant; otherwise a new compound is built from
 * the folded operands.  A division by the constant 0 is left in
 * the tree, so that the error shows up when the expression is
 * evaluated, as it would without the optimization.
 */

expressionADT FoldConstants(expressionADT exp)
{
    expressionADT lhs, rhs;
    char op;
    int x, y;

    switch (ExpType(exp)) {
      case IntegerType:
        return (NewIntegerExp(ExpInteger(exp)));
      case IdentifierType:
        return (NewIdentifierExp(ExpIdentifier(exp)));
      case CompoundType:
        op = ExpOperator(exp);
        lhs = FoldConstants(ExpLHS(exp));
        rhs = FoldConstants(ExpRHS(exp));
        if (ExpType(lhs) == IntegerType && ExpType(rhs) == IntegerType) {
            x = ExpInteger(lhs);
            y = ExpInteger(rhs);
            switch (op) {
              case '+': return (NewIntegerExp(x + y));
              case '-': return (NewIntegerExp(x - y));
              case '*': return (NewIntegerExp(x * y));
              case '/':
                if (y != 0) return (NewIntegerExp(x / y));
                break;
              default:
                break;
            }
        }
        return (NewCompoundExp(op, lhs, rhs));
    }
    Error("Illegal expression type");
    return (NULL);
}
