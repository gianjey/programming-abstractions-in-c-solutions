/*
 * File: ex05.c
 * ------------
 * Chapter 6, exercise 5.  This is the maze program with a
 * graphical display.  It reads a maze, solves it by recursive
 * backtracking and draws a diagram of the maze with the graphics
 * library of the book: the walls as lines, the start square as a
 * circle and every other square of the solution path as a cross,
 * in the style of the diagrams of the chapter.
 *
 * With the graphics library of this repository the picture is
 * written to the PostScript file graphics.ps.  Since that library
 * can only add lines to the picture and cannot erase them, the
 * drawing is made once, after the solver has finished, when the
 * marked squares are exactly the squares of the solution path.
 *
 * The maze is handled through the mazelib.h interface of the
 * book, implemented in ex01/mazelib.c.  The drawing code uses
 * only that interface.
 */

#include <stdio.h>
#include "genlib.h"
#include "simpio.h"
#include "graphics.h"
#include "mazelib.h"

#define DefaultMazeFile "maze.txt"

/*
 * Constants
 * ---------
 * MaxSquareSize -- Largest side of a square, in inches
 * Margin        -- Space kept free around the diagram, in inches
 * MarkFraction  -- Size of the cross and of the circle as a
 *                  fraction of the side of a square
 */

#define MaxSquareSize 0.5
#define Margin        1.0
#define MarkFraction  0.5

/*
 * Private variables
 * -----------------
 * Geometry of the diagram, set by InitDiagram: the coordinates of
 * the lower left corner of the maze, the side of a square and the
 * size of the maze in squares.
 */

static double originX, originY, squareSize;
static int mazeWidth, mazeHeight;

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
static void InitDiagram(void);
static void DrawMaze(void);
static void DrawWall(pointT pt, directionT dir);
static void DrawSolution(void);
static void DrawCross(pointT pt);
static void DrawCircle(pointT pt);

/* Main program */

int main(void)
{
    string filename;
    bool solved;

    InitGraphics();
    printf("Maze file [%s]: ", DefaultMazeFile);
    filename = GetLine();
    if (filename[0] == '\0') filename = DefaultMazeFile;
    ReadMazeMap(filename);
    InitDiagram();
    DrawMaze();
    solved = SolveMaze(GetStartPosition());
    if (solved) {
        DrawSolution();
        printf("The diagram shows the maze and a solution path.\n");
    } else {
        DrawCircle(GetStartPosition());
        printf("The maze has no solution; the diagram shows the maze.\n");
    }
    return (0);
}

/*
 * Function: SolveMaze
 * Usage: if (SolveMaze(pt)) . . .
 * -------------------------------
 * Returns TRUE if an exit can be reached from pt without passing
 * through a marked square.  The squares are unmarked when the
 * search backs out of them, so that on success the marked squares
 * are those of the solution path and no others.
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
 * Function: InitDiagram
 * Usage: InitDiagram();
 * ---------------------
 * Finds the size of the maze by walking along the two axes until
 * OutsideMaze reports the end, then chooses a square size that
 * makes the maze fit in the window and centers the diagram.
 */

static void InitDiagram(void)
{
    pointT pt;
    double availableWidth, availableHeight;

    pt.x = pt.y = 0;
    while (!OutsideMaze(pt)) pt.x++;
    mazeWidth = pt.x;
    pt.x = 0;
    while (!OutsideMaze(pt)) pt.y++;
    mazeHeight = pt.y;
    availableWidth = GetWindowWidth() - 2 * Margin;
    availableHeight = GetWindowHeight() - 2 * Margin;
    squareSize = MaxSquareSize;
    if (squareSize * mazeWidth > availableWidth) {
        squareSize = availableWidth / mazeWidth;
    }
    if (squareSize * mazeHeight > availableHeight) {
        squareSize = availableHeight / mazeHeight;
    }
    originX = (GetWindowWidth() - squareSize * mazeWidth) / 2;
    originY = (GetWindowHeight() - squareSize * mazeHeight) / 2;
}

/*
 * Function: DrawMaze
 * Usage: DrawMaze();
 * ------------------
 * Draws every wall of the maze once: the north and west sides of
 * each square, plus the south sides of the bottom row and the
 * east sides of the last column.
 */

static void DrawMaze(void)
{
    pointT pt;

    for (pt.y = 0; pt.y < mazeHeight; pt.y++) {
        for (pt.x = 0; pt.x < mazeWidth; pt.x++) {
            if (WallExists(pt, North)) DrawWall(pt, North);
            if (WallExists(pt, West)) DrawWall(pt, West);
            if (pt.y == 0 && WallExists(pt, South)) DrawWall(pt, South);
            if (pt.x == mazeWidth - 1 && WallExists(pt, East)) {
                DrawWall(pt, East);
            }
        }
    }
}

/*
 * Function: DrawWall
 * Usage: DrawWall(pt, dir);
 * -------------------------
 * Draws the side of square pt that faces direction dir.
 */

static void DrawWall(pointT pt, directionT dir)
{
    double x, y;

    x = originX + pt.x * squareSize;
    y = originY + pt.y * squareSize;
    switch (dir) {
      case North:
        MovePen(x, y + squareSize);
        DrawLine(squareSize, 0);
        break;
      case East:
        MovePen(x + squareSize, y);
        DrawLine(0, squareSize);
        break;
      case South:
        MovePen(x, y);
        DrawLine(squareSize, 0);
        break;
      case West:
        MovePen(x, y);
        DrawLine(0, squareSize);
        break;
    }
}

/*
 * Function: DrawSolution
 * Usage: DrawSolution();
 * ----------------------
 * Draws a circle in the start square and a cross in every other
 * marked square.
 */

static void DrawSolution(void)
{
    pointT pt, start;

    start = GetStartPosition();
    for (pt.y = 0; pt.y < mazeHeight; pt.y++) {
        for (pt.x = 0; pt.x < mazeWidth; pt.x++) {
            if (pt.x == start.x && pt.y == start.y) {
                DrawCircle(pt);
            } else if (IsMarked(pt)) {
                DrawCross(pt);
            }
        }
    }
}

/*
 * Function: DrawCross
 * Usage: DrawCross(pt);
 * ---------------------
 * Draws a diagonal cross in the middle of square pt.
 */

static void DrawCross(pointT pt)
{
    double cx, cy, half;

    cx = originX + (pt.x + 0.5) * squareSize;
    cy = originY + (pt.y + 0.5) * squareSize;
    half = MarkFraction * squareSize / 2;
    MovePen(cx - half, cy - half);
    DrawLine(2 * half, 2 * half);
    MovePen(cx - half, cy + half);
    DrawLine(2 * half, -2 * half);
}

/*
 * Function: DrawCircle
 * Usage: DrawCircle(pt);
 * ----------------------
 * Draws a circle in the middle of square pt.
 */

static void DrawCircle(pointT pt)
{
    double cx, cy, r;

    cx = originX + (pt.x + 0.5) * squareSize;
    cy = originY + (pt.y + 0.5) * squareSize;
    r = MarkFraction * squareSize / 2;
    MovePen(cx + r, cy);
    DrawArc(r, 0, 360);
}
