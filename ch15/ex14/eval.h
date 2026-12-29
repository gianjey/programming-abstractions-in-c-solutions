/*
 * File: eval.h
 * ------------
 * This interface exports the evaluator of the expression
 * interpreter.  It follows the eval.h interface of Chapter 14
 * of the book, except that the value of an expression is no
 * longer necessarily an integer (Chapter 15, exercise 14): it
 * can also be a set of integers.
 */

#ifndef _eval_h
#define _eval_h

#include "genlib.h"
#include "exp.h"
#include "set.h"

/*
 * Type: valueTypeT
 * ----------------
 * This type lists the two data types of the interpreter.
 */

typedef enum { IntegerValue, SetValue } valueTypeT;

/*
 * Type: valueT
 * ------------
 * This is the result of evaluating an expression: a tag and
 * either an integer or an integer set.  The sets handed out by
 * the evaluator are never modified afterwards, so a value can
 * be copied freely.
 */

typedef struct {
    valueTypeT type;
    union {
        int intRep;
        setADT setRep;
    } value;
} valueT;

/*
 * Function: EvalExp
 * Usage: value = EvalExp(exp);
 * ----------------------------
 * This function evaluates an expression tree and returns its
 * value.  Errors (an undefined variable, operands of different
 * types, a division by zero, ...) are reported with Error.
 */

valueT EvalExp(expressionADT exp);

/*
 * Function: InitVariableTable
 * Usage: InitVariableTable();
 * ---------------------------
 * This function must be called once, before any evaluation, to
 * create the table of variables.
 */

void InitVariableTable(void);

/*
 * Functions: GetIdentifierValue, SetIdentifierValue
 * Usage: value = GetIdentifierValue(name);
 *        SetIdentifierValue(name, value);
 * -------------------------------------------------
 * These functions return and change the value of a variable.
 * It is an error to ask for the value of a variable that has
 * never been assigned.
 */

valueT GetIdentifierValue(string name);
void SetIdentifierValue(string name, valueT value);

#endif
