/*
 * File: ctype.c
 * -------------
 * Chapter 15, exercise 11.
 * This file implements the simplified ctype.h interface of this
 * folder with the technique used by most C libraries.  Each
 * property a character can have is assigned one bit of a word:
 *
 *     . . . rest of word . . . | U | L | D |
 *
 *     D (bit 0)  the character is a digit
 *     L (bit 1)  the character is a lowercase letter
 *     U (bit 2)  the character is an uppercase letter
 *
 * A table gives the word of properties of every character.  To
 * classify a character, a function selects its entry in the
 * table, applies the & operator with a mask and tests whether
 * the result is zero.
 *
 * The functions isalpha and isalnum test for several properties
 * at once, but they do not cost more than the others: the mask
 * that contains all the bits of interest is a constant computed
 * by the compiler, and one & operation is nonzero exactly when
 * the character has at least one of those properties.
 */

#include <stdio.h>
#include "genlib.h"
#include "ctype.h"

/*
 * Constants: DigitBit, LowerBit, UpperBit
 * ---------------------------------------
 * These masks select the bit of each basic property.
 */

#define DigitBit 0x1
#define LowerBit 0x2
#define UpperBit 0x4

/*
 * Constants: AlphaMask, AlnumMask
 * -------------------------------
 * These masks select the bits of the properties that make a
 * character a letter and a letter or digit.
 */

#define AlphaMask (LowerBit | UpperBit)
#define AlnumMask (LowerBit | UpperBit | DigitBit)

/*
 * Constants: D, L, U
 * ------------------
 * These short names are used only to keep the table readable.
 * They are undefined again right after it.
 */

#define D DigitBit
#define L LowerBit
#define U UpperBit

/*
 * Private data: propertyTable
 * ---------------------------
 * This table holds the properties of the 256 character codes,
 * 16 per line, in ASCII order.  It has one extra entry at the
 * beginning, which is the entry for EOF (the value -1): the
 * entry of the character ch is propertyTable[ch + 1].  The
 * macro Properties hides this displacement.
 */

static const unsigned char propertyTable[1 + 256] = {
    0,                                                 /* EOF  */
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,  /* 0x00 */
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,  /* 0x10 */
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,  /* 0x20 */
    D, D, D, D, D, D, D, D, D, D, 0, 0, 0, 0, 0, 0,  /* 0x30 0 - 9 */
    0, U, U, U, U, U, U, U, U, U, U, U, U, U, U, U,  /* 0x40 @ A - O */
    U, U, U, U, U, U, U, U, U, U, U, 0, 0, 0, 0, 0,  /* 0x50 P - Z */
    0, L, L, L, L, L, L, L, L, L, L, L, L, L, L, L,  /* 0x60 ` a - o */
    L, L, L, L, L, L, L, L, L, L, L, 0, 0, 0, 0, 0,  /* 0x70 p - z */
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,  /* 0x80 */
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,  /* 0x90 */
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,  /* 0xA0 */
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,  /* 0xB0 */
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,  /* 0xC0 */
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,  /* 0xD0 */
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,  /* 0xE0 */
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0   /* 0xF0 */
};

#undef D
#undef L
#undef U

#define Properties(ch) (propertyTable[(ch) + 1])

/* Exported entries */

bool isdigit(int ch)
{
    return ((Properties(ch) & DigitBit) != 0);
}

bool islower(int ch)
{
    return ((Properties(ch) & LowerBit) != 0);
}

bool isupper(int ch)
{
    return ((Properties(ch) & UpperBit) != 0);
}

bool isalpha(int ch)
{
    return ((Properties(ch) & AlphaMask) != 0);
}

bool isalnum(int ch)
{
    return ((Properties(ch) & AlnumMask) != 0);
}
