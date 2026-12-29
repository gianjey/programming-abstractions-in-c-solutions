/*
 * File: program.c
 * ---------------
 * Exercise 14.16: this file implements the program.h interface.
 * The lines are kept in a linked list sorted by line number.
 */

#include <stdio.h>
#include "genlib.h"
#include "strlib.h"
#include "statement.h"
#include "program.h"

/*
 * Type: lineT
 * -----------
 * One line of the program in the sorted list.
 */

typedef struct lineT {
    int number;
    string text;
    statementADT stmt;
    struct lineT *link;
} lineT;

/*
 * Type: programCDT
 * ----------------
 * A program is the list of its lines.  The list starts with a
 * dummy cell, so that inserting and deleting at the front need no
 * special case.
 */

struct programCDT {
    lineT *start;
};

/* Private function prototypes */

static lineT *FindPrevious(programADT program, int number);
static lineT *FindLine(programADT program, int number);

/* Exported entries */

programADT NewProgram(void)
{
    programADT program;

    program = New(programADT);
    program->start = New(lineT *);
    program->start->number = NoLine;
    program->start->link = NULL;
    return (program);
}

void SetProgramLine(programADT program, int number,
                    string text, statementADT stmt)
{
    lineT *prev, *lp;

    prev = FindPrevious(program, number);
    lp = prev->link;
    if (lp == NULL || lp->number != number) {
        lp = New(lineT *);
        lp->number = number;
        lp->link = prev->link;
        prev->link = lp;
    }
    lp->text = CopyString(text);
    lp->stmt = stmt;
}

void DeleteProgramLine(programADT program, int number)
{
    lineT *prev, *lp;

    prev = FindPrevious(program, number);
    lp = prev->link;
    if (lp != NULL && lp->number == number) {
        prev->link = lp->link;
        FreeBlock(lp);
    }
}

int FirstProgramLine(programADT program)
{
    lineT *lp;

    lp = program->start->link;
    return ((lp == NULL) ? NoLine : lp->number);
}

int NextProgramLine(programADT program, int number)
{
    lineT *lp;

    lp = FindPrevious(program, number + 1)->link;
    return ((lp == NULL) ? NoLine : lp->number);
}

bool ProgramLineExists(programADT program, int number)
{
    lineT *lp;

    lp = FindPrevious(program, number)->link;
    return (lp != NULL && lp->number == number);
}

string ProgramLineText(programADT program, int number)
{
    return (FindLine(program, number)->text);
}

statementADT ProgramLineStatement(programADT program, int number)
{
    return (FindLine(program, number)->stmt);
}

/* Private functions */

/*
 * Function: FindPrevious
 * Usage: prev = FindPrevious(program, number);
 * --------------------------------------------
 * This function returns the last cell whose line number is less
 * than number (possibly the dummy cell).  The cell after it, if
 * any, is the first line whose number is greater than or equal to
 * number.
 */

static lineT *FindPrevious(programADT program, int number)
{
    lineT *prev;

    prev = program->start;
    while (prev->link != NULL && prev->link->number < number) {
        prev = prev->link;
    }
    return (prev);
}

/*
 * Function: FindLine
 * Usage: lp = FindLine(program, number);
 * --------------------------------------
 * This function returns the cell of the line with the given
 * number and calls Error if there is no such line.
 */

static lineT *FindLine(programADT program, int number)
{
    lineT *lp;

    lp = FindPrevious(program, number)->link;
    if (lp == NULL || lp->number != number) {
        Error("Line %d does not exist", number);
    }
    return (lp);
}
