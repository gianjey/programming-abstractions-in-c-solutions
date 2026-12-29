/*
 * File: card.h
 * ------------
 * Chapter 3, programming exercise 11.
 * This interface exports types for representing playing cards and
 * a few functions for creating and examining them.
 */

#ifndef _card_h
#define _card_h

#include "genlib.h"

/*
 * Type: rankT
 * -----------
 * The rank of a card.  The ranks 2 through 10 are represented by
 * the corresponding integers, which may be assigned to or compared
 * with a rankT directly; the remaining ranks have the names Ace,
 * Jack, Queen and King.  The values are consecutive, so a loop
 * such as
 *
 *     for (rank = Ace; rank <= King; rank++) . . .
 *
 * runs through all thirteen ranks.
 */

typedef enum { Ace = 1, Jack = 11, Queen = 12, King = 13 } rankT;

/*
 * Type: suitT
 * -----------
 * The suit of a card.  The four values are consecutive, starting
 * with Clubs and ending with Spades.
 */

typedef enum { Clubs, Diamonds, Hearts, Spades } suitT;

/*
 * Type: cardT
 * -----------
 * A playing card, which combines a rank and a suit.  Clients
 * should create cards with NewCard and examine them with Rank and
 * Suit instead of relying on the structure of the type.  Values
 * of type cardT can be assigned, passed and returned freely.
 */

typedef struct {
    rankT rank;
    suitT suit;
} cardT;

/*
 * Function: NewCard
 * Usage: card = NewCard(rank, suit);
 * ----------------------------------
 * Returns the card with the given rank and suit.  It is an error
 * to pass a rank outside the range Ace to King or a suit outside
 * the range Clubs to Spades.
 */

cardT NewCard(rankT rank, suitT suit);

/*
 * Functions: Rank, Suit
 * Usage: rank = Rank(card);
 *        suit = Suit(card);
 * -------------------------
 * These functions return the two components of a card.
 */

rankT Rank(cardT card);
suitT Suit(cardT card);

/*
 * Function: CardName
 * Usage: name = CardName(card);
 * -----------------------------
 * Returns a newly allocated string that identifies the card: the
 * rank (A, 2, 3, ..., 10, J, Q or K) followed by the first letter
 * of the suit (C, D, H or S), as in "AS", "10H" or "7C".
 */

string CardName(cardT card);

#endif
