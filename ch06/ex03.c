/*
 * File: ex03.c
 * ------------
 * Chapter 6, exercise 3.  This program measures what the call to
 * UnmarkSquare costs in the recursive maze solver.  It solves the
 * same maze twice, once unmarking each square when backtracking
 * out of it and once leaving the marks in place, and reports the
 * number of calls to SolveMaze in each case.
 *
 * The default file loop.txt is the maze shown with this exercise
 * in the book: the start square opens to the north onto a 4 x 4
 * room without inner walls and without exit, and the only way
 * out is the corridor to the west.  Because north is tried first,
 * the solver has to give up on the whole room before it finds the
 * corridor.  The results are discussed in ex03.md.
 *
 * The maze is handled through the mazelib.h interface of the
 * book, implemented in ex01/mazelib.c.
 */

#include <stdio.h>
#include "genlib.h"
#include "simpio.h"
#include "mazelib.h"

#define DefaultMazeFile "loop.txt"

/*
 * Private variables
 * -----------------
 * nCalls counts the calls to SolveMaze; unmarkOnFailure selects
 * which version of the algorithm is run.
 */

static long nCalls;
static bool unmarkOnFailure;

/* Private function prototypes */

static void RunTrial(string filename, bool unmark);
static bool SolveMaze(pointT pt);
static pointT AdjacentPoint(pointT pt, directionT dir);

/* Main program */

int main(void)
{
    string filename;

    printf("Maze file [%s]: ", DefaultMazeFile);
    filename = GetLine();
    if (filename[0] == '\0') filename = DefaultMazeFile;
    RunTrial(filename, TRUE);
    RunTrial(filename, FALSE);
    return (0);
}

/*
 * Function: RunTrial
 * Usage: RunTrial(filename, unmark);
 * ----------------------------------
 * Reads the maze again, so that no marks are left from an earlier
 * trial, solves it with or without the unmarking step and prints
 * the number of calls that were needed.
 */

static void RunTrial(string filename, bool unmark)
{
    bool solved;

    ReadMazeMap(filename);
    nCalls = 0;
    unmarkOnFailure = unmark;
    solved = SolveMaze(GetStartPosition());
    printf("%s UnmarkSquare: %s, %ld calls to SolveMaze.\n",
           unmark ? "With   " : "Without",
           solved ? "solved" : "no solution", nCalls);
}

/*
 * Function: SolveMaze
 * Usage: if (SolveMaze(pt)) . . .
 * -------------------------------
 * The backtracking solver of the chapter, extended to count its
 * own calls and to skip the unmarking step when the variable
 * unmarkOnFailure is FALSE.
 */

static bool SolveMaze(pointT pt)
{
    directionT dir;

    nCalls++;
    if (OutsideMaze(pt)) return (TRUE);
    if (IsMarked(pt)) return (FALSE);
    MarkSquare(pt);
    for (dir = North; dir <= West; dir++) {
        if (!WallExists(pt, dir) && SolveMaze(AdjacentPoint(pt, dir))) {
            return (TRUE);
        }
    }
    if (unmarkOnFailure) UnmarkSquare(pt);
    return (FALSE);
}

/*
 * Function: AdjacentPoint
 * Usage: newpt = AdjacentPoint(pt, dir);
 * --------------------------------------
 * Returns the point one step away from pt in direction dir.
 */

static pointT AdjacentPoint(pointT pt, directionT dir)
{
    switch (dir) {
      case North: pt.y++; break;
      case East:  pt.x++; break;
      case South: pt.y--; break;
      case West:  pt.x--; break;
    }
    return (pt);
}
