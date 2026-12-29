/*
 * File: bigint.c
 * --------------
 * Chapter 12, programming exercise 11.
 * This file implements the bigint.h interface with a tightly packed
 * representation: each cell of the linked list holds a group of
 * three decimal digits, that is an integer between 0 and 999,
 * instead of a single digit.  In other words the number is stored
 * in base 1000, least significant group first.
 *
 * The starting point is bigint.c in the chapter folder (the module
 * used by exercises 9 and 10).  The arithmetic there is written in
 * terms of the constant Radix, so here it only needs the new value
 * of that constant; what had to be rewritten are the conversions
 * from and to strings, because a cell no longer corresponds to one
 * character.
 */

#include <stdio.h>
#include <ctype.h>
#include "genlib.h"
#include "strlib.h"
#include "bigint.h"

/*
 * Constants
 * ---------
 * GroupDigits -- Number of decimal digits stored in one cell
 * Radix       -- 10 to the power GroupDigits: each cell holds a
 *                value from 0 to Radix - 1
 */

#define GroupDigits 3
#define Radix       1000

/*
 * Type: bigIntCDT
 * ---------------
 * The number 0 is the NULL pointer.  Any other number is a pointer
 * to a cell whose value is low + Radix * (the number rest).  The
 * integer 1,234,567,890 is therefore the chain 890 -> 567 -> 234
 * -> 1.  The cell at the far end of the chain, which holds the most
 * significant group, never holds 0; Cell is the only function that
 * allocates cells and it enforces this rule.  Cells are never
 * changed once they are part of a number, so numbers may share
 * their high-order cells.
 */

struct bigIntCDT {
    int low;
    bigIntADT rest;
};

/* Private function prototypes */

static bigIntADT Cell(int low, bigIntADT rest);
static void CheckDigits(string str);
static bigIntADT Sum(bigIntADT a, bigIntADT b, int carry);
static bigIntADT Scale(bigIntADT n, int factor, int carry);

/* Exported entries */

/*
 * Implementation notes: NewBigInt
 * -------------------------------
 * The first loop finds the weight of the leading group of i, the
 * largest power of Radix that is not greater than i.  The second
 * one extracts the groups from the leading one down, so that each
 * of them goes in front of the chain built so far.
 */

bigIntADT NewBigInt(int i)
{
    bigIntADT result;
    int weight;

    if (i < 0) Error("NewBigInt: negative integers are not supported");
    weight = 1;
    while (i / weight >= Radix) weight *= Radix;
    result = NULL;
    while (weight > 0) {
        result = Cell(i / weight % Radix, result);
        weight /= Radix;
    }
    return (result);
}

/*
 * Implementation notes: StringToBigInt
 * ------------------------------------
 * The string is cut into groups from the left.  So that all the
 * later groups have exactly three characters, the first one takes
 * what is left over: one, two or three characters, according to
 * the length of the string.  Each completed group is of lower
 * order than all those before it and goes in front of the chain;
 * groups of zeros at the beginning of the string leave no cell.
 */

bigIntADT StringToBigInt(string str)
{
    bigIntADT result;
    int i, pending, group;

    CheckDigits(str);
    result = NULL;
    group = 0;
    pending = (StringLength(str) + GroupDigits - 1) % GroupDigits + 1;
    for (i = 0; str[i] != '\0'; i++) {
        group = 10 * group + (str[i] - '0');
        if (--pending == 0) {
            result = Cell(group, result);
            group = 0;
            pending = GroupDigits;
        }
    }
    return (result);
}

/*
 * Implementation notes: BigIntToString
 * ------------------------------------
 * The buffer has room for three characters per cell and is filled
 * backwards, because the cells are visited from the least
 * significant group up.  Every group is written with all its three
 * digits, so that for example the group 7 appears as 007; this is
 * wrong only for the leading group, whose extra zeros (at most two,
 * since that group is not 0) are skipped when the result is copied
 * out of the buffer.
 */

string BigIntToString(bigIntADT n)
{
    bigIntADT cp;
    string buffer, result;
    int length, pos, k, group;

    if (n == NULL) return (CopyString("0"));
    length = 0;
    for (cp = n; cp != NULL; cp = cp->rest) length += GroupDigits;
    buffer = GetBlock(length + 1);
    buffer[length] = '\0';
    pos = length;
    for (cp = n; cp != NULL; cp = cp->rest) {
        group = cp->low;
        for (k = 0; k < GroupDigits; k++) {
            buffer[--pos] = (char) ('0' + group % 10);
            group /= 10;
        }
    }
    while (buffer[pos] == '0') pos++;
    result = CopyString(buffer + pos);
    FreeBlock(buffer);
    return (result);
}

bigIntADT AddBigInt(bigIntADT n1, bigIntADT n2)
{
    return (Sum(n1, n2, 0));
}

/*
 * Implementation notes: MultiplyBigInt
 * ------------------------------------
 * A product with a zero factor is zero.  Otherwise n1 is its low
 * group plus Radix times the rest of it, so the product is n2
 * times that group, plus the product of n2 and the rest of n1
 * moved up one position by a cell holding 0.  Compared with the
 * one-digit version, the recursion is a third as deep and each
 * level handles three digits at once.
 */

bigIntADT MultiplyBigInt(bigIntADT n1, bigIntADT n2)
{
    bigIntADT upper;

    if (n1 == NULL || n2 == NULL) return (NULL);
    upper = MultiplyBigInt(n1->rest, n2);
    return (Sum(Scale(n2, n1->low, 0), Cell(0, upper), 0));
}

/* Private functions */

/*
 * Function: Cell
 * Usage: n = Cell(low, rest);
 * ---------------------------
 * Returns the number low + Radix * rest, where low is between 0
 * and Radix - 1.  When both parts are zero the result is the number
 * zero itself, NULL, and no cell is allocated.
 */

static bigIntADT Cell(int low, bigIntADT rest)
{
    bigIntADT cp;

    if (rest == NULL && low == 0) return (NULL);
    cp = New(bigIntADT);
    cp->rest = rest;
    cp->low = low;
    return (cp);
}

/*
 * Function: CheckDigits
 * Usage: CheckDigits(str);
 * ------------------------
 * Stops the program with an error message if str contains a
 * character that is not a decimal digit.  When there are several,
 * the one reported is the last one in the string.
 */

static void CheckDigits(string str)
{
    int i;

    for (i = StringLength(str) - 1; i >= 0; i--) {
        if (!isdigit((unsigned char) str[i])) {
            Error("StringToBigInt: '%c' is not a decimal digit", str[i]);
        }
    }
}

/*
 * Function: Sum
 * Usage: n = Sum(a, b, carry);
 * ----------------------------
 * Returns a + b + carry, where carry is 0 or 1.  If there is no
 * carry and one of the numbers has no more cells, the answer is
 * what remains of the other, which is returned as it is.  In every
 * other case the low groups that exist are added to the carry; the
 * total is at most 1999, its last three digits are the low group
 * of the result and the rest is the carry for the sum of the
 * remaining cells.
 */

static bigIntADT Sum(bigIntADT a, bigIntADT b, int carry)
{
    int total;

    if (carry == 0) {
        if (a == NULL) return (b);
        if (b == NULL) return (a);
    }
    total = carry;
    if (a != NULL) {
        total += a->low;
        a = a->rest;
    }
    if (b != NULL) {
        total += b->low;
        b = b->rest;
    }
    return (Cell(total % Radix, Sum(a, b, total / Radix)));
}

/*
 * Function: Scale
 * Usage: n = Scale(n, factor, carry);
 * -----------------------------------
 * Returns n * factor + carry, where factor and carry are both less
 * than Radix.  The intermediate total is at most
 * 999 * 999 + 999 = 998,999, which fits easily in an int, and the
 * carry passed to the next cell is again less than Radix; past the
 * last cell only the carry is left.  If factor is 0 every group
 * comes out as 0 and Cell reduces the result to NULL.
 */

static bigIntADT Scale(bigIntADT n, int factor, int carry)
{
    int total;

    if (n == NULL) return (Cell(carry, NULL));
    total = n->low * factor + carry;
    return (Cell(total % Radix, Scale(n->rest, factor, total / Radix)));
}
