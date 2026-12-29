/*
 * File: ex10.c
 * ------------
 * Chapter 6, exercise 10.  This program plays the simple game of
 * nim of the chapter (a pile of 13 coins, each player takes 1, 2
 * or 3 coins in turn, whoever takes the last coin loses), but it
 * is organized like the tic-tac-toe program of Figure 6-6 in the
 * book: the main program and the functions FindBestMove and
 * EvaluatePosition know nothing about nim and work in terms of
 * the types stateT and moveT; they follow the general minimax
 * code of that figure.  Everything specific to nim is in the
 * definitions of those two types and in the functions listed
 * under "Game-specific functions", whose names and prototypes are
 * the ones the general code expects.
 */

#include <stdio.h>
#include "genlib.h"
#include "simpio.h"

/*
 * Constants: InitialCoins, MaxTake
 * --------------------------------
 * The number of coins at the start of the game and the largest
 * number of coins a player may take in one turn.
 */

#define InitialCoins 13
#define MaxTake      3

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
 * A move in nim is the number of coins taken from the pile.
 */

typedef int moveT;

/*
 * Type: stateT
 * ------------
 * The state of a game of nim is the number of coins left in the
 * pile and the player who moves next.  As in the book, stateT is
 * a pointer, so that MakeMove and RetractMove can change the
 * state they are given.
 */

typedef struct {
    int nCoins;
    playerT whoseTurn;
} *stateT;

/*
 * Constant: MaxMoves
 * ------------------
 * Upper bound on the number of legal moves in any position.
 */

#define MaxMoves MaxTake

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
static playerT Opponent(playerT player);

/*
 * Main program
 * ------------
 * The general main program for two-player games: the players
 * move in turn until the game is over.  Nothing here depends on
 * the game being nim.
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
 * Allocates a state and sets it to the start of a game.
 */

static stateT NewGame(void)
{
    stateT state;

    state = New(stateT);
    state->nCoins = InitialCoins;
    state->whoseTurn = FirstPlayer;
    return (state);
}

/*
 * Function: DisplayGame
 * Usage: DisplayGame(state);
 * --------------------------
 * Tells the user how many coins are left.
 */

static void DisplayGame(stateT state)
{
    printf("There are %d coins in the pile.\n", state->nCoins);
}

/*
 * Function: DisplayMove
 * Usage: DisplayMove(move);
 * -------------------------
 * Announces the move chosen by the computer.
 */

static void DisplayMove(moveT move)
{
    printf("I'll take %d.\n", move);
}

/*
 * Function: GiveInstructions
 * Usage: GiveInstructions();
 * --------------------------
 * Explains the rules of the game.
 */

static void GiveInstructions(void)
{
    printf("Hello.  Welcome to the game of nim.\n");
    printf("In this game, we will start with a pile of\n");
    printf("%d coins on the table.  On each turn, you\n", InitialCoins);
    printf("and I will alternately take between 1 and\n");
    printf("%d coins from the table.  The player who\n", MaxTake);
    printf("takes the last coin loses.\n\n");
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
    int limit;

    while (TRUE) {
        printf("How many would you like? ");
        move = GetInteger();
        if (MoveIsLegal(move, state)) break;
        limit = (state->nCoins < MaxTake) ? state->nCoins : MaxTake;
        printf("That's cheating!  Please choose a number");
        printf(" between 1 and %d.\n", limit);
        DisplayGame(state);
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
    return (move > 0 && move <= MaxTake && move <= state->nCoins);
}

/*
 * Function: ChooseComputerMove
 * Usage: move = ChooseComputerMove(state);
 * ----------------------------------------
 * Chooses the computer's move by calling FindBestMove; the rating
 * of the move is not needed.  When every move loses, FindBestMove
 * returns the first one it tried, which is to take a single coin
 * and so leaves the opponent the most room for a mistake.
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
 * returns how many there are.
 */

static int GenerateMoveList(stateT state, moveT moveArray[])
{
    int nMoves;
    moveT move;

    nMoves = 0;
    for (move = 1; move <= MaxTake; move++) {
        if (MoveIsLegal(move, state)) moveArray[nMoves++] = move;
    }
    return (nMoves);
}

/*
 * Function: MakeMove
 * Usage: MakeMove(state, move);
 * -----------------------------
 * Takes the coins from the pile and passes the turn.
 */

static void MakeMove(stateT state, moveT move)
{
    state->nCoins -= move;
    state->whoseTurn = Opponent(state->whoseTurn);
}

/*
 * Function: RetractMove
 * Usage: RetractMove(state, move);
 * --------------------------------
 * Undoes the effect of MakeMove for the same move.
 */

static void RetractMove(stateT state, moveT move)
{
    state->nCoins += move;
    state->whoseTurn = Opponent(state->whoseTurn);
}

/*
 * Function: AnnounceResult
 * Usage: AnnounceResult(state);
 * -----------------------------
 * Announces who has won.  With one coin left, the player who must
 * move has to take it and loses; with no coins left, the player
 * who moved last took the last coin and has lost.
 */

static void AnnounceResult(stateT state)
{
    playerT loser;

    if (state->nCoins == 0) {
        loser = Opponent(state->whoseTurn);
        if (loser == Human) {
            printf("You took the last coin.  You lose.\n");
        } else {
            printf("I took the last coin.  I lose.\n");
        }
    } else {
        loser = state->whoseTurn;
        printf("There is only one coin left.\n");
        if (loser == Human) {
            printf("I win.\n");
        } else {
            printf("I lose.\n");
        }
    }
}

/*
 * Function: GameIsOver
 * Usage: if (GameIsOver(state)) . . .
 * -----------------------------------
 * The game is decided as soon as at most one coin is left.
 */

static bool GameIsOver(stateT state)
{
    return (state->nCoins <= 1);
}

/*
 * Function: EvaluateStaticPosition
 * Usage: rating = EvaluateStaticPosition(state);
 * ----------------------------------------------
 * Rates a position for the player to move without looking ahead.
 * Facing a single coin is a loss; facing an empty pile is a win,
 * because the opponent has just taken the last coin.  Nothing is
 * known about other positions, but with the value of MaxDepth
 * used here the function is only called at the end of the game.
 */

static int EvaluateStaticPosition(stateT state)
{
    if (state->nCoins == 1) return (LosingPosition);
    if (state->nCoins == 0) return (WinningPosition);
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
 * Function: Opponent
 * Usage: opp = Opponent(player);
 * ------------------------------
 * Returns the other player.
 */

static playerT Opponent(playerT player)
{
    return ((player == Human) ? Computer : Human);
}
