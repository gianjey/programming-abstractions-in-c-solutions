/*
 * File: eval.h
 * ------------
 * Exercise 14.15: interface to the evaluator of the interpreter
 * that represents expressions as s-expressions.  The functions are
 * those of the eval.h interface of the chapter, but EvalExp takes
 * a sexpADT.
 */

#ifndef _eval_h
#define _eval_h

#include "genlib.h"
#include "sexp.h"

/*
 * Function: EvalExp
 * Usage: n = EvalExp(exp);
 * ------------------------
 * This function evaluates an expression in s-expression form
 * (see parser.h) and returns its value.  Assignments store their value in the variable table.
 */

int EvalExp(sexpADT exp);

/*
 * Function: InitVariableTable
 * Usage: InitVariableTable();
 * ---------------------------
 * This function creates an empty variable table.  It must be
 * called before any other function of this interface; calling
 * it again forgets all the variables.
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

int GetIdentifierValue(string name);
void SetIdentifierValue(string name, int value);

#endif
