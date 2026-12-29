/*
 * File: cardtest.c
 * ----------------
 * Chapter 3, programming exercise 11.
 * This program tests the card.h interface.  It builds every card,
 * checks that Rank and Suit give back the values passed to
 * NewCard, and prints the names of the cards, one suit per line.
 */

#include <stdio.h>
#include "genlib.h"
#include "card.h"

/* Main program */

int main(void)
{
    rankT rank;
    suitT suit;
    cardT card;
    int nErrors;

    nErrors = 0;
    for (suit = Clubs; suit <= Spades; suit++) {
        for (rank = Ace; rank <= King; rank++) {
            card = NewCard(rank, suit);
            if (Rank(card) != rank || Suit(card) != suit) nErrors++;
            printf(" %3s", CardName(card));
        }
        printf("\n");
    }
    card = NewCard(10, Hearts);
    printf("NewCard(10, Hearts) is %s\n", CardName(card));
    card = NewCard(Queen, Spades);
    printf("NewCard(Queen, Spades) is %s\n", CardName(card));
    printf("%d selector errors.\n", nErrors);
    return 0;
}
