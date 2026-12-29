/*
 * File: ex09.c
 * ------------
 * Chapter 2, programming exercise 9.
 * Stores a checkerboard in a two-dimensional array of characters.
 * InitCheckerboard sets up the starting position of a game and
 * DisplayCheckerboard shows the board on the screen.
 *
 * Row 0 is the top row of the display.  The characters used are:
 *   'b'  black checker        'r'  red checker
 *   '-'  empty dark square    ' '  light square (always empty)
 */

#include <stdio.h>
#include "genlib.h"

/* Constants */

#define BoardSize   8
#define RowsPerSide 3

#define BlackChecker 'b'
#define RedChecker   'r'
#define EmptyDark    '-'
#define EmptyLight   ' '

/* Private function prototypes */

static void InitCheckerboard(char board[BoardSize][BoardSize]);
static void DisplayCheckerboard(char board[BoardSize][BoardSize]);
static bool IsDarkSquare(int row, int col);

/* Main program */

int main(void)
{
    char board[BoardSize][BoardSize];

    InitCheckerboard(board);
    DisplayCheckerboard(board);
    return 0;
}

/*
 * Function: InitCheckerboard
 * Usage: InitCheckerboard(board);
 * -------------------------------
 * Sets the board to the starting position: black checkers on the
 * dark squares of the top three rows, red checkers on the dark
 * squares of the bottom three rows, and nothing in the two rows in
 * the middle.
 */

static void InitCheckerboard(char board[BoardSize][BoardSize])
{
    int row, col;

    for (row = 0; row < BoardSize; row++) {
        for (col = 0; col < BoardSize; col++) {
            if (!IsDarkSquare(row, col)) {
                board[row][col] = EmptyLight;
            } else if (row < RowsPerSide) {
                board[row][col] = BlackChecker;
            } else if (row >= BoardSize - RowsPerSide) {
                board[row][col] = RedChecker;
            } else {
                board[row][col] = EmptyDark;
            }
        }
    }
}

/*
 * Function: DisplayCheckerboard
 * Usage: DisplayCheckerboard(board);
 * ----------------------------------
 * Displays the board, one line per row, with a blank between two
 * neighboring squares.
 */

static void DisplayCheckerboard(char board[BoardSize][BoardSize])
{
    int row, col;

    for (row = 0; row < BoardSize; row++) {
        for (col = 0; col < BoardSize; col++) {
            if (col > 0) printf(" ");
            printf("%c", board[row][col]);
        }
        printf("\n");
    }
}

/*
 * Function: IsDarkSquare
 * Usage: if (IsDarkSquare(row, col)) . . .
 * ----------------------------------------
 * Returns TRUE if the square is a dark one.  The colors alternate,
 * and the square in the lower left corner (row 7, column 0) is
 * dark, so the dark squares are those for which row + col is odd.
 */

static bool IsDarkSquare(int row, int col)
{
    return ((row + col) % 2 == 1);
}
