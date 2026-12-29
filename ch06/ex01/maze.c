/*
 * File: maze.c
 * ------------
 * Chapter 6, exercise 1.  Test program for the mazelib module
 * written for this exercise.  It reads a maze, prints what the
 * module knows about it, solves it with the recursive
 * backtracking strategy described in the chapter (mark the
 * square, try each open direction, unmark on failure) and prints
 * the maze again with the solution path.
 *
 * The name of the map file is read from the user; an empty line
 * selects the default file.
 */

#include <stdio.h>
#include "genlib.h"
#include "simpio.h"
#include "mazelib.h"

#define DefaultMazeFile "maze.txt"

/*
 * Constant: NDirections
 * ---------------------
 * The number of values of directionT, which are numbered from
 * North (0) to West (3).
 */

#define NDirections 4

/* Private function prototypes */

static bool SolveMaze(pointT pt);
static pointT NeighborOf(pointT pt, directionT dir);
static void GetMazeSize(int *pWidth, int *pHeight);
static void DisplayMaze(void);

/* Main program */

int main(void)
{
    string filename;
    pointT start;
    int width, height;

    printf("Maze file [%s]: ", DefaultMazeFile);
    filename = GetLine();
    if (filename[0] == '\0') filename = DefaultMazeFile;
    ReadMazeMap(filename);
    start = GetStartPosition();
    GetMazeSize(&width, &height);
    printf("The maze is %d squares wide and %d squares high.\n",
           width, height);
    printf("The start square is (%d, %d).\n\n", start.x, start.y);
    DisplayMaze();
    if (SolveMaze(start)) {
        printf("\nThe marked squares show a solution:\n\n");
        DisplayMaze();
    } else {
        printf("\nThe maze has no solution.\n");
    }
    return (0);
}

/*
 * Function: SolveMaze
 * Usage: if (SolveMaze(pt)) . . .
 * -------------------------------
 * Returns TRUE if an exit can be reached from pt without passing
 * through a marked square.  On success the squares of the path
 * are left marked; on failure all marks are as they were.
 */

static bool SolveMaze(pointT pt)
{
    bool escaped;
    int d;

    if (OutsideMaze(pt)) return (TRUE);
    if (IsMarked(pt)) return (FALSE);
    MarkSquare(pt);
    escaped = FALSE;
    for (d = 0; d < NDirections && !escaped; d++) {
        if (WallExists(pt, (directionT) d)) continue;
        escaped = SolveMaze(NeighborOf(pt, (directionT) d));
    }
    if (!escaped) UnmarkSquare(pt);
    return (escaped);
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

/*
 * Function: GetMazeSize
 * Usage: GetMazeSize(&width, &height);
 * ------------------------------------
 * Works out the size of the maze using only the interface: the
 * squares start at (0, 0), so it is enough to walk along each
 * axis until OutsideMaze says the maze has ended.
 */

static void GetMazeSize(int *pWidth, int *pHeight)
{
    pointT pt;

    pt.x = pt.y = 0;
    while (!OutsideMaze(pt)) pt.x++;
    *pWidth = pt.x;
    pt.x = 0;
    while (!OutsideMaze(pt)) pt.y++;
    *pHeight = pt.y;
}

/*
 * Function: DisplayMaze
 * Usage: DisplayMaze();
 * ---------------------
 * Prints the maze in the format of the map file, rebuilding it
 * from the answers of WallExists.  The start square is shown as
 * 'S' and the other marked squares as 'x'.
 */

static void DisplayMaze(void)
{
    pointT pt, start;
    int width, height;

    GetMazeSize(&width, &height);
    start = GetStartPosition();
    for (pt.y = height - 1; pt.y >= 0; pt.y--) {
        for (pt.x = 0; pt.x < width; pt.x++) {
            printf("+%c", WallExists(pt, North) ? '-' : ' ');
        }
        printf("+\n");
        for (pt.x = 0; pt.x < width; pt.x++) {
            printf("%c", WallExists(pt, West) ? '|' : ' ');
            if (pt.x == start.x && pt.y == start.y) {
                printf("S");
            } else {
                printf("%c", IsMarked(pt) ? 'x' : ' ');
            }
        }
        pt.x = width - 1;
        printf("%c\n", WallExists(pt, East) ? '|' : ' ');
    }
    pt.y = 0;
    for (pt.x = 0; pt.x < width; pt.x++) {
        printf("+%c", WallExists(pt, South) ? '-' : ' ');
    }
    printf("+\n");
}
