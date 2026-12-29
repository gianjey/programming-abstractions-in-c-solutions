/*
 * File: mazelib.c
 * ---------------
 * Chapter 6, exercise 1.  This file implements the mazelib.h
 * interface.  The maze is kept in static variables private to
 * this module.
 *
 * Representation.  A maze of nCols x nRows squares has walls only
 * on the edges between squares, so the module stores the edges:
 *
 *   hWalls[y][x]  is TRUE if there is a wall on the SOUTH side of
 *                 square (x, y); row nRows holds the north sides
 *                 of the top row of squares.
 *   vWalls[y][x]  is TRUE if there is a wall on the WEST side of
 *                 square (x, y); column nCols holds the east
 *                 sides of the rightmost column of squares.
 *
 * Each wall is therefore stored once, and the two squares that
 * share it always agree.  A third array holds the marks.
 */

#include <stdio.h>
#include <string.h>
#include "genlib.h"
#include "simpio.h"
#include "mazelib.h"

/*
 * Constants: MaxRows, MaxCols
 * ---------------------------
 * The largest maze the module can hold.
 */

#define MaxRows 50
#define MaxCols 50

/* Private state */

static bool hWalls[MaxRows + 1][MaxCols];
static bool vWalls[MaxRows][MaxCols + 1];
static bool marks[MaxRows][MaxCols];
static int nRows = 0;
static int nCols = 0;
static pointT startPosition;
static bool startDefined = FALSE;

/* Private function prototypes */

static int ReadAllLines(string filename, string lines[]);
static char CharAt(string line, int i);
static void ParseWallLine(string line, int y);
static void ParseSquareLine(string line, int y);
static void CheckInside(pointT pt, string caller);

/* Exported entries */

void ReadMazeMap(string filename)
{
    string lines[2 * MaxRows + 2];
    int i, x, y, nLines, len, widest;

    nLines = ReadAllLines(filename, lines);
    if (nLines < 3 || nLines % 2 == 0) {
        Error("ReadMazeMap: %s must have an odd number of lines (3 or more)",
              filename);
    }
    widest = 0;
    for (i = 0; i < nLines; i++) {
        len = strlen(lines[i]);
        if (len > widest) widest = len;
    }
    if (widest < 3) Error("ReadMazeMap: %s contains no squares", filename);
    nRows = nLines / 2;
    nCols = (widest - 1) / 2;
    if (nCols > MaxCols) Error("ReadMazeMap: maze is too wide");
    for (y = 0; y < nRows; y++) {
        for (x = 0; x < nCols; x++) {
            marks[y][x] = FALSE;
        }
    }
    startDefined = FALSE;
    for (i = 0; i < nLines; i++) {
        y = nRows - i / 2;           /* y of the wall line; squares are y - 1 */
        if (i % 2 == 0) {
            ParseWallLine(lines[i], y);
        } else {
            ParseSquareLine(lines[i], y - 1);
        }
        FreeBlock(lines[i]);
    }
    if (!startDefined) Error("ReadMazeMap: %s has no start square", filename);
}

pointT GetStartPosition(void)
{
    if (!startDefined) Error("GetStartPosition: no maze has been read");
    return (startPosition);
}

bool OutsideMaze(pointT pt)
{
    return (pt.x < 0 || pt.x >= nCols || pt.y < 0 || pt.y >= nRows);
}

bool WallExists(pointT pt, directionT dir)
{
    CheckInside(pt, "WallExists");
    switch (dir) {
      case North: return (hWalls[pt.y + 1][pt.x]);
      case East:  return (vWalls[pt.y][pt.x + 1]);
      case South: return (hWalls[pt.y][pt.x]);
      case West:  return (vWalls[pt.y][pt.x]);
    }
    Error("WallExists: illegal direction");
    return (TRUE);
}

void MarkSquare(pointT pt)
{
    CheckInside(pt, "MarkSquare");
    marks[pt.y][pt.x] = TRUE;
}

void UnmarkSquare(pointT pt)
{
    CheckInside(pt, "UnmarkSquare");
    marks[pt.y][pt.x] = FALSE;
}

bool IsMarked(pointT pt)
{
    CheckInside(pt, "IsMarked");
    return (marks[pt.y][pt.x]);
}

/* Private functions */

/*
 * Function: ReadAllLines
 * Usage: nLines = ReadAllLines(filename, lines);
 * ----------------------------------------------
 * Reads the lines of the file into the array, which must have
 * room for 2 * MaxRows + 1 lines, and returns how many there are.
 * Empty lines at the end of the file are dropped.
 */

static int ReadAllLines(string filename, string lines[])
{
    FILE *infile;
    string line;
    int n, len;

    infile = fopen(filename, "r");
    if (infile == NULL) Error("ReadMazeMap: can't open %s", filename);
    n = 0;
    while ((line = ReadLine(infile)) != NULL) {
        if (n == 2 * MaxRows + 1) Error("ReadMazeMap: maze is too tall");
        len = strlen(line);
        while (len > 0 && (line[len - 1] == '\r' || line[len - 1] == ' ')) {
            line[--len] = '\0';
        }
        lines[n++] = line;
    }
    fclose(infile);
    while (n > 0 && lines[n - 1][0] == '\0') {
        FreeBlock(lines[--n]);
    }
    return (n);
}

/*
 * Function: CharAt
 * Usage: ch = CharAt(line, i);
 * ----------------------------
 * Returns character i of the line, or a space if the line is
 * shorter than that, so that trailing spaces can be omitted.
 */

static char CharAt(string line, int i)
{
    return ((i < (int) strlen(line)) ? line[i] : ' ');
}

/*
 * Function: ParseWallLine
 * Usage: ParseWallLine(line, y);
 * ------------------------------
 * Stores the horizontal walls found in one "+-+-+" line of the
 * map.  They are the south sides of the squares in row y.
 */

static void ParseWallLine(string line, int y)
{
    int x;
    char ch;

    for (x = 0; x < nCols; x++) {
        ch = CharAt(line, 2 * x + 1);
        if (ch != '-' && ch != ' ') {
            Error("ReadMazeMap: illegal character '%c' in a wall line", ch);
        }
        hWalls[y][x] = (ch == '-');
    }
}

/*
 * Function: ParseSquareLine
 * Usage: ParseSquareLine(line, y);
 * --------------------------------
 * Stores the vertical walls found in one "| | |" line of the map,
 * which shows the squares of row y, and records the start square
 * if it is on this line.
 */

static void ParseSquareLine(string line, int y)
{
    int x;
    char ch;

    for (x = 0; x <= nCols; x++) {
        ch = CharAt(line, 2 * x);
        if (ch != '|' && ch != ' ') {
            Error("ReadMazeMap: illegal character '%c' in place of a wall",
                  ch);
        }
        vWalls[y][x] = (ch == '|');
    }
    for (x = 0; x < nCols; x++) {
        ch = CharAt(line, 2 * x + 1);
        if (ch == 'S') {
            if (startDefined) Error("ReadMazeMap: two start squares");
            startPosition.x = x;
            startPosition.y = y;
            startDefined = TRUE;
        } else if (ch != ' ') {
            Error("ReadMazeMap: illegal character '%c' in a square", ch);
        }
    }
}

/*
 * Function: CheckInside
 * Usage: CheckInside(pt, "Caller");
 * ---------------------------------
 * Reports an error on behalf of the caller if pt is not a square
 * of the maze.
 */

static void CheckInside(pointT pt, string caller)
{
    if (OutsideMaze(pt)) {
        Error("%s: (%d, %d) is outside the maze", caller, pt.x, pt.y);
    }
}
