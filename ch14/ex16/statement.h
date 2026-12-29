/*
 * File: statement.h
 * -----------------
 * Exercise 14.16: interface of the module that parses and executes
 * the statements of the minimal BASIC:
 *
 *     REM comments         a comment; the rest of the line is ignored
 *     LET var = exp        assigns the value of exp to var
 *     PRINT exp            displays the value of exp on a line
 *     INPUT var            displays " ? " and reads an integer into var
 *     GOTO n               continues from line n
 *     IF e1 op e2 THEN n   continues from line n if the comparison
 *                          holds; op is =, < or >
 *     END                  stops the program
 *
 * Keywords may be typed in upper or lower case.  Expressions are
 * those of the chapter (integers, variables, parentheses and the
 * operators + - * /) without the assignment operator.
 */

#ifndef _statement_h
#define _statement_h

#include "genlib.h"
#include "scanadt.h"

/*
 * Type: statementADT
 * ------------------
 * Abstract type of a parsed statement.
 */

typedef struct statementCDT *statementADT;

/*
 * Constants: NextStatement, StopProgram
 * -------------------------------------
 * Special values returned by ExecuteStatement in place of a line
 * number: go on with the following line, or stop the program.
 */

#define NextStatement (-1)
#define StopProgram (-2)

/*
 * Function: ParseStatement
 * Usage: stmt = ParseStatement(scanner);
 * --------------------------------------
 * This function parses the statement formed by all the tokens
 * left in the scanner and returns its internal form.  It calls
 * Error if the tokens are not a legal statement.
 */

statementADT ParseStatement(scannerADT scanner);

/*
 * Function: ExecuteStatement
 * Usage: next = ExecuteStatement(stmt);
 * -------------------------------------
 * This function executes a statement.  It returns the number of
 * the line to execute next when the statement transfers control
 * (GOTO, or IF with a true condition), StopProgram for END and
 * NextStatement in every other case.  Variables are kept in the
 * variable table of eval.h, which must have been initialized.
 */

int ExecuteStatement(statementADT stmt);

#endif
