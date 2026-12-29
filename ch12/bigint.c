/*
 * File: bigint.c
 * --------------
 * Chapter 12 -- support module for exercises 9 and 10.
 * This file implements the bigint.h interface.  As in the chapter,
 * a number is a linked list with one decimal digit per cell, units
 * digit first; the code was written for this repository.  Exercise
 * 11 replaces it with a more compact representation.
 */

#include <stdio.h>
#include <ctype.h>
#include "genlib.h"
#include "strlib.h"
#include "bigint.h"

/*
 * Constant: Radix
 * ---------------
 * The base in which the cells count: each one holds a value from 0
 * to Radix - 1.
 */

#define Radix 10

/*
 * Type: bigIntCDT
 * ---------------
 * The number 0 is the NULL pointer.  Any other number is a pointer
 * to a cell whose value is low + Radix * (the number rest).  The
 * cell at the far end of the chain, which holds the most
 * significant digit, never holds 0; Cell is the only function that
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
 * The first loop finds the weight of the leading digit of i, the
 * largest power of Radix that is not greater than i.  The second
 * one extracts the digits from the leading one down, so that each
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
 * Reading the string from the left, every character is a digit of
 * lower order than all those before it, so it goes in front of the
 * chain.  Zeros at the beginning of the string leave no cell.
 */

bigIntADT StringToBigInt(string str)
{
    bigIntADT result;
    int i;

    CheckDigits(str);
    result = NULL;
    for (i = 0; str[i] != '\0'; i++) {
        result = Cell(str[i] - '0', result);
    }
    return (result);
}

/*
 * Implementation notes: BigIntToString
 * ------------------------------------
 * The number of cells is the number of characters.  The cells are
 * visited from the units up, so the buffer is filled backwards.
 */

string BigIntToString(bigIntADT n)
{
    bigIntADT cp;
    string buffer;
    int length;

    if (n == NULL) return (CopyString("0"));
    length = 0;
    for (cp = n; cp != NULL; cp = cp->rest) length++;
    buffer = GetBlock(length + 1);
    buffer[length] = '\0';
    for (cp = n; cp != NULL; cp = cp->rest) {
        buffer[--length] = (char) ('0' + cp->low);
    }
    return (buffer);
}

bigIntADT AddBigInt(bigIntADT n1, bigIntADT n2)
{
    return (Sum(n1, n2, 0));
}

/*
 * Implementation notes: MultiplyBigInt
 * ------------------------------------
 * A product with a zero factor is zero.  Otherwise n1 is its low
 * digit plus Radix times the rest of it, so the product is n2
 * times that digit, plus the product of n2 and the rest of n1
 * moved up one position by a cell holding 0.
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
 * other case the low digits that exist are added to the carry; the
 * units of that total are the low digit of the result and its tens
 * are the carry for the sum of the remaining cells.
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
 * Returns n * factor + carry, where factor and carry are between 0
 * and Radix - 1.  Each cell is multiplied in turn and what exceeds
 * one digit moves on to the next cell; past the last cell only the
 * carry is left.  If factor is 0 every digit comes out as 0 and
 * Cell reduces the result to NULL.
 */

static bigIntADT Scale(bigIntADT n, int factor, int carry)
{
    int total;

    if (n == NULL) return (Cell(carry, NULL));
    total = n->low * factor + carry;
    return (Cell(total % Radix, Scale(n->rest, factor, total / Radix)));
}
