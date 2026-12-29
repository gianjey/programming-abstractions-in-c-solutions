/*
 * File: ex12.c
 * ------------
 * Chapter 3, programming exercise 12.
 * This program builds a full deck of 52 cards with the card.h
 * interface of exercise 11 (in the folder ex11), shuffles it and
 * displays the result, thirteen cards to a line.
 */

#include <stdio.h>
#include "genlib.h"
#include "random.h"
#include "card.h"

/*
 * Constants
 * ---------
 * DeckSize     -- The number of cards in the deck
 * CardsPerLine -- The number of cards displayed on each line
 */

#define DeckSize 52
#define CardsPerLine 13

/* Private function prototypes */

static void InitDeck(cardT deck[]);
static void ShuffleDeck(cardT deck[], int n);
static void DisplayDeck(cardT deck[], int n);

/* Main program */

int main(void)
{
    cardT deck[DeckSize];

    Randomize();
    printf("This program initializes, shuffles, and displays\n");
    printf("a deck of playing cards.\n\n");
    InitDeck(deck);
    ShuffleDeck(deck, DeckSize);
    DisplayDeck(deck, DeckSize);
    return 0;
}

/*
 * Function: InitDeck
 * Usage: InitDeck(deck);
 * ----------------------
 * Fills the array, which must have DeckSize elements, with one
 * card of each rank in each suit.
 */

static void InitDeck(cardT deck[])
{
    rankT rank;
    suitT suit;
    int n;

    n = 0;
    for (suit = Clubs; suit <= Spades; suit++) {
        for (rank = Ace; rank <= King; rank++) {
            deck[n++] = NewCard(rank, suit);
        }
    }
}

/*
 * Function: ShuffleDeck
 * Usage: ShuffleDeck(deck, n);
 * ----------------------------
 * Rearranges the n cards of the array in random order.  For each
 * position in turn, the function picks at random one of the
 * positions from that one to the end of the array and exchanges
 * the two cards; every ordering is then equally likely.
 */

static void ShuffleDeck(cardT deck[], int n)
{
    int p1, p2;
    cardT temp;

    for (p1 = 0; p1 < n; p1++) {
        p2 = RandomInteger(p1, n - 1);
        temp = deck[p1];
        deck[p1] = deck[p2];
        deck[p2] = temp;
    }
}

/*
 * Function: DisplayDeck
 * Usage: DisplayDeck(deck, n);
 * ----------------------------
 * Prints the names of the n cards, right-aligned in columns four
 * characters wide, CardsPerLine to a line.
 */

static void DisplayDeck(cardT deck[], int n)
{
    int i;

    for (i = 0; i < n; i++) {
        printf(" %3s", CardName(deck[i]));
        if ((i + 1) % CardsPerLine == 0 || i == n - 1) printf("\n");
    }
}
