/*
 * File: ex02.c
 * ------------
 * Chapter 6, exercise 2.  This program computes the length of the
 * shortest path out of a maze with the function
 * ShortestPathLength.  The length of a path is the number of
 * steps needed to leave the maze, which is the same as the number
 * of squares on the path, the starting square included.
 *
 * The maze is handled through the mazelib.h interface of the
 * book, implemented in ex01/mazelib.c.  The default file maze.txt
 * is the maze shown with this exercise in the book, whose
 * shortest path has length 11.
 */

#include <stdio.h>
#include "genlib.h"
#include "simpio.h"
#include "mazelib.h"

/*
 * Constant: NoSolution
 * --------------------
 * Value returned by ShortestPathLength when no exit can be
 * reached.  It is larger than any possible path length.
 */

#define NoSolution 10000

#define DefaultMazeFile "maze.txt"

/*
 * Constant: NDirections
 * ---------------------
 * The number of values of directionT, which are numbered from
 * North (0) to West (3).
 */

#define NDirections 4

/* Private function prototypes */

static int ShortestPathLength(pointT pt);
static pointT NeighborOf(pointT pt, directionT dir);

/* Main program */

int main(void)
{
    string filename;
    int len;

    printf("Maze file [%s]: ", DefaultMazeFile);
    filename = GetLine();
    if (filename[0] == '\0') filename = DefaultMazeFile;
    ReadMazeMap(filename);
    len = ShortestPathLength(GetStartPosition());
    if (len == NoSolution) {
        printf("The maze has no solution.\n");
    } else {
        printf("The shortest path has length %d.\n", len);
    }
    return (0);
}

/*
 * Function: ShortestPathLength
 * Usage: len = ShortestPathLength(pt);
 * ------------------------------------
 * Returns the length of the shortest path from pt to any exit of
 * the maze that avoids the squares currently marked, or
 * NoSolution if there is none.  A point outside the maze needs no
 * steps.  Otherwise the function marks the square, asks for the
 * shortest path from each neighbor that can be reached, keeps the
 * smallest answer and adds one for the step to that neighbor.
 * Here the square has to be unmarked before returning, because a
 * square that is useless on one path may lie on a shorter one.
 */

static int ShortestPathLength(pointT pt)
{
    directionT dir;
    int len, shortest;

    if (OutsideMaze(pt)) return (0);
    if (IsMarked(pt)) return (NoSolution);
    shortest = NoSolution;
    MarkSquare(pt);
    for (dir = North; dir < NDirections; dir++) {
        if (!WallExists(pt, dir)) {
            len = ShortestPathLength(NeighborOf(pt, dir));
            if (len != NoSolution && len + 1 < shortest) {
                shortest = len + 1;
            }
        }
    }
    UnmarkSquare(pt);
    return (shortest);
}

/*
 * Function: NeighborOf
 * Usage: next = NeighborOf(pt, dir);
 * ----------------------------------
 * Returns the square that touches side dir of square pt.  The
 * table gives the change in x and y for each direction, in the
 * order of the directionT values.
 */

static pointT NeighborOf(pointT pt, directionT dir)
{
    static const int dx[NDirections] = { 0, 1, 0, -1 };
    static const int dy[NDirections] = { 1, 0, -1, 0 };
    pointT next;

    next.x = pt.x + dx[dir];
    next.y = pt.y + dy[dir];
    return (next);
}
