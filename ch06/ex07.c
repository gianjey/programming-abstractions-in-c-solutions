/*
 * File: ex07.c
 * ------------
 * Chapter 6, exercise 7.  This program uses recursive
 * backtracking to find a knight's tour: a sequence of knight
 * moves that visits every square of the chessboard exactly once.
 * The user chooses the starting square and the program prints the
 * board with the order in which the squares are visited.
 *
 * The search is the usual one: number the current square, try the
 * possible moves one after the other, and erase the number if
 * none of them leads to a complete tour.  Trying the moves in a
 * fixed order can take an enormous amount of time on an 8 x 8
 * board, so the candidate squares are tried starting from the one
 * that has the fewest onward moves (Warnsdorff's rule).  This
 * only changes the order of the choices, not the algorithm: if a
 * choice fails the program still backtracks and tries the others.
 */

#include <stdio.h>
#include "genlib.h"
#include "simpio.h"

/*
 * Constants
 * ---------
 * BoardSize -- Number of rows and of columns of the board
 * NMoves    -- Number of different moves a knight can make
 */

#define BoardSize 8
#define NMoves    8

/*
 * Private variables
 * -----------------
 * board[row][col] holds the position of the square in the tour
 * (1 for the first square) or 0 if the square has not been
 * visited.  Row 0 is the bottom row of the board.  The arrays
 * rowDelta and colDelta list the eight knight moves.
 */

static int board[BoardSize][BoardSize];
static int rowDelta[NMoves] = { 2, 1, -1, -2, -2, -1, 1, 2 };
static int colDelta[NMoves] = { 1, 2, 2, 1, -1, -2, -2, -1 };

/* Private function prototypes */

static bool FindTour(int row, int col, int seq);
static bool IsFree(int row, int col);
static int CountExits(int row, int col);
static void DisplayBoard(void);

/* Main program */

int main(void)
{
    int row, col;

    printf("This program finds a knight's tour on a %d x %d board.\n",
           BoardSize, BoardSize);
    printf("Rows and columns are numbered from 1; row 1 is the bottom.\n");
    while (TRUE) {
        printf("Starting row: ");
        row = GetInteger();
        printf("Starting column: ");
        col = GetInteger();
        if (row >= 1 && row <= BoardSize && col >= 1 && col <= BoardSize) {
            break;
        }
        printf("Both numbers must be between 1 and %d.\n", BoardSize);
    }
    if (FindTour(row - 1, col - 1, 1)) {
        DisplayBoard();
    } else {
        printf("There is no knight's tour from that square.\n");
    }
    return (0);
}

/*
 * Function: FindTour
 * Usage: if (FindTour(row, col, seq)) . . .
 * -----------------------------------------
 * Tries to complete a tour in which the square (row, col), which
 * must be free, is visited as number seq.  The function returns
 * TRUE if it succeeds, leaving the tour in the board; otherwise
 * it returns FALSE and leaves the board as it found it.
 *
 * The candidate moves are sorted so that the squares with the
 * fewest exits come first, and are then tried in that order.
 */

static bool FindTour(int row, int col, int seq)
{
    int candidate[NMoves], exits[NMoves];
    int i, j, n, r, c, tmp;

    board[row][col] = seq;
    if (seq == BoardSize * BoardSize) return (TRUE);
    n = 0;
    for (i = 0; i < NMoves; i++) {
        r = row + rowDelta[i];
        c = col + colDelta[i];
        if (IsFree(r, c)) {
            candidate[n] = i;
            exits[n] = CountExits(r, c);
            n++;
        }
    }
    for (i = 1; i < n; i++) {
        for (j = i; j > 0 && exits[j] < exits[j - 1]; j--) {
            tmp = exits[j]; exits[j] = exits[j - 1]; exits[j - 1] = tmp;
            tmp = candidate[j];
            candidate[j] = candidate[j - 1];
            candidate[j - 1] = tmp;
        }
    }
    for (i = 0; i < n; i++) {
        r = row + rowDelta[candidate[i]];
        c = col + colDelta[candidate[i]];
        if (FindTour(r, c, seq + 1)) return (TRUE);
    }
    board[row][col] = 0;
    return (FALSE);
}

/*
 * Function: IsFree
 * Usage: if (IsFree(row, col)) . . .
 * ----------------------------------
 * Returns TRUE if (row, col) is a square of the board that has
 * not been visited.
 */

static bool IsFree(int row, int col)
{
    return (row >= 0 && row < BoardSize && col >= 0 && col < BoardSize
            && board[row][col] == 0);
}

/*
 * Function: CountExits
 * Usage: n = CountExits(row, col);
 * --------------------------------
 * Returns the number of free squares a knight can move to from
 * the square (row, col).
 */

static int CountExits(int row, int col)
{
    int i, n;

    n = 0;
    for (i = 0; i < NMoves; i++) {
        if (IsFree(row + rowDelta[i], col + colDelta[i])) n++;
    }
    return (n);
}

/*
 * Function: DisplayBoard
 * Usage: DisplayBoard();
 * ----------------------
 * Prints the board with the top row first, as in a chess diagram.
 */

static void DisplayBoard(void)
{
    int row, col;

    printf("\n");
    for (row = BoardSize - 1; row >= 0; row--) {
        for (col = 0; col < BoardSize; col++) {
            printf(" %3d", board[row][col]);
        }
        printf("\n");
    }
}
