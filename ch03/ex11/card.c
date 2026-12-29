/*
 * File: card.c
 * ------------
 * Chapter 3, programming exercise 11.
 * This file implements the card.h interface.
 */

#include <stdio.h>
#include "genlib.h"
#include "strlib.h"
#include "card.h"

/* Private function prototypes */

static string RankName(rankT rank);
static char SuitLetter(suitT suit);

/* Exported entries */

cardT NewCard(rankT rank, suitT suit)
{
    cardT card;

    if ((int) rank < Ace || (int) rank > King) Error("NewCard: illegal rank");
    if ((int) suit < Clubs || (int) suit > Spades) {
        Error("NewCard: illegal suit");
    }
    card.rank = rank;
    card.suit = suit;
    return (card);
}

rankT Rank(cardT card)
{
    return (card.rank);
}

suitT Suit(cardT card)
{
    return (card.suit);
}

string CardName(cardT card)
{
    return (Concat(RankName(card.rank),
                   CharToString(SuitLetter(card.suit))));
}

/* Private functions */

/*
 * Function: RankName
 * Usage: str = RankName(rank);
 * ----------------------------
 * Returns the rank indicator used in card names: a letter for the
 * ace and the face cards, the decimal number for the others.
 */

static string RankName(rankT rank)
{
    switch (rank) {
      case Ace:   return ("A");
      case Jack:  return ("J");
      case Queen: return ("Q");
      case King:  return ("K");
      default:    return (IntegerToString(rank));
    }
}

/*
 * Function: SuitLetter
 * Usage: ch = SuitLetter(suit);
 * -----------------------------
 * Returns the one-letter abbreviation of a suit.
 */

static char SuitLetter(suitT suit)
{
    switch (suit) {
      case Clubs:    return ('C');
      case Diamonds: return ('D');
      case Hearts:   return ('H');
      case Spades:   return ('S');
    }
    Error("Illegal suit");
    return ('?');
}
