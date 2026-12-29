/*
 * File: ex04.c
 * ------------
 * Chapter 6, exercise 4.  This program finds a path out of a maze
 * with the function FindPath, which records the path in an array
 * of points instead of relying on the marks left in the maze, and
 * then prints the coordinates of the points on the path.
 *
 * Because the path is stored separately, the marks only have to
 * say "this square has been tried", so squares are never
 * unmarked and each one is explored at most once.
 *
 * The maze is handled through the mazelib.h interface of the
 * book, implemented in ex01/mazelib.c.
 */

#include <stdio.h>
#include "genlib.h"
#include "simpio.h"
#include "mazelib.h"

#define DefaultMazeFile "maze.txt"

/*
 * Constant: MaxPath
 * -----------------
 * Allocated size of the path array in the main program.
 */

#define MaxPath 500

/*
 * Constant: NDirections
 * ---------------------
 * The number of values of directionT, which are numbered from
 * North (0) to West (3).
 */

#define NDirections 4

/* Private function prototypes */

static int FindPath(pointT pt, pointT path[], int pathSize);
static pointT NeighborOf(pointT pt, directionT dir);

/* Main program */

int main(void)
{
    pointT path[MaxPath];
    string filename;
    int i, len;

    printf("Maze file [%s]: ", DefaultMazeFile);
    filename = GetLine();
    if (filename[0] == '\0') filename = DefaultMazeFile;
    ReadMazeMap(filename);
    len = FindPath(GetStartPosition(), path, MaxPath);
    if (len == 0) {
        printf("No solution exists.\n");
    } else {
        printf("The following path is a solution:\n");
        for (i = 0; i < len; i++) {
            printf("  (%d, %d)\n", path[i].x, path[i].y);
        }
    }
    return (0);
}

/*
 * Function: FindPath
 * Usage: len = FindPath(pt, path, pathSize);
 * ------------------------------------------
 * Looks for a path from pt to the outside of the maze that does
 * not pass through marked squares.  If there is one, the function
 * stores its points in path, from pt itself to the first point
 * outside the maze, and returns how many points it stored.  If
 * there is none, or if the path does not fit in the pathSize
 * elements of the array, the function returns 0.
 *
 * The first element of the array always receives the current
 * point; the rest of the path is produced by the recursive call,
 * which is given the remainder of the array (path + 1) and the
 * space left in it.
 */

static int FindPath(pointT pt, pointT path[], int pathSize)
{
    directionT dir;
    int len;

    if (pathSize < 1) return (0);
    path[0] = pt;
    if (OutsideMaze(pt)) return (1);
    if (IsMarked(pt)) return (0);
    MarkSquare(pt);
    for (dir = North; dir < NDirections; dir++) {
        if (!WallExists(pt, dir)) {
            len = FindPath(NeighborOf(pt, dir), path + 1, pathSize - 1);
            if (len > 0) return (len + 1);
        }
    }
    return (0);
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
