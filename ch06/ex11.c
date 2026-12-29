/*
 * File: ex11.c
 * ------------
 * Chapter 6, exercise 11.  This program plays a variant of nim
 * using the general structure of exercise 10.  The pile starts
 * with 17 coins and the players take 1, 2, 3 or 4 coins in turn.
 * Each player keeps the coins taken, and when the pile is empty
 * the player who holds an even number of coins wins.  Since 17
 * is odd, exactly one of the two players ends with an even
 * number, so the game always has a winner.
 *
 * As in exercise 10, the main program and the functions
 * FindBestMove and EvaluatePosition are the general minimax code
 * (same roles and prototypes as in Figure 6-6 of the book, code
 * written for these solutions) and are the same as in ex10.c.
 * The changes for the new game are confined to the stateT type,
 * which now also records how many coins each player holds, and to
 * the game-specific functions.
 */

#include <stdio.h>
#include "genlib.h"
#include "simpio.h"

/*
 * Constants: InitialCoins, MaxTake
 * --------------------------------
 * The number of coins at the start of the game and the largest
 * number of coins a player may take in one turn.  InitialCoins
 * must be odd, or the two players could both end with an even
 * number of coins.
 */

#define InitialCoins 17
#define MaxTake      4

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
 * The two players of the game.  The values are also used as
 * indices into the array of the players' coins.
 */

typedef enum { Human, Computer } playerT;

#define NPlayers 2

/*
 * Type: moveT
 * -----------
 * A move is the number of coins taken from the pile.
 */

typedef int moveT;

/*
 * Type: stateT
 * ------------
 * The state of the game is the number of coins left in the pile,
 * the number of coins each player has taken so far, and the
 * player who moves next.
 */

typedef struct {
    int nCoins;
    int taken[NPlayers];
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
    state->taken[Human] = 0;
    state->taken[Computer] = 0;
    state->whoseTurn = FirstPlayer;
    return (state);
}

/*
 * Function: DisplayGame
 * Usage: DisplayGame(state);
 * --------------------------
 * Shows the pile and the coins held by each player.
 */

static void DisplayGame(stateT state)
{
    if (state->nCoins == 1) {
        printf("There is 1 coin in the pile.");
    } else {
        printf("There are %d coins in the pile.", state->nCoins);
    }
    printf("  You have %d, I have %d.\n",
           state->taken[Human], state->taken[Computer]);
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
    printf("Hello.  Welcome to the game of even nim.\n");
    printf("We start with a pile of %d coins on the table.\n", InitialCoins);
    printf("We take turns removing 1 to %d coins, and each of us\n",
           MaxTake);
    printf("keeps the coins removed.  When the pile is empty, the\n");
    printf("player who holds an even number of coins wins.\n\n");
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
 * of the move is not needed.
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
 * Moves the coins from the pile to the player whose turn it is
 * and passes the turn.
 */

static void MakeMove(stateT state, moveT move)
{
    state->nCoins -= move;
    state->taken[state->whoseTurn] += move;
    state->whoseTurn = OtherPlayer(state->whoseTurn);
}

/*
 * Function: RetractMove
 * Usage: RetractMove(state, move);
 * --------------------------------
 * Undoes the effect of MakeMove for the same move: the turn goes
 * back to the player who made it, who returns the coins.
 */

static void RetractMove(stateT state, moveT move)
{
    state->whoseTurn = OtherPlayer(state->whoseTurn);
    state->taken[state->whoseTurn] -= move;
    state->nCoins += move;
}

/*
 * Function: AnnounceResult
 * Usage: AnnounceResult(state);
 * -----------------------------
 * Shows the final count of coins and announces the winner.
 */

static void AnnounceResult(stateT state)
{
    printf("The pile is empty.  You have %d coins, I have %d.\n",
           state->taken[Human], state->taken[Computer]);
    if (state->taken[Human] % 2 == 0) {
        printf("You win.\n");
    } else {
        printf("I win.\n");
    }
}

/*
 * Function: GameIsOver
 * Usage: if (GameIsOver(state)) . . .
 * -----------------------------------
 * The game ends when the pile is empty.
 */

static bool GameIsOver(stateT state)
{
    return (state->nCoins == 0);
}

/*
 * Function: EvaluateStaticPosition
 * Usage: rating = EvaluateStaticPosition(state);
 * ----------------------------------------------
 * Rates a position for the player to move without looking ahead.
 * At the end of the game that player has won if the coins he or
 * she holds are even in number and has lost otherwise.  Nothing
 * is known about unfinished games, but with the value of MaxDepth
 * used here the function is only called at the end of the game.
 */

static int EvaluateStaticPosition(stateT state)
{
    if (state->nCoins > 0) return (NeutralPosition);
    if (state->taken[state->whoseTurn] % 2 == 0) {
        return (WinningPosition);
    } else {
        return (LosingPosition);
    }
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
