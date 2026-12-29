/*
 * File: ex13.c
 * ------------
 * Chapter 6, exercise 13.  This program plays tic-tac-toe with
 * the minimax algorithm, but looks only four moves ahead
 * (MaxDepth is 4) instead of analyzing the game to the end.  To
 * make up for the shallow search, the function
 * EvaluateStaticPosition does more than recognize a finished
 * game: it also recognizes the positions that are won or lost by
 * force within the next two moves, and rates the other positions
 * by the lines that each player can still complete.  With this
 * evaluation the program never loses, whoever moves first; see
 * the comment of EvaluateStaticPosition for the reasoning and the
 * README for how this was checked.
 *
 * The program has the structure of the tic-tac-toe program of the
 * book (Figure 6-6): the type and function names, the layout of
 * the board and the general minimax code (main, FindBestMove and
 * EvaluatePosition) follow that figure.
 */

#include <stdio.h>
#include "genlib.h"
#include "simpio.h"

/*
 * Constants: WinningPosition, NeutralPosition, LosingPosition
 * -----------------------------------------------------------
 * Ratings of a position from the point of view of the player who
 * is about to move.  The minimax code relies on LosingPosition
 * being the negative of WinningPosition.
 */

#define WinningPosition  1000
#define NeutralPosition  0
#define LosingPosition   (-WinningPosition)

/*
 * Constants: ForcedWin, ForcedLoss
 * --------------------------------
 * Ratings given by EvaluateStaticPosition to an unfinished game
 * that the player to move is certain to win, or to lose, in the
 * next two moves.  They lie just inside the range of the ratings
 * so that a win already on the board is still preferred.
 */

#define ForcedWin   (WinningPosition - 1)
#define ForcedLoss  (-ForcedWin)

/*
 * Type: playerT
 * -------------
 * The two players of the game.
 */

typedef enum { Human, Computer } playerT;

/*
 * Type: moveT
 * -----------
 * A move is the number of the square, from 1 to 9, in which the
 * player puts a mark.
 */

typedef int moveT;

/*
 * Type: stateT
 * ------------
 * The state of the game: the contents of the nine squares ('X',
 * 'O' or a space), the player to move and the number of moves
 * made so far.  The squares are numbered
 *
 *        1 | 2 | 3
 *       ---+---+---
 *        4 | 5 | 6
 *       ---+---+---
 *        7 | 8 | 9
 *
 * and element 0 of the board array is not used.
 */

typedef struct {
    char board[(3 * 3) + 1];
    playerT whoseTurn;
    int turnsTaken;
} *stateT;

/*
 * Constant: MaxMoves
 * ------------------
 * Upper bound on the number of legal moves in any position.
 */

#define MaxMoves 9

/*
 * Constant: MaxDepth
 * ------------------
 * Number of moves that the recursive search looks ahead before
 * it falls back on EvaluateStaticPosition.  This exercise asks
 * for the value 4.
 */

#define MaxDepth 4

/*
 * Constant: FirstPlayer
 * ---------------------
 * The player who makes the first move, Human or Computer.  The
 * definition can be replaced from the command line of the
 * compiler (for example -DFirstPlayer=Human).
 */

#ifndef FirstPlayer
#define FirstPlayer Computer
#endif

/*
 * Private variable: winningLines
 * ------------------------------
 * The eight lines of three squares that win the game: three rows,
 * three columns and two diagonals.
 */

static int winningLines[][3] = {
    { 1, 2, 3 }, { 4, 5, 6 }, { 7, 8, 9 },
    { 1, 4, 7 }, { 2, 5, 8 }, { 3, 6, 9 },
    { 1, 5, 9 }, { 3, 5, 7 }
};
static int nWinningLines = sizeof winningLines / sizeof winningLines[0];

/* Private function prototypes */

static moveT FindBestMove(stateT state, int depth, int *pRating);
static int EvaluatePosition(stateT state, int depth);
static stateT NewGame(void);
static void DisplayGame(stateT state);
static void DisplayMove(moveT move);
static void GiveInstructions(void);
static char PlayerMark(playerT player);
static moveT GetUserMove(stateT state);
static bool MoveIsLegal(moveT move, stateT state);
static moveT ChooseComputerMove(stateT state);
static int GenerateMoveList(stateT state, moveT moveArray[]);
static void MakeMove(stateT state, moveT move);
static void RetractMove(stateT state, moveT move);
static void AnnounceResult(stateT state);
static bool GameIsOver(stateT state);
static int EvaluateStaticPosition(stateT state);
static int CountThreats(stateT state, playerT player);
static int CountOpenLines(stateT state, playerT player);
static bool CheckForWin(stateT state, playerT player);
static playerT WhoseTurn(stateT state);
static playerT Opponent(playerT player);

/*
 * Main program
 * ------------
 * The general main program for two-player games: the players
 * move in turn until the game is over.  Nothing here depends on
 * the game being tic-tac-toe.
 */

int main(void)
{
    stateT state;
    moveT move;

    GiveInstructions();
    state = NewGame();
    while (!GameIsOver(state)) {
        DisplayGame(state);
        switch (WhoseTurn(state)) {
          case Human:
            move = GetUserMove(state);
            break;
          case Computer:
            move = ChooseComputerMove(state);
            DisplayMove(move);
            break;
        }
        MakeMove(state, move);
    }
    AnnounceResult(state);
    return (0);
}

/*
 * Function: FindBestMove
 * Usage: move = FindBestMove(state, depth, pRating);
 * --------------------------------------------------
 * General minimax search.  The function tries every legal move of
 * the player to move, rates the position each one leaves to the
 * opponent, and returns the move that leaves the opponent the
 * position with the lowest rating.  The rating of that move for
 * the player who makes it, which is the negative of the
 * opponent's rating, is stored in *pRating.  The search stops as
 * soon as a move is found that leaves the opponent in a lost
 * position, because no move can do better.  The depth argument
 * counts how many moves ahead of the real position the search is.
 */

static moveT FindBestMove(stateT state, int depth, int *pRating)
{
    moveT moveArray[MaxMoves], move, bestMove;
    int i, nMoves, rating, minRating;

    nMoves = GenerateMoveList(state, moveArray);
    if (nMoves == 0) Error("No moves available");
    minRating = WinningPosition + 1;
    for (i = 0; i < nMoves && minRating != LosingPosition; i++) {
        move = moveArray[i];
        MakeMove(state, move);
        rating = EvaluatePosition(state, depth + 1);
        if (rating < minRating) {
            bestMove = move;
            minRating = rating;
        }
        RetractMove(state, move);
    }
    *pRating = -minRating;
    return (bestMove);
}

/*
 * Function: EvaluatePosition
 * Usage: rating = EvaluatePosition(state, depth);
 * -----------------------------------------------
 * Rates a position for the player who is about to move in it.  A
 * finished game, or a position at the depth limit, is rated
 * without looking ahead; any other position is worth what its
 * best move is worth.
 */

static int EvaluatePosition(stateT state, int depth)
{
    int rating;

    if (GameIsOver(state) || depth >= MaxDepth) {
        return (EvaluateStaticPosition(state));
    }
    (void) FindBestMove(state, depth, &rating);
    return (rating);
}

/* Game-specific functions */

/*
 * Function: NewGame
 * Usage: state = NewGame();
 * -------------------------
 * Allocates a state and sets it to an empty board.
 */

static stateT NewGame(void)
{
    stateT state;
    int i;

    state = New(stateT);
    for (i = 1; i <= 9; i++) {
        state->board[i] = ' ';
    }
    state->whoseTurn = FirstPlayer;
    state->turnsTaken = 0;
    return (state);
}

/*
 * Function: DisplayGame
 * Usage: DisplayGame(state);
 * --------------------------
 * Draws the board.
 */

static void DisplayGame(stateT state)
{
    int row, col;

    if (GameIsOver(state)) {
        printf("\nThe final position looks like this:\n\n");
    } else {
        printf("\nThe game now looks like this:\n\n");
    }
    for (row = 0; row < 3; row++) {
        if (row != 0) printf("---+---+---\n");
        for (col = 0; col < 3; col++) {
            if (col != 0) printf("|");
            printf(" %c ", state->board[row * 3 + col + 1]);
        }
        printf("\n");
    }
    printf("\n");
}

/*
 * Function: DisplayMove
 * Usage: DisplayMove(move);
 * -------------------------
 * Announces the move chosen by the computer.
 */

static void DisplayMove(moveT move)
{
    printf("I'll move to square %d.\n", move);
}

/*
 * Function: GiveInstructions
 * Usage: GiveInstructions();
 * --------------------------
 * Explains the game and the numbering of the squares.
 */

static void GiveInstructions(void)
{
    printf("Welcome to tic-tac-toe.  The object of the game\n");
    printf("is to line up three symbols in a row, vertically,\n");
    printf("horizontally, or diagonally.  You'll be %c and\n",
           PlayerMark(Human));
    printf("I'll be %c.  The squares are numbered like this:\n\n",
           PlayerMark(Computer));
    printf(" 1 | 2 | 3\n---+---+---\n 4 | 5 | 6\n---+---+---\n 7 | 8 | 9\n");
}

/*
 * Function: PlayerMark
 * Usage: mark = PlayerMark(player);
 * ---------------------------------
 * Returns the mark of the given player: X for the player who
 * moves first and O for the other.
 */

static char PlayerMark(playerT player)
{
    return ((player == FirstPlayer) ? 'X' : 'O');
}

/*
 * Function: GetUserMove
 * Usage: move = GetUserMove(state);
 * ---------------------------------
 * Reads the user's move, asking again until the move is legal.
 */

static moveT GetUserMove(stateT state)
{
    moveT move;

    printf("Your move.\n");
    while (TRUE) {
        printf("What square? ");
        move = GetInteger();
        if (MoveIsLegal(move, state)) break;
        printf("That move is illegal.  Try again.\n");
    }
    return (move);
}

/*
 * Function: MoveIsLegal
 * Usage: if (MoveIsLegal(move, state)) . . .
 * ------------------------------------------
 * Returns TRUE if the move names an empty square.
 */

static bool MoveIsLegal(moveT move, stateT state)
{
    return (move >= 1 && move <= 9 && state->board[move] == ' ');
}

/*
 * Function: ChooseComputerMove
 * Usage: move = ChooseComputerMove(state);
 * ----------------------------------------
 * Chooses the computer's move by calling FindBestMove; the rating
 * of the move is not needed.
 */

static moveT ChooseComputerMove(stateT state)
{
    int rating;

    printf("My move.\n");
    return (FindBestMove(state, 0, &rating));
}

/*
 * Function: GenerateMoveList
 * Usage: n = GenerateMoveList(state, moveArray);
 * ----------------------------------------------
 * Stores the legal moves of the given state, which are the empty
 * squares, in moveArray and returns how many there are.
 */

static int GenerateMoveList(stateT state, moveT moveArray[])
{
    int i, nMoves;

    nMoves = 0;
    for (i = 1; i <= 9; i++) {
        if (state->board[i] == ' ') moveArray[nMoves++] = (moveT) i;
    }
    return (nMoves);
}

/*
 * Function: MakeMove
 * Usage: MakeMove(state, move);
 * -----------------------------
 * Puts the mark of the player to move in the chosen square and
 * passes the turn.
 */

static void MakeMove(stateT state, moveT move)
{
    state->board[move] = PlayerMark(state->whoseTurn);
    state->whoseTurn = Opponent(state->whoseTurn);
    state->turnsTaken++;
}

/*
 * Function: RetractMove
 * Usage: RetractMove(state, move);
 * --------------------------------
 * Undoes the effect of MakeMove for the same move.
 */

static void RetractMove(stateT state, moveT move)
{
    state->board[move] = ' ';
    state->whoseTurn = Opponent(state->whoseTurn);
    state->turnsTaken--;
}

/*
 * Function: AnnounceResult
 * Usage: AnnounceResult(state);
 * -----------------------------
 * Shows the final position and the result of the game.
 */

static void AnnounceResult(stateT state)
{
    DisplayGame(state);
    if (CheckForWin(state, Human)) {
        printf("You win\n");
    } else if (CheckForWin(state, Computer)) {
        printf("I win\n");
    } else {
        printf("Cat's game\n");
    }
}

/*
 * Function: GameIsOver
 * Usage: if (GameIsOver(state)) . . .
 * -----------------------------------
 * The game ends when the board is full or a player has completed
 * a line.
 */

static bool GameIsOver(stateT state)
{
    return (state->turnsTaken == 9
            || CheckForWin(state, state->whoseTurn)
            || CheckForWin(state, Opponent(state->whoseTurn)));
}

/*
 * Function: EvaluateStaticPosition
 * Usage: rating = EvaluateStaticPosition(state);
 * ----------------------------------------------
 * Rates a position for the player to move without trying any
 * moves.  This is the function the exercise asks to rewrite.  It
 * distinguishes the following cases, in this order:
 *
 * 1. A player has three in a row, or the board is full: the game
 *    is over and the rating is WinningPosition, LosingPosition or
 *    NeutralPosition as in the original program.
 *
 * 2. The player to move has a "threat", that is a line with two
 *    of his or her marks and an empty square.  Playing in that
 *    square wins at once, so the position is rated ForcedWin.
 *
 * 3. The opponent has threats on two or more different squares.
 *    The player to move has no winning move (case 2) and can
 *    block only one square, so the opponent wins at the next
 *    turn: the position is rated ForcedLoss.
 *
 * 4. Otherwise the outcome is not known, and the rating is the
 *    number of lines still open to the player to move (lines with
 *    no mark of the opponent and at least one mark of the player)
 *    minus the number of lines still open to the opponent.  The
 *    value is always between -8 and 8, far from the ratings of
 *    the decided positions.
 *
 * Cases 2 and 3 amount to two more moves of exact lookahead on
 * top of the four of the search.  That is enough because a win
 * at tic-tac-toe has to pass through a double threat, and the
 * evaluation recognizes a double threat as soon as it is on the
 * board: the search therefore sees, four moves in advance, every
 * move that would let the opponent set one up, and avoids it.
 */

static int EvaluateStaticPosition(stateT state)
{
    playerT player, opponent;

    player = state->whoseTurn;
    opponent = Opponent(player);
    if (CheckForWin(state, player)) return (WinningPosition);
    if (CheckForWin(state, opponent)) return (LosingPosition);
    if (state->turnsTaken == 9) return (NeutralPosition);
    if (CountThreats(state, player) >= 1) return (ForcedWin);
    if (CountThreats(state, opponent) >= 2) return (ForcedLoss);
    return (CountOpenLines(state, player) - CountOpenLines(state, opponent));
}

/*
 * Function: CountThreats
 * Usage: n = CountThreats(state, player);
 * ---------------------------------------
 * Returns the number of different empty squares in which the
 * given player would complete a line.  Two lines that need the
 * same square count once, because one move blocks both.
 */

static int CountThreats(stateT state, playerT player)
{
    bool wins[(3 * 3) + 1];
    int i, j, square, nMarks, empty, nThreats;
    char mark;

    mark = PlayerMark(player);
    for (square = 1; square <= 9; square++) {
        wins[square] = FALSE;
    }
    for (i = 0; i < nWinningLines; i++) {
        nMarks = 0;
        empty = 0;
        for (j = 0; j < 3; j++) {
            square = winningLines[i][j];
            if (state->board[square] == mark) {
                nMarks++;
            } else if (state->board[square] == ' ') {
                empty = square;
            }
        }
        if (nMarks == 2 && empty != 0) wins[empty] = TRUE;
    }
    nThreats = 0;
    for (square = 1; square <= 9; square++) {
        if (wins[square]) nThreats++;
    }
    return (nThreats);
}

/*
 * Function: CountOpenLines
 * Usage: n = CountOpenLines(state, player);
 * -----------------------------------------
 * Returns the number of lines that contain at least one mark of
 * the given player and no mark of the other player, which are the
 * lines the player may still hope to complete.
 */

static int CountOpenLines(stateT state, playerT player)
{
    int i, j, nMine, nOther, nLines;
    char mark, ch;

    mark = PlayerMark(player);
    nLines = 0;
    for (i = 0; i < nWinningLines; i++) {
        nMine = nOther = 0;
        for (j = 0; j < 3; j++) {
            ch = state->board[winningLines[i][j]];
            if (ch == mark) {
                nMine++;
            } else if (ch != ' ') {
                nOther++;
            }
        }
        if (nMine > 0 && nOther == 0) nLines++;
    }
    return (nLines);
}

/*
 * Function: CheckForWin
 * Usage: if (CheckForWin(state, player)) . . .
 * --------------------------------------------
 * Returns TRUE if the given player has completed a line.  No one
 * can do so before the fifth move of the game, which saves most
 * of the work early on.
 */

static bool CheckForWin(stateT state, playerT player)
{
    int i;
    char mark;

    if (state->turnsTaken < 5) return (FALSE);
    mark = PlayerMark(player);
    for (i = 0; i < nWinningLines; i++) {
        if (mark == state->board[winningLines[i][0]]
            && mark == state->board[winningLines[i][1]]
            && mark == state->board[winningLines[i][2]]) {
            return (TRUE);
        }
    }
    return (FALSE);
}

/*
 * Function: WhoseTurn
 * Usage: player = WhoseTurn(state);
 * ---------------------------------
 * Returns the player who moves next.
 */

static playerT WhoseTurn(stateT state)
{
    return (state->whoseTurn);
}

/*
 * Function: Opponent
 * Usage: opp = Opponent(player);
 * ------------------------------
 * Returns the other player.
 */

static playerT Opponent(playerT player)
{
    return ((player == Human) ? Computer : Human);
}
