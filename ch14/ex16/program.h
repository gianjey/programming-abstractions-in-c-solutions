/*
 * File: program.h
 * ---------------
 * Exercise 14.16: interface of the module that stores a BASIC
 * program, that is, a collection of numbered lines kept in
 * ascending order of line number.  For each line the module keeps
 * the source text (for LIST) and the parsed statement (for RUN).
 */

#ifndef _program_h
#define _program_h

#include "genlib.h"
#include "statement.h"

/*
 * Constant: NoLine
 * ----------------
 * Value returned in place of a line number when there is no such
 * line.  Real line numbers are never negative.
 */

#define NoLine (-1)

/*
 * Type: programADT
 * ----------------
 * Abstract type of a stored program.
 */

typedef struct programCDT *programADT;

/*
 * Function: NewProgram
 * Usage: program = NewProgram();
 * ------------------------------
 * This function creates an empty program.
 */

programADT NewProgram(void);

/*
 * Function: SetProgramLine
 * Usage: SetProgramLine(program, number, text, stmt);
 * ---------------------------------------------------
 * This function stores a line in the program, at the position
 * given by its number.  A line with the same number is replaced.
 * The text is the source of the statement without the number.
 */

void SetProgramLine(programADT program, int number,
                    string text, statementADT stmt);

/*
 * Function: DeleteProgramLine
 * Usage: DeleteProgramLine(program, number);
 * ------------------------------------------
 * This function removes the line with the given number, if it
 * exists.
 */

void DeleteProgramLine(programADT program, int number);

/*
 * Functions: FirstProgramLine, NextProgramLine
 * Usage: number = FirstProgramLine(program);
 *        number = NextProgramLine(program, number);
 * -------------------------------------------------
 * FirstProgramLine returns the lowest line number in the program
 * and NextProgramLine the lowest line number greater than the
 * argument.  Both return NoLine if there is no such line.
 */

int FirstProgramLine(programADT program);
int NextProgramLine(programADT program, int number);

/*
 * Function: ProgramLineExists
 * Usage: if (ProgramLineExists(program, number)) . . .
 * ----------------------------------------------------
 * This function returns TRUE if the program has a line with the
 * given number.
 */

bool ProgramLineExists(programADT program, int number);

/*
 * Functions: ProgramLineText, ProgramLineStatement
 * Usage: text = ProgramLineText(program, number);
 *        stmt = ProgramLineStatement(program, number);
 * ----------------------------------------------------
 * These functions return the source text and the parsed statement
 * of the line with the given number, which must exist.
 */

string ProgramLineText(programADT program, int number);
statementADT ProgramLineStatement(programADT program, int number);

#endif
