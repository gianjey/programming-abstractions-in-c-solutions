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
 * The exercise starts from the tic-tac-toe program of the book
 * (Figure 6-6), which is not reproduced here.  This program keeps
 * the organization the exercise talks about (a game-independent
 * main, FindBestMove and EvaluatePosition, the constant MaxDepth,
 * and a game-specific EvaluateStaticPosition reached through the
 * types stateT and moveT), but all of its code was written for
 * this solution.  In particular the board is not an array of
 * characters: each player's squares are a set of bits, and a
 * line is a bit mask, so that "has this player completed a line"
 * and "which squares would complete one" are a few logical
 * operations.  The general functions are the same as in ex10.c.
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
 * The two players of the game.  The values are also used as
 * indices into the array of the players' squares.
 */

typedef enum { Human, Computer } playerT;

#define NPlayers 2

/*
 * Constants: NSquares, NLines, EverySquare
 * ----------------------------------------
 * The number of squares of the board, the number of lines of
 * three squares that win the game, and the set of all squares.
 */

#define NSquares    9
#define NLines      8
#define EverySquare ((1u << NSquares) - 1)

/*
 * Type: squareSetT
 * ----------------
 * A set of squares of the board, kept as bits of an unsigned
 * integer.  The squares are numbered from 1 to 9 along the rows,
 * starting from the upper left corner, and square n is bit n - 1
 * of the set.  Written in octal, each digit of a set is one row
 * of the board: 0007 is the top row, 0700 the bottom row, 0111
 * the left column.
 */

typedef unsigned int squareSetT;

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
 * The state of the game: the set of squares marked by each
 * player and the player who moves next.  The number of moves made
 * is not stored, since it is the size of the two sets.
 */

typedef struct {
    squareSetT marked[NPlayers];
    playerT toMove;
} *stateT;

/*
 * Constant: MaxMoves
 * ------------------
 * Upper bound on the number of legal moves in any position.
 */

#define MaxMoves NSquares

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
 * Private variable: lines
 * -----------------------
 * The eight winning lines as sets of squares: the three rows,
 * the three columns, the diagonal from square 1 to square 9 and
 * the diagonal from square 3 to square 7.
 */

static const squareSetT lines[NLines] = {
    0007, 0070, 0700,
    0111, 0222, 0444,
    0421, 0124
};

/* Private function prototypes */

static moveT FindBestMove(stateT state, int depth, int *pRating);
static moveT NextMove(stateT state);
static int EvaluatePosition(stateT state, int depth);
static stateT NewGame(void);
static void DisplayGame(stateT state);
static void DisplayMove(moveT move);
static void GiveInstructions(void);
static moveT GetUserMove(stateT state);
static moveT ChooseComputerMove(stateT state);
static int GenerateMoveList(stateT state, moveT moveArray[]);
static void MakeMove(stateT state, moveT move);
static void RetractMove(stateT state, moveT move);
static void AnnounceResult(stateT state);
static bool GameIsOver(stateT state);
static int EvaluateStaticPosition(stateT state);
static playerT WhoseTurn(stateT state);
static playerT OtherPlayer(playerT player);
static char MarkOf(playerT player);
static squareSetT SquareBit(moveT move);
static squareSetT FreeSquares(stateT state);
static bool HasLine(squareSetT own);
static squareSetT CompletingSquares(squareSetT own, squareSetT free);
static int CountLiveLines(squareSetT own, squareSetT other);
static int SetSize(squareSetT set);

/*
 * Main program
 * ------------
 * Game-independent driver: it shows the position and applies the
 * move of whoever is to play until the game reports that it has
 * ended.  Nothing here knows that the game is tic-tac-toe.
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
 * Allocates a state with no square marked.
 */

static stateT NewGame(void)
{
    stateT state;

    state = New(stateT);
    state->marked[Human] = state->marked[Computer] = 0;
    state->toMove = FirstPlayer;
    return (state);
}

/*
 * Function: DisplayGame
 * Usage: DisplayGame(state);
 * --------------------------
 * Draws the board as a grid of boxes.  A free square shows its
 * own number, which is what the user types to move there.
 */

static void DisplayGame(stateT state)
{
    static const string rule = "    +---+---+---+\n";
    moveT square;
    char ch;

    printf("\n%s", rule);
    for (square = 1; square <= NSquares; square++) {
        if (state->marked[Human] & SquareBit(square)) {
            ch = MarkOf(Human);
        } else if (state->marked[Computer] & SquareBit(square)) {
            ch = MarkOf(Computer);
        } else {
            ch = (char) ('0' + square);
        }
        printf("%s %c ", (square % 3 == 1) ? "    |" : "|", ch);
        if (square % 3 == 0) printf("|\n%s", rule);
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
    printf("I mark square %d.\n", move);
}

/*
 * Function: GiveInstructions
 * Usage: GiveInstructions();
 * --------------------------
 * Says who plays which mark and how moves are entered.
 */

static void GiveInstructions(void)
{
    printf("Tic-tac-toe: three marks on a row, a column or a\n");
    printf("diagonal win.  %c moves first.  Your mark is %c, mine\n",
           MarkOf(FirstPlayer), MarkOf(Human));
    printf("is %c.  To move, type the number shown in a free square.\n",
           MarkOf(Computer));
}

/*
 * Function: GetUserMove
 * Usage: move = GetUserMove(state);
 * ---------------------------------
 * Reads the number of a square from the user until it names a
 * free square of the board.
 */

static moveT GetUserMove(stateT state)
{
    moveT move;

    for (;;) {
        printf("Your square: ");
        move = GetInteger();
        if (move >= 1 && move <= NSquares
            && (FreeSquares(state) & SquareBit(move)) != 0) {
            return (move);
        }
        printf("%d is not the number of a free square.\n", move);
    }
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
    int unused;

    return (FindBestMove(state, 0, &unused));
}

/*
 * Function: GenerateMoveList
 * Usage: n = GenerateMoveList(state, moveArray);
 * ----------------------------------------------
 * Stores the legal moves of the given state, which are the free
 * squares in increasing order, in moveArray and returns how many
 * there are.
 */

static int GenerateMoveList(stateT state, moveT moveArray[])
{
    squareSetT free;
    moveT square;
    int count;

    free = FreeSquares(state);
    count = 0;
    for (square = 1; square <= NSquares; square++) {
        if (free & SquareBit(square)) moveArray[count++] = square;
    }
    return (count);
}

/*
 * Function: MakeMove
 * Usage: MakeMove(state, move);
 * -----------------------------
 * Adds the square to the set of the player to move and passes
 * the turn.
 */

static void MakeMove(stateT state, moveT move)
{
    state->marked[state->toMove] |= SquareBit(move);
    state->toMove = OtherPlayer(state->toMove);
}

/*
 * Function: RetractMove
 * Usage: RetractMove(state, move);
 * --------------------------------
 * Undoes the effect of MakeMove for the same move: the turn goes
 * back to the player who made it, who gives up the square.
 */

static void RetractMove(stateT state, moveT move)
{
    state->toMove = OtherPlayer(state->toMove);
    state->marked[state->toMove] &= ~SquareBit(move);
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
    if (HasLine(state->marked[Human])) {
        printf("You have three in a line: you win.\n");
    } else if (HasLine(state->marked[Computer])) {
        printf("I have three in a line: I win.\n");
    } else {
        printf("The board is full and nobody has a line: a draw.\n");
    }
}

/*
 * Function: GameIsOver
 * Usage: if (GameIsOver(state)) . . .
 * -----------------------------------
 * The game ends when a player has completed a line or no square
 * is free.
 */

static bool GameIsOver(stateT state)
{
    return (HasLine(state->marked[Human])
            || HasLine(state->marked[Computer])
            || FreeSquares(state) == 0);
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
 *    NeutralPosition.
 *
 * 2. The player to move has a "threat", that is a line with two
 *    of his or her marks and a free square.  Playing in that
 *    square wins at once, so the position is rated ForcedWin.
 *
 * 3. The opponent has threats on two or more different squares.
 *    The player to move has no winning move (case 2) and can
 *    block only one square, so the opponent wins at the next
 *    turn: the position is rated ForcedLoss.  Two lines that need
 *    the same square are one threat, because one move blocks
 *    both; this is why the squares are counted and not the lines.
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
    squareSetT mine, theirs, free;

    mine = state->marked[state->toMove];
    theirs = state->marked[OtherPlayer(state->toMove)];
    free = FreeSquares(state);
    if (HasLine(mine)) return (WinningPosition);
    if (HasLine(theirs)) return (LosingPosition);
    if (free == 0) return (NeutralPosition);
    if (CompletingSquares(mine, free) != 0) return (ForcedWin);
    if (SetSize(CompletingSquares(theirs, free)) >= 2) return (ForcedLoss);
    return (CountLiveLines(mine, theirs) - CountLiveLines(theirs, mine));
}

/*
 * Function: WhoseTurn
 * Usage: player = WhoseTurn(state);
 * ---------------------------------
 * Returns the player who moves next.
 */

static playerT WhoseTurn(stateT state)
{
    return (state->toMove);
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
 * Function: MarkOf
 * Usage: ch = MarkOf(player);
 * ---------------------------
 * Returns the letter drawn in the squares of the given player:
 * X for whoever opens the game, O for the other.
 */

static char MarkOf(playerT player)
{
    return ("XO"[player != FirstPlayer]);
}

/*
 * Function: SquareBit
 * Usage: set = SquareBit(move);
 * -----------------------------
 * Returns the set that contains only the square of the move.
 */

static squareSetT SquareBit(moveT move)
{
    return (1u << (move - 1));
}

/*
 * Function: FreeSquares
 * Usage: free = FreeSquares(state);
 * ---------------------------------
 * Returns the set of squares that neither player has marked.
 */

static squareSetT FreeSquares(stateT state)
{
    return (EverySquare & ~(state->marked[Human] | state->marked[Computer]));
}

/*
 * Function: HasLine
 * Usage: if (HasLine(own)) . . .
 * ------------------------------
 * Returns TRUE if the set of squares contains a whole line.
 */

static bool HasLine(squareSetT own)
{
    int i;

    for (i = 0; i < NLines; i++) {
        if ((lines[i] & ~own) == 0) return (TRUE);
    }
    return (FALSE);
}

/*
 * Function: CompletingSquares
 * Usage: set = CompletingSquares(own, free);
 * ------------------------------------------
 * Returns the set of free squares in which the owner of the
 * squares in own would complete a line.  For each line, missing
 * is what the owner still lacks; the line is a threat when that
 * is exactly one square (a nonzero set that becomes empty when
 * its lowest bit is cleared) and the square is free.
 */

static squareSetT CompletingSquares(squareSetT own, squareSetT free)
{
    squareSetT missing, result;
    int i;

    result = 0;
    for (i = 0; i < NLines; i++) {
        missing = lines[i] & ~own;
        if (missing != 0 && (missing & (missing - 1)) == 0) {
            result |= missing & free;
        }
    }
    return (result);
}

/*
 * Function: CountLiveLines
 * Usage: n = CountLiveLines(own, other);
 * --------------------------------------
 * Returns the number of lines on which the owner of the squares
 * in own has at least one mark and the other player has none,
 * which are the lines the owner may still hope to complete.
 */

static int CountLiveLines(squareSetT own, squareSetT other)
{
    int i, count;

    count = 0;
    for (i = 0; i < NLines; i++) {
        if ((lines[i] & own) != 0 && (lines[i] & other) == 0) count++;
    }
    return (count);
}

/*
 * Function: SetSize
 * Usage: n = SetSize(set);
 * ------------------------
 * Returns the number of squares in the set.
 */

static int SetSize(squareSetT set)
{
    int n;

    for (n = 0; set != 0; set &= set - 1) {
        n++;
    }
    return (n);
}
