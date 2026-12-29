/*
 * File: diff.c
 * ------------
 * Exercise 14.9: this file implements Differentiate by applying
 * the standard rules of calculus to the nodes of the tree:
 *
 *     x' = 1                      (x is the variable var)
 *     c' = 0                      (constant or other variable)
 *     (u + v)' = u' + v'
 *     (u - v)' = u' - v'
 *     (u * v)' = u * v' + v * u'
 *     (u / v)' = (u * v' - v * u') / v ^ 2
 *     (u ^ n)' = n * u ^ (n - 1) * u'     (n integer constant)
 */

#include <stdio.h>
#include "genlib.h"
#include "strlib.h"
#include "exp.h"
#include "diff.h"

/*
 * Implementation notes: Differentiate
 * -----------------------------------
 * The function is a direct transcription of the rules; each
 * recursive call differentiates an operand.  The new tree reuses
 * the subtrees u and v of the original expression instead of
 * copying them, which is safe because expression nodes are never
 * modified once they are created.
 *
 * A power with exponent 0 is the constant 1, so its derivative is
 * simply 0.  Applying the general rule would produce the factor
 * u ^ (0 - 1), which the evaluator cannot compute with integers.
 */

expressionADT Differentiate(expressionADT exp, string var)
{
    expressionADT u, v, du, dv;
    int n;

    switch (ExpType(exp)) {
      case IntegerType:
        return (NewIntegerExp(0));
      case IdentifierType:
        return (NewIntegerExp(StringEqual(ExpIdentifier(exp), var) ? 1 : 0));
      case CompoundType:
        break;
    }
    u = ExpLHS(exp);
    v = ExpRHS(exp);
    switch (ExpOperator(exp)) {
      case '+':
      case '-':
        du = Differentiate(u, var);
        dv = Differentiate(v, var);
        return (NewCompoundExp(ExpOperator(exp), du, dv));
      case '*':
        du = Differentiate(u, var);
        dv = Differentiate(v, var);
        return (NewCompoundExp('+',
                               NewCompoundExp('*', u, dv),
                               NewCompoundExp('*', v, du)));
      case '/':
        du = Differentiate(u, var);
        dv = Differentiate(v, var);
        return (NewCompoundExp('/',
                    NewCompoundExp('-',
                                   NewCompoundExp('*', u, dv),
                                   NewCompoundExp('*', v, du)),
                    NewCompoundExp('^', v, NewIntegerExp(2))));
      case '^':
        if (ExpType(v) != IntegerType) {
            Error("The exponent of ^ must be an integer constant");
        }
        n = ExpInteger(v);
        if (n == 0) return (NewIntegerExp(0));
        du = Differentiate(u, var);
        return (NewCompoundExp('*',
                    NewCompoundExp('*',
                        NewIntegerExp(n),
                        NewCompoundExp('^', u, NewIntegerExp(n - 1))),
                    du));
      case '=':
        Error("An assignment cannot be differentiated");
        break;
      default:
        Error("Illegal operator %c", ExpOperator(exp));
        break;
    }
    return (NULL);
}
