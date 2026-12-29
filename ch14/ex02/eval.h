/*
 * File: eval.h
 * ------------
 * Exercise 14.2: interface to the evaluator of the extended-
 * precision interpreter.  It is the eval.h interface of the chapter
 * with bigintADT in place of int.
 */

#ifndef _eval_h
#define _eval_h

#include "genlib.h"
#include "bigint.h"
#include "exp.h"

/*
 * Function: EvalExp
 * Usage: n = EvalExp(exp);
 * ------------------------
 * This function evaluates an expression tree and returns its
 * value.  Assignments store their value in the variable table.
 */

bigintADT EvalExp(expressionADT exp);

/*
 * Function: InitVariableTable
 * Usage: InitVariableTable();
 * ---------------------------
 * This function creates an empty variable table.  It must be
 * called before any other function of this interface.
 */

void InitVariableTable(void);

/*
 * Functions: GetIdentifierValue, SetIdentifierValue
 * Usage: value = GetIdentifierValue(name);
 *        SetIdentifierValue(name, value);
 * -------------------------------------------------
 * These functions read and set the value of a variable.  Reading
 * a variable that has never been set is an error.
 */

bigintADT GetIdentifierValue(string name);
void SetIdentifierValue(string name, bigintADT value);

#endif
