/*
 * File: ex03.c
 * ------------
 * Chapter 3, programming exercise 3.
 * This program simulates a slot machine.  The player starts with
 * $50; each round costs $1, spins three wheels on which the six
 * symbols are equally likely, and pays according to the table of
 * winning patterns.  Play continues until the player quits or
 * runs out of money.
 */

#include <stdio.h>
#include "genlib.h"
#include "simpio.h"
#include "strlib.h"
#include "random.h"

/*
 * Constants
 * ---------
 * InitialStake -- The number of dollars the player starts with
 * NWheels      -- The number of wheels on the machine
 * NSymbols     -- The number of different symbols on a wheel
 */

#define InitialStake 50
#define NWheels 3
#define NSymbols 6

/*
 * Type: symbolT
 * -------------
 * The symbols that appear on each wheel.
 */

typedef enum { CHERRY, LEMON, ORANGE, PLUM, BELL, BAR } symbolT;

/* Private function prototypes */

static void GiveInstructions(void);
static bool GetYesOrNo(string prompt);
static void SpinWheels(symbolT wheels[]);
static int Payoff(symbolT wheels[]);
static bool IsTriple(symbolT wheels[], symbolT symbol);
static string SymbolName(symbolT symbol);

/* Main program */

int main(void)
{
    symbolT wheels[NWheels];
    int money, winnings, i;

    Randomize();
    if (GetYesOrNo("Would you like instructions? ")) GiveInstructions();
    money = InitialStake;
    while (money > 0) {
        printf("You have $%d.  ", money);
        if (!GetYesOrNo("Would you like to play? ")) break;
        money--;
        SpinWheels(wheels);
        for (i = 0; i < NWheels; i++) {
            printf("%-7s", SymbolName(wheels[i]));
        }
        winnings = Payoff(wheels);
        if (winnings == 0) {
            printf("-- You lose\n");
        } else {
            printf("-- You win $%d\n", winnings);
            money += winnings;
        }
    }
    if (money == 0) printf("You have run out of money.\n");
    return 0;
}

/*
 * Function: GiveInstructions
 * Usage: GiveInstructions();
 * --------------------------
 * Explains the game and prints the table of payoffs.
 */

static void GiveInstructions(void)
{
    printf("You start with $%d.  Each play costs $1 and spins\n",
           InitialStake);
    printf("three wheels.  The winning combinations are:\n");
    printf("  BAR     BAR     BAR          pays $250\n");
    printf("  BELL    BELL    BELL/BAR     pays $20\n");
    printf("  PLUM    PLUM    PLUM/BAR     pays $14\n");
    printf("  ORANGE  ORANGE  ORANGE/BAR   pays $10\n");
    printf("  CHERRY  CHERRY  CHERRY       pays $7\n");
    printf("  CHERRY  CHERRY  -            pays $5\n");
    printf("  CHERRY  -       -            pays $2\n");
    printf("A dash stands for any symbol.\n");
}

/*
 * Function: GetYesOrNo
 * Usage: if (GetYesOrNo(prompt)) . . .
 * ------------------------------------
 * Prints the prompt and reads a line, repeating the question until
 * the answer is "yes" or "no" (in any mixture of cases; "y" and
 * "n" are accepted too).  Returns TRUE for yes.  End of input is
 * treated as "no".
 */

static bool GetYesOrNo(string prompt)
{
    string answer;

    while (TRUE) {
        printf("%s", prompt);
        answer = GetLine();
        if (answer == NULL) {
            printf("\n");
            return (FALSE);
        }
        answer = ConvertToLowerCase(answer);
        if (StringEqual(answer, "yes") || StringEqual(answer, "y")) {
            return (TRUE);
        }
        if (StringEqual(answer, "no") || StringEqual(answer, "n")) {
            return (FALSE);
        }
        printf("Please answer yes or no.\n");
    }
}

/*
 * Function: SpinWheels
 * Usage: SpinWheels(wheels);
 * --------------------------
 * Stores a randomly chosen symbol in each element of the array.
 * Every symbol has the same probability.
 */

static void SpinWheels(symbolT wheels[])
{
    int i;

    for (i = 0; i < NWheels; i++) {
        wheels[i] = (symbolT) RandomInteger(0, NSymbols - 1);
    }
}

/*
 * Function: Payoff
 * Usage: dollars = Payoff(wheels);
 * --------------------------------
 * Returns the amount won by the configuration in wheels, or 0 if
 * it is not a winning one.  The patterns are tested from the most
 * valuable down, so the first match is the one that pays.
 */

static int Payoff(symbolT wheels[])
{
    if (IsTriple(wheels, BAR)) return (250);
    if (IsTriple(wheels, BELL)) return (20);
    if (IsTriple(wheels, PLUM)) return (14);
    if (IsTriple(wheels, ORANGE)) return (10);
    if (wheels[0] == CHERRY) {
        if (wheels[1] != CHERRY) return (2);
        return ((wheels[2] == CHERRY) ? 7 : 5);
    }
    return (0);
}

/*
 * Function: IsTriple
 * Usage: if (IsTriple(wheels, symbol)) . . .
 * ------------------------------------------
 * Returns TRUE if the first two wheels show the given symbol and
 * the third shows either that symbol or a BAR.
 */

static bool IsTriple(symbolT wheels[], symbolT symbol)
{
    return (wheels[0] == symbol && wheels[1] == symbol
            && (wheels[2] == symbol || wheels[2] == BAR));
}

/*
 * Function: SymbolName
 * Usage: name = SymbolName(symbol);
 * ---------------------------------
 * Returns the name of a symbol as a string.
 */

static string SymbolName(symbolT symbol)
{
    switch (symbol) {
      case CHERRY: return ("CHERRY");
      case LEMON:  return ("LEMON");
      case ORANGE: return ("ORANGE");
      case PLUM:   return ("PLUM");
      case BELL:   return ("BELL");
      case BAR:    return ("BAR");
    }
    Error("Illegal symbol");
    return (NULL);
}
