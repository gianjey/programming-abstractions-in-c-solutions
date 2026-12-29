/*
 * File: simplify.h
 * ----------------
 * Exercise 14.10: interface of the function that simplifies an
 * expression by way of its polynomial form.
 */

#ifndef _simplify_h
#define _simplify_h

#include "genlib.h"
#include "exp.h"

/*
 * Function: Simplify
 * Usage: newExp = Simplify(exp);
 * ------------------------------
 * This function tries to write exp as a polynomial in one variable
 * with integer coefficients and, if it succeeds, returns a new
 * expression built from that polynomial, with the terms in order
 * of decreasing degree.  If exp cannot be converted (it uses more
 * than one variable, an assignment, a division that does not give
 * a polynomial, or an exponent that is not a nonnegative constant)
 * the function returns exp itself, unchanged.
 */

expressionADT Simplify(expressionADT exp);

#endif
