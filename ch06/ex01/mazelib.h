/*
 * File: mazelib.h
 * ---------------
 * Chapter 6, exercise 1.  This interface follows the mazelib.h
 * interface given in the book (Figure 6-2): the names, types and
 * prototypes are the book's, the comments are ours.  The module
 * keeps a single maze in its private state; the client reads it
 * from a file and then asks questions about squares and walls.
 */

#ifndef _mazelib_h
#define _mazelib_h

#include "genlib.h"

/*
 * Type: pointT
 * ------------
 * A pair of integer coordinates that identifies one square.
 */

typedef struct {
    int x, y;
} pointT;

/*
 * Type: directionT
 * ----------------
 * The four directions in which one can leave a square.
 */

typedef enum { North, East, South, West } directionT;

/*
 * Function: ReadMazeMap
 * Usage: ReadMazeMap(filename);
 * -----------------------------
 * Reads the map of a maze from a text file into the private data
 * of the module, replacing any maze read before and clearing all
 * marks.  The file is a picture of the maze in which '+' is a
 * corner, '-' a horizontal wall, '|' a vertical wall, a space an
 * open passage and 'S' the start square, for example
 *
 *       +-+-+-+-+-+
 *       |     |
 *       + +-+ + +-+
 *       |S  |     |
 *       +-+-+-+-+-+
 *
 * The lines of the file alternate between wall lines and square
 * lines, and every square takes two characters.  Trailing spaces
 * may be left out.  The square in the lower left corner has the
 * coordinates (0, 0); x grows to the east and y to the north.
 * The function calls Error if the file cannot be opened or is not
 * a well-formed map.
 */

void ReadMazeMap(string filename);

/*
 * Function: GetStartPosition
 * Usage: pt = GetStartPosition();
 * -------------------------------
 * Returns the coordinates of the square marked 'S' in the map.
 */

pointT GetStartPosition(void);

/*
 * Function: OutsideMaze
 * Usage: if (OutsideMaze(pt)) . . .
 * ---------------------------------
 * Returns TRUE if pt does not lie inside the rectangle of squares
 * that makes up the maze.
 */

bool OutsideMaze(pointT pt);

/*
 * Function: WallExists
 * Usage: if (WallExists(pt, dir)) . . .
 * -------------------------------------
 * Returns TRUE if the side of square pt that faces direction dir
 * is closed by a wall.  The point must be inside the maze.
 */

bool WallExists(pointT pt, directionT dir);

/*
 * Functions: MarkSquare, UnmarkSquare, IsMarked
 * Usage: MarkSquare(pt);
 *        UnmarkSquare(pt);
 *        if (IsMarked(pt)) . . .
 * ---------------------------------------------
 * Set, clear and test the mark on square pt.  The point must be
 * inside the maze.
 */

void MarkSquare(pointT pt);
void UnmarkSquare(pointT pt);
bool IsMarked(pointT pt);

#endif
