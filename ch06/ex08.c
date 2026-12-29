/*
 * File: ex08.c
 * ------------
 * Chapter 6, exercise 8.  This program solves the N queens
 * problem by recursive backtracking: it tries to place N queens
 * on an N x N chessboard so that no queen can move to the square
 * of another one, that is, so that no two queens share a row, a
 * column or a diagonal.  It displays a solution if there is one
 * and says so if there is none.
 */

#include <stdio.h>
#include "genlib.h"
#include "simpio.h"

/*
 * Constant: MaxQueens
 * -------------------
 * Largest board the program accepts.  Plain backtracking becomes
 * slow well before the arrays become large.
 */

#define MaxQueens 25

/*
 * Private variable
 * ----------------
 * Any solution has exactly one queen in each column, so it is
 * enough to record the row of the queen placed in each column.
 */

static int queenRow[MaxQueens];

/* Private function prototypes */

static bool PlaceQueens(int col, int n);
static bool IsSafe(int row, int col);
static void DisplayBoard(int n);

/* Main program */

int main(void)
{
    int n;

    printf("This program solves the N queens problem.\n");
    while (TRUE) {
        printf("Enter N: ");
        n = GetInteger();
        if (n >= 1 && n <= MaxQueens) break;
        printf("N must be between 1 and %d.\n", MaxQueens);
    }
    if (PlaceQueens(0, n)) {
        DisplayBoard(n);
    } else {
        printf("No solutions exist for N = %d.\n", n);
    }
    return (0);
}

/*
 * Function: PlaceQueens
 * Usage: if (PlaceQueens(col, n)) . . .
 * -------------------------------------
 * Assuming that columns 0 to col - 1 already hold a queen each
 * and that those queens do not attack one another, this function
 * tries to place queens in columns col to n - 1.  It returns TRUE
 * if it can, leaving the complete solution in queenRow.  When all
 * the columns are full there is nothing left to do, which is the
 * simple case.  Otherwise each safe row of the current column is
 * tried in turn; a later assignment to queenRow[col] is all it
 * takes to retract a choice.
 */

static bool PlaceQueens(int col, int n)
{
    int row;

    if (col == n) return (TRUE);
    for (row = 0; row < n; row++) {
        if (IsSafe(row, col)) {
            queenRow[col] = row;
            if (PlaceQueens(col + 1, n)) return (TRUE);
        }
    }
    return (FALSE);
}

/*
 * Function: IsSafe
 * Usage: if (IsSafe(row, col)) . . .
 * ----------------------------------
 * Returns TRUE if a queen on (row, col) is not attacked by any of
 * the queens in the columns to its left.
 */

static bool IsSafe(int row, int col)
{
    int c, distance;

    for (c = 0; c < col; c++) {
        distance = col - c;
        if (queenRow[c] == row
            || queenRow[c] == row + distance
            || queenRow[c] == row - distance) {
            return (FALSE);
        }
    }
    return (TRUE);
}

/*
 * Function: DisplayBoard
 * Usage: DisplayBoard(n);
 * -----------------------
 * Prints the n x n board, 'Q' for a queen and '.' for an empty
 * square.
 */

static void DisplayBoard(int n)
{
    int row, col;

    for (row = n - 1; row >= 0; row--) {
        for (col = 0; col < n; col++) {
            printf(" %c", (queenRow[col] == row) ? 'Q' : '.');
        }
        printf("\n");
    }
}
