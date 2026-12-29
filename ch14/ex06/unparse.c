/*
 * File: unparse.c
 * ---------------
 * Exercise 14.6: this file implements Unparse.  The precedence of
 * the operators is asked to the parser (Precedence in parser.h), so
 * that the unparser always agrees with the parser it is linked
 * with.
 */

#include <stdio.h>
#include "genlib.h"
#include "strlib.h"
#include "exp.h"
#include "parser.h"
#include "unparse.h"

/* Private function prototypes */

static void UnparseOperand(expressionADT exp, int parentPrec,
                           bool parensOnTie, bool leftmost);
static bool IsRightAssociative(char op);

/* Exported entries */

void Unparse(expressionADT exp)
{
    UnparseOperand(exp, 0, FALSE, TRUE);
}

/* Private functions */

/*
 * Function: UnparseOperand
 * Usage: UnparseOperand(exp, parentPrec, parensOnTie, leftmost);
 * --------------------------------------------------------------
 * This function displays exp as an operand of an operator whose
 * precedence is parentPrec.  A compound operand needs parentheses
 * in two cases:
 *
 * 1. its operator binds less tightly than the parent, as the sum
 *    in 3 * (x + 1);
 * 2. its operator has the same precedence as the parent and the
 *    operand is on the side where the parser would not have put
 *    it: the right side for operators that group to the left, as
 *    in a - (b - c), and the left side for those that group to
 *    the right.  The caller reports this case with parensOnTie.
 *
 * A negative constant (which the parser never produces, but
 * functions that compute new trees can) is also parenthesized,
 * unless it is the first thing displayed (leftmost is TRUE) or
 * the right side of an assignment.
 */

static void UnparseOperand(expressionADT exp, int parentPrec,
                           bool parensOnTie, bool leftmost)
{
    char op;
    int prec;
    bool parens, rightAssoc;

    switch (ExpType(exp)) {
      case IntegerType:
        if (ExpInteger(exp) < 0 && parentPrec > 1 && !leftmost) {
            printf("(%d)", ExpInteger(exp));
        } else {
            printf("%d", ExpInteger(exp));
        }
        break;
      case IdentifierType:
        printf("%s", ExpIdentifier(exp));
        break;
      case CompoundType:
        op = ExpOperator(exp);
        prec = Precedence(CharToString(op));
        rightAssoc = IsRightAssociative(op);
        parens = (prec < parentPrec)
                 || (prec == parentPrec && parensOnTie);
        if (parens) printf("(");
        UnparseOperand(ExpLHS(exp), prec, rightAssoc, leftmost && !parens);
        printf(" %c ", op);
        UnparseOperand(ExpRHS(exp), prec, !rightAssoc, FALSE);
        if (parens) printf(")");
        break;
    }
}

/*
 * Function: IsRightAssociative
 * Usage: if (IsRightAssociative(op)) . . .
 * ----------------------------------------
 * This function returns TRUE for the operators that the parser
 * groups from right to left: the assignment and, in the exercises
 * that add it to the parser, the power operator ^.
 */

static bool IsRightAssociative(char op)
{
    return (op == '=' || op == '^');
}
