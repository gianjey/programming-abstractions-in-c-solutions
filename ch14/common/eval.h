/*
 * File: eval.h
 * ------------
 * Interface to the expression evaluator.  The exported functions
 * follow the eval.h interface of chapter 14 of the book; the
 * implementation in eval.c was written for this repository.
 */

#ifndef _eval_h
#define _eval_h

#include "genlib.h"
#include "exp.h"

/*
 * Function: EvalExp
 * Usage: n = EvalExp(exp);
 * ------------------------
 * This function evaluates an expression tree and returns its
 * value.  Assignments store their value in the variable table.
 */

int EvalExp(expressionADT exp);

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
