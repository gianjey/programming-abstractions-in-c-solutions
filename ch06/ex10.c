/*
 * File: ex10.c
 * ------------
 * Chapter 6, exercise 10.  This program plays the simple game of
 * nim of the chapter (a pile of 13 coins, each player takes 1, 2
 * or 3 coins in turn, whoever takes the last coin loses), but it
 * is organized like the tic-tac-toe program of Figure 6-6 in the
 * book: the main program and the functions FindBestMove and
 * EvaluatePosition know nothing about nim and work in terms of
 * the types stateT and moveT.  Everything specific to nim is in
 * the definitions of those two types and in the functions listed
 * under "Game-specific functions", whose names and prototypes are
 * the ones the general code expects.
 *
 * The exercise says to leave the three general functions as they
 * are printed in the book.  The book's listing is not reproduced
 * in this repository: the three functions here have the same
 * names, parameters and results and call the game-specific
 * functions in the same way, so that they could be exchanged with
 * the book's without touching the rest, but their code was
 * written for this solution (main delegates the choice of the
 * move to a helper, NextMove).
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
static moveT NextMove(stateT state);
static int EvaluatePosition(stateT state, int depth);
static stateT NewGame(void);
static void DisplayGame(stateT state);
static void DisplayMove(moveT move);
static void GiveInstructions(void);
static moveT GetUserMove(stateT state);
static bool MoveIsLegal(moveT move, stateT state);
static int LargestTake(stateT state);
static moveT ChooseComputerMove(stateT state);
static int GenerateMoveList(stateT state, moveT moveArray[]);
static void MakeMove(stateT state, moveT move);
static void RetractMove(stateT state, moveT move);
static void AnnounceResult(stateT state);
static bool GameIsOver(stateT state);
static int EvaluateStaticPosition(stateT state);
static playerT WhoseTurn(stateT state);
static playerT OtherPlayer(playerT player);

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

    for (;;) {
        printf("How many would you like? ");
        move = GetInteger();
        if (MoveIsLegal(move, state)) return (move);
        printf("You can't take %d: choose a number from 1 to %d.\n",
               move, LargestTake(state));
        DisplayGame(state);
    }
}

/*
 * Function: MoveIsLegal
 * Usage: if (MoveIsLegal(move, state)) . . .
 * ------------------------------------------
 * Returns TRUE if the move can be made in the given state.
 */

static bool MoveIsLegal(moveT move, stateT state)
{
    return (1 <= move && move <= LargestTake(state));
}

/*
 * Function: LargestTake
 * Usage: n = LargestTake(state);
 * ------------------------------
 * Returns the largest number of coins the player to move may
 * take: MaxTake, or the whole pile if it holds fewer coins.
 */

static int LargestTake(stateT state)
{
    if (state->nCoins >= MaxTake) return (MaxTake);
    return (state->nCoins);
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
 * Stores the legal moves of the given state in moveArray, from
 * the smallest number of coins to the largest, and returns how
 * many there are.
 */

static int GenerateMoveList(stateT state, moveT moveArray[])
{
    int take, largest;

    largest = LargestTake(state);
    for (take = 1; take <= largest; take++) {
        moveArray[take - 1] = take;
    }
    return (largest);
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
    state->nCoins += move;
    state->whoseTurn = OtherPlayer(state->whoseTurn);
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
        loser = OtherPlayer(state->whoseTurn);
        if (loser == Human) {
            printf("That was the last coin, so you lose.\n");
        } else {
            printf("That was the last coin, so I lose.\n");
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
 * Function: OtherPlayer
 * Usage: other = OtherPlayer(player);
 * -----------------------------------
 * Returns the player who is not the given one.
 */

static playerT OtherPlayer(playerT player)
{
    return ((playerT) (Human + Computer - player));
}
