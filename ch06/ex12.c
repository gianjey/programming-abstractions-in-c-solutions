/*
 * File: ex12.c
 * ------------
 * Chapter 6, exercise 12.  This program plays a perfect game of
 * nim with three rows of coins, using the minimax algorithm.  The
 * rows start with 3, 4 and 5 coins.  On each turn a player takes
 * any number of coins, at least one, all from the same row.  The
 * player who takes the last coin loses.
 *
 * The program has the general structure of Figure 6-6 in the
 * book: the main program and the functions FindBestMove and
 * EvaluatePosition are the general minimax code (same roles and
 * prototypes as in that figure, code written for these solutions;
 * they are the same as in ex10.c), while the types stateT and
 * moveT and the game-specific functions describe three-row nim.
 * The starting configuration is given by the array initialCoins
 * and can be changed there; the number of rows is the constant
 * NRows.
 *
 * The search examines every line of play to the end of the game
 * without remembering the positions it has already analyzed, so
 * its running time grows very quickly with the number of coins.
 * The standard 3-4-5 game is answered at once; a few more coins
 * per row are still practical, many more are not.
 */

#include <stdio.h>
#include "genlib.h"
#include "simpio.h"

/*
 * Constants: NRows, MaxRowCoins
 * -----------------------------
 * The number of rows and the largest number of coins that a row
 * may contain at the start of the game.
 */

#define NRows       3
#define MaxRowCoins 10

/*
 * Private variable: initialCoins
 * ------------------------------
 * The number of coins in each row at the start of the game.
 */

static int initialCoins[NRows] = { 3, 4, 5 };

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
 * Type: playerT
 * -------------
 * The two players of the game.
 */

typedef enum { Human, Computer } playerT;

/*
 * Type: moveT
 * -----------
 * A move names a row and the number of coins taken from it.
 */

typedef struct {
    int row;
    int nTaken;
} moveT;

/*
 * Type: stateT
 * ------------
 * The state of the game is the number of coins left in each row
 * and the player who moves next.
 */

typedef struct {
    int coins[NRows];
    playerT whoseTurn;
} *stateT;

/*
 * Constant: MaxMoves
 * ------------------
 * Upper bound on the number of legal moves in any position: from
 * a row of n coins one can take 1, 2, ... or n coins.
 */

#define MaxMoves (NRows * MaxRowCoins)

/*
 * Constant: MaxDepth
 * ------------------
 * Limit on the depth of the recursive search.  The value is so
 * large that every line of play is followed to the end.
 */

#define MaxDepth 10000

/*
 * Constant: FirstPlayer
 * ---------------------
 * The player who makes the first move, Human or Computer.
 */

#define FirstPlayer Human

/* Private function prototypes */

static moveT FindBestMove(stateT state, int depth, int *pRating);
static moveT NextMove(stateT state);
static int EvaluatePosition(stateT state, int depth);
static stateT NewGame(void);
static void DisplayGame(stateT state);
static void DisplayMove(moveT move);
static void GiveInstructions(void);
static moveT GetUserMove(stateT state);
static bool MoveIsLegal(moveT move, stateT state);
static moveT ChooseComputerMove(stateT state);
static int GenerateMoveList(stateT state, moveT moveArray[]);
static void MakeMove(stateT state, moveT move);
static void RetractMove(stateT state, moveT move);
static void AnnounceResult(stateT state);
static bool GameIsOver(stateT state);
static int EvaluateStaticPosition(stateT state);
static playerT WhoseTurn(stateT state);
static playerT OtherPlayer(playerT player);
static int CoinsLeft(stateT state);

/*
 * Main program
 * ------------
 * Game-independent driver: it shows the position and applies the
 * move of whoever is to play until the game reports that it has
 * ended.  Nothing here knows that the game is nim.
 */

int main(void)
{
    stateT state;

    GiveInstructions();
    for (state = NewGame(); !GameIsOver(state); ) {
        DisplayGame(state);
        MakeMove(state, NextMove(state));
    }
    AnnounceResult(state);
    return (0);
}

/*
 * Function: NextMove
 * Usage: move = NextMove(state);
 * ------------------------------
 * Obtains the move of the player whose turn it is: the user is
 * asked for one, the computer works its own out and announces it.
 */

static moveT NextMove(stateT state)
{
    moveT move;

    if (WhoseTurn(state) == Human) return (GetUserMove(state));
    move = ChooseComputerMove(state);
    DisplayMove(move);
    return (move);
}

/*
 * Function: FindBestMove
 * Usage: move = FindBestMove(state, depth, pRating);
 * --------------------------------------------------
 * Minimax search, independent of the game.  Each legal move is
 * tried on the state, the position it hands to the opponent is
 * rated from the opponent's side, and the move is taken back.
 * The answer is the first move in the list whose reply rating is
 * the lowest; *pRating receives that rating with the sign
 * changed, which is what the move is worth to the player making
 * it.  Nothing can beat a move that leaves the opponent lost, so
 * the loop ends there.  depth is the distance, in moves, from the
 * position actually on the table.
 */

static moveT FindBestMove(stateT state, int depth, int *pRating)
{
    moveT candidates[MaxMoves];
    int count, k, chosen, reply, lowestReply;

    count = GenerateMoveList(state, candidates);
    if (count == 0) Error("FindBestMove: the player to move has no move");
    chosen = -1;
    lowestReply = 0;
    for (k = 0; k < count; k++) {
        MakeMove(state, candidates[k]);
        reply = EvaluatePosition(state, depth + 1);
        RetractMove(state, candidates[k]);
        if (chosen < 0 || reply < lowestReply) {
            chosen = k;
            lowestReply = reply;
        }
        if (lowestReply <= LosingPosition) break;
    }
    *pRating = -lowestReply;
    return (candidates[chosen]);
}

/*
 * Function: EvaluatePosition
 * Usage: rating = EvaluatePosition(state, depth);
 * -----------------------------------------------
 * Rates a position for the player about to move in it.  While
 * the game is still open and the depth limit has not been
 * reached, the position is worth what its best move is worth;
 * otherwise it is rated as it stands.
 */

static int EvaluatePosition(stateT state, int depth)
{
    int rating;

    if (depth < MaxDepth && !GameIsOver(state)) {
        (void) FindBestMove(state, depth, &rating);
    } else {
        rating = EvaluateStaticPosition(state);
    }
    return (rating);
}

/* Game-specific functions */

/*
 * Function: NewGame
 * Usage: state = NewGame();
 * -------------------------
 * Allocates a state and sets it to the starting configuration.
 */

static stateT NewGame(void)
{
    stateT state;
    int row;

    state = New(stateT);
    for (row = 0; row < NRows; row++) {
        if (initialCoins[row] < 0 || initialCoins[row] > MaxRowCoins) {
            Error("Row %d must start with 0 to %d coins", row, MaxRowCoins);
        }
        state->coins[row] = initialCoins[row];
    }
    state->whoseTurn = FirstPlayer;
    if (CoinsLeft(state) == 0) Error("There are no coins to play with");
    return (state);
}

/*
 * Function: DisplayGame
 * Usage: DisplayGame(state);
 * --------------------------
 * Draws the rows of coins.
 */

static void DisplayGame(stateT state)
{
    int row, i;

    printf("\n");
    for (row = 0; row < NRows; row++) {
        printf("Row %d:", row);
        for (i = 0; i < state->coins[row]; i++) {
            printf(" O");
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
    printf("I'll take %d from row %d.\n", move.nTaken, move.row);
}

/*
 * Function: GiveInstructions
 * Usage: GiveInstructions();
 * --------------------------
 * Explains the rules of the game.
 */

static void GiveInstructions(void)
{
    printf("Hello.  This is nim played with %d rows of coins.\n", NRows);
    printf("We take turns removing as many coins as we like, at\n");
    printf("least one, all from a single row.  Whoever has to take\n");
    printf("the last coin loses.\n");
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

    while (TRUE) {
        printf("Which row? ");
        move.row = GetInteger();
        printf("How many coins? ");
        move.nTaken = GetInteger();
        if (MoveIsLegal(move, state)) break;
        printf("That move is illegal.  Choose a row that still has\n");
        printf("coins and take at least one of them.\n");
    }
    return (move);
}

/*
 * Function: MoveIsLegal
 * Usage: if (MoveIsLegal(move, state)) . . .
 * ------------------------------------------
 * Returns TRUE if the move can be made in the given state.
 */

static bool MoveIsLegal(moveT move, stateT state)
{
    return (move.row >= 0 && move.row < NRows
            && move.nTaken >= 1 && move.nTaken <= state->coins[move.row]);
}

/*
 * Function: ChooseComputerMove
 * Usage: move = ChooseComputerMove(state);
 * ----------------------------------------
 * Chooses the computer's move by calling FindBestMove; the rating
 * of the move is not needed.  If every move loses, FindBestMove
 * returns the first move of the list, which takes a single coin.
 */

static moveT ChooseComputerMove(stateT state)
{
    int rating;

    return (FindBestMove(state, 0, &rating));
}

/*
 * Function: GenerateMoveList
 * Usage: n = GenerateMoveList(state, moveArray);
 * ----------------------------------------------
 * Stores the legal moves of the given state in moveArray and
 * returns how many there are.  The moves that take one coin come
 * first, then those that take two, and so on.
 */

static int GenerateMoveList(stateT state, moveT moveArray[])
{
    int nMoves;
    moveT move;

    nMoves = 0;
    for (move.nTaken = 1; move.nTaken <= MaxRowCoins; move.nTaken++) {
        for (move.row = 0; move.row < NRows; move.row++) {
            if (MoveIsLegal(move, state)) moveArray[nMoves++] = move;
        }
    }
    return (nMoves);
}

/*
 * Function: MakeMove
 * Usage: MakeMove(state, move);
 * -----------------------------
 * Removes the coins from their row and passes the turn.
 */

static void MakeMove(stateT state, moveT move)
{
    state->coins[move.row] -= move.nTaken;
    state->whoseTurn = OtherPlayer(state->whoseTurn);
}

/*
 * Function: RetractMove
 * Usage: RetractMove(state, move);
 * --------------------------------
 * Undoes the effect of MakeMove for the same move.
 */

static void RetractMove(stateT state, moveT move)
{
    state->coins[move.row] += move.nTaken;
    state->whoseTurn = OtherPlayer(state->whoseTurn);
}

/*
 * Function: AnnounceResult
 * Usage: AnnounceResult(state);
 * -----------------------------
 * Announces who has won.  When the game is over the player whose
 * turn it would be is the winner, because the other player has
 * just taken the last coin.
 */

static void AnnounceResult(stateT state)
{
    if (state->whoseTurn == Human) {
        printf("I took the last coin.  You win.\n");
    } else {
        printf("You took the last coin.  I win.\n");
    }
}

/*
 * Function: GameIsOver
 * Usage: if (GameIsOver(state)) . . .
 * -----------------------------------
 * The game ends when no coins are left.
 */

static bool GameIsOver(stateT state)
{
    return (CoinsLeft(state) == 0);
}

/*
 * Function: EvaluateStaticPosition
 * Usage: rating = EvaluateStaticPosition(state);
 * ----------------------------------------------
 * Rates a position for the player to move without looking ahead.
 * An empty table is a win for that player, since the opponent
 * took the last coin.  Nothing is known about unfinished games,
 * but with the value of MaxDepth used here the function is only
 * called at the end of the game.
 */

static int EvaluateStaticPosition(stateT state)
{
    if (CoinsLeft(state) == 0) return (WinningPosition);
    return (NeutralPosition);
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
 * Function: OtherPlayer
 * Usage: other = OtherPlayer(player);
 * -----------------------------------
 * Returns the player who is not the given one.
 */

static playerT OtherPlayer(playerT player)
{
    return ((playerT) (Human + Computer - player));
}

/*
 * Function: CoinsLeft
 * Usage: n = CoinsLeft(state);
 * ----------------------------
 * Returns the total number of coins in all the rows.
 */

static int CoinsLeft(stateT state)
{
    int row, total;

    total = 0;
    for (row = 0; row < NRows; row++) {
        total += state->coins[row];
    }
    return (total);
}
