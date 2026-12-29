/*
 * File: diff.h
 * ------------
 * Exercise 14.9: interface of the symbolic differentiation
 * function.
 */

#ifndef _diff_h
#define _diff_h

#include "genlib.h"
#include "exp.h"

/*
 * Function: Differentiate
 * Usage: derivative = Differentiate(exp, var);
 * --------------------------------------------
 * This function returns a new expression that is the derivative
 * of exp with respect to the variable named var.  The expression
 * may contain the operators + - * / and ^; the exponent of ^ must
 * be an integer constant.  An assignment cannot be differentiated.
 * The result is not simplified.
 */

expressionADT Differentiate(expressionADT exp, string var);

#endif
