/*
 * File: bigint.c
 * --------------
 * Chapter 12, programming exercise 14.
 * This file implements the extended bigint.h interface, in which
 * integers have a sign and can be subtracted (exercise 12),
 * compared (exercise 13) and divided (this exercise; see
 * DivideBigInt and DivideDigits).
 *
 * The digits are kept, as in the chapter, in a linked list with one
 * decimal digit per cell, units digit first (the code that handles
 * the list was written for this repository).  That list represents
 * only the absolute value; the sign is stored separately.  All the
 * arithmetic is done by private functions that work on lists of
 * digits, that is on nonnegative numbers, and the exported
 * functions decide which of them to call, and with which sign for
 * the result, by looking at the signs of their arguments.
 */

#include <stdio.h>
#include <ctype.h>
#include "genlib.h"
#include "strlib.h"
#include "bigint.h"

/*
 * Type: digitListT
 * ----------------
 * A chain of decimal digits representing a nonnegative integer.
 * The number 0 is the NULL pointer.  Any other number is a pointer
 * to a cell whose value is low + 10 * (the number rest), so the
 * units digit comes first.  The cell at the far end of the chain,
 * which holds the most significant digit, never holds 0; Cell is
 * the only function that allocates cells and it enforces this rule.
 * Cells are never changed once they are part of a number, so
 * numbers may share their high-order cells.
 */

typedef struct digitCellT {
    int low;
    struct digitCellT *rest;
} *digitListT;

/*
 * Type: bigIntCDT
 * ---------------
 * The concrete type of a bigIntADT consists of a sign, which is +1
 * or -1, and the list of the digits of the absolute value.  The
 * sign of zero is always +1, so that every integer has exactly one
 * representation.
 */

struct bigIntCDT {
    int sign;
    digitListT digits;
};

/* Private function prototypes */

static bigIntADT MakeBigInt(int sign, digitListT digits);
static digitListT Cell(int low, digitListT rest);
static digitListT UnsignedToDigits(unsigned u);
static digitListT StringToDigits(string str);
static string DigitsToString(digitListT n);
static digitListT AddDigits(digitListT n1, digitListT n2, int carry);
static digitListT SubtractDigits(digitListT n1, digitListT n2,
                                 int borrow);
static digitListT MultiplyDigits(digitListT n1, digitListT n2);
static digitListT MultiplyByDigit(digitListT n, int digit, int carry);
static int CompareDigits(digitListT n1, digitListT n2);
static digitListT DivideDigits(digitListT n1, digitListT n2,
                               digitListT *remainder);

/* Exported entries */

/*
 * Implementation notes: NewBigInt
 * -------------------------------
 * The absolute value is computed as an unsigned number, because
 * the most negative int has no positive counterpart of type int.
 */

bigIntADT NewBigInt(int i)
{
    if (i < 0) {
        return (MakeBigInt(-1, UnsignedToDigits(0u - (unsigned) i)));
    } else {
        return (MakeBigInt(+1, UnsignedToDigits((unsigned) i)));
    }
}

bigIntADT StringToBigInt(string str)
{
    int sign;

    sign = +1;
    if (str[0] == '-' || str[0] == '+') {
        if (str[0] == '-') sign = -1;
        str++;
    }
    if (str[0] == '\0') Error("StringToBigInt: no digits in the number");
    return (MakeBigInt(sign, StringToDigits(str)));
}

string BigIntToString(bigIntADT n)
{
    string str;

    str = DigitsToString(n->digits);
    if (n->sign < 0) str = Concat("-", str);
    return (str);
}

/*
 * Implementation notes: AddBigInt
 * -------------------------------
 * If the two numbers have the same sign, their absolute values are
 * added and the result keeps that sign.  If the signs differ, the
 * smaller absolute value is subtracted from the larger one and the
 * result takes the sign of the number with the larger absolute
 * value; if the absolute values are equal the sum is zero.
 */

bigIntADT AddBigInt(bigIntADT n1, bigIntADT n2)
{
    int cmp;

    if (n1->sign == n2->sign) {
        return (MakeBigInt(n1->sign,
                           AddDigits(n1->digits, n2->digits, 0)));
    }
    cmp = CompareDigits(n1->digits, n2->digits);
    if (cmp > 0) {
        return (MakeBigInt(n1->sign,
                           SubtractDigits(n1->digits, n2->digits, 0)));
    } else if (cmp < 0) {
        return (MakeBigInt(n2->sign,
                           SubtractDigits(n2->digits, n1->digits, 0)));
    } else {
        return (MakeBigInt(+1, NULL));
    }
}

/*
 * Implementation notes: SubtractBigInt
 * ------------------------------------
 * Subtracting n2 is the same as adding its opposite, which has the
 * same digits and the other sign.  Because digit lists are never
 * modified, the opposite can share the digits of n2.
 */

bigIntADT SubtractBigInt(bigIntADT n1, bigIntADT n2)
{
    return (AddBigInt(n1, MakeBigInt(-n2->sign, n2->digits)));
}

/*
 * Implementation notes: MultiplyBigInt
 * ------------------------------------
 * The absolute value of the product is the product of the absolute
 * values, and its sign is the product of the signs.
 */

bigIntADT MultiplyBigInt(bigIntADT n1, bigIntADT n2)
{
    return (MakeBigInt(n1->sign * n2->sign,
                       MultiplyDigits(n1->digits, n2->digits)));
}

/*
 * Implementation notes: CompareBigInt
 * -----------------------------------
 * A negative number is less than a nonnegative one.  When the signs
 * are the same the absolute values are compared, and for two
 * negative numbers the outcome is reversed: the one with the larger
 * absolute value is the smaller number.  Multiplying the result of
 * CompareDigits by the common sign covers both cases.
 */

int CompareBigInt(bigIntADT n1, bigIntADT n2)
{
    if (n1->sign != n2->sign) {
        return ((n1->sign < n2->sign) ? -1 : +1);
    }
    return (n1->sign * CompareDigits(n1->digits, n2->digits));
}

/*
 * Implementation notes: DivideBigInt
 * ----------------------------------
 * The quotient is truncated toward zero, so its absolute value is
 * the quotient of the absolute values, whatever the signs are; its
 * sign is the product of the signs.  The remainder that
 * DivideDigits also computes is not needed here.
 */

bigIntADT DivideBigInt(bigIntADT n1, bigIntADT n2)
{
    digitListT remainder;

    if (n2->digits == NULL) Error("DivideBigInt: division by zero");
    return (MakeBigInt(n1->sign * n2->sign,
                       DivideDigits(n1->digits, n2->digits, &remainder)));
}

/* Private functions */

/*
 * Function: MakeBigInt
 * Usage: n = MakeBigInt(sign, digits);
 * ------------------------------------
 * Allocates a bigIntADT with the given sign (+1 or -1) and absolute
 * value.  If the value is zero, the sign is forced to +1.
 */

static bigIntADT MakeBigInt(int sign, digitListT digits)
{
    bigIntADT n;

    n = New(bigIntADT);
    n->sign = (digits == NULL) ? +1 : sign;
    n->digits = digits;
    return (n);
}

/*
 * Function: Cell
 * Usage: n = Cell(low, rest);
 * ---------------------------
 * Returns the number low + 10 * rest, where low is a digit.  When
 * both parts are zero the result is the number zero itself, NULL,
 * and no cell is allocated: this is what guarantees that chains
 * have no leading zeros and that 0 is always NULL.
 */

static digitListT Cell(int low, digitListT rest)
{
    digitListT cp;

    if (rest == NULL && low == 0) return (NULL);
    cp = New(digitListT);
    cp->rest = rest;
    cp->low = low;
    return (cp);
}

/*
 * Function: UnsignedToDigits
 * Usage: digits = UnsignedToDigits(u);
 * ------------------------------------
 * Returns the chain of the decimal digits of u.  The first loop
 * finds the weight of the leading digit, the largest power of 10
 * that is not greater than u.  The second one extracts the digits
 * from the leading one down, so that each of them goes in front of
 * the chain built so far.
 */

static digitListT UnsignedToDigits(unsigned u)
{
    digitListT result;
    unsigned weight;

    weight = 1;
    while (u / weight >= 10) weight *= 10;
    result = NULL;
    while (weight > 0) {
        result = Cell((int) (u / weight % 10), result);
        weight /= 10;
    }
    return (result);
}

/*
 * Function: StringToDigits
 * Usage: digits = StringToDigits(str);
 * ------------------------------------
 * Converts a string made only of digits into a chain of digits; any
 * other character is an error (when there are several, the one
 * reported is the last one in the string).  Reading the string from
 * the left, every character is a digit of lower order than all
 * those before it, so it goes in front of the chain.  Zeros at the
 * beginning of the string leave no cell, and the empty string has
 * the value 0.
 */

static digitListT StringToDigits(string str)
{
    digitListT result;
    int i;

    for (i = StringLength(str) - 1; i >= 0; i--) {
        if (!isdigit((unsigned char) str[i])) {
            Error("StringToBigInt: '%c' is not a decimal digit", str[i]);
        }
    }
    result = NULL;
    for (i = 0; str[i] != '\0'; i++) {
        result = Cell(str[i] - '0', result);
    }
    return (result);
}

/*
 * Function: DigitsToString
 * Usage: str = DigitsToString(digits);
 * ------------------------------------
 * Returns the decimal representation of a chain of digits; the
 * empty chain is displayed as 0.  The number of cells is the number
 * of characters.  The cells are visited from the units up, so the
 * buffer is filled backwards.
 */

static string DigitsToString(digitListT n)
{
    digitListT cp;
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

/*
 * Function: AddDigits
 * Usage: sum = AddDigits(n1, n2, carry);
 * --------------------------------------
 * Returns n1 + n2 + carry, where carry is 0 or 1.  If there is no
 * carry and one of the numbers has no more cells, the answer is
 * what remains of the other, which is shared rather than copied.
 * In every other case the low digits that exist are added to the
 * carry; the units of that total are the low digit of the result
 * and its tens are the carry for the sum of the remaining cells,
 * which is computed recursively.
 */

static digitListT AddDigits(digitListT n1, digitListT n2, int carry)
{
    int total;

    if (carry == 0) {
        if (n1 == NULL) return (n2);
        if (n2 == NULL) return (n1);
    }
    total = carry;
    if (n1 != NULL) {
        total += n1->low;
        n1 = n1->rest;
    }
    if (n2 != NULL) {
        total += n2->low;
        n2 = n2->rest;
    }
    return (Cell(total % 10, AddDigits(n1, n2, total / 10)));
}

/*
 * Function: SubtractDigits
 * Usage: diff = SubtractDigits(n1, n2, borrow);
 * ---------------------------------------------
 * Returns n1 - n2 - borrow, where borrow is 0 or 1.  The caller
 * must guarantee that the result is not negative.  The function
 * follows the pencil-and-paper method: the low digit of n2 (if n2
 * still has one) and the borrow are taken away from the low digit
 * of n1; if that gives a negative digit, 10 is added to it and 1 is
 * borrowed from the remaining cells, whose difference is computed
 * recursively.  When nothing is left to subtract, the rest of n1 is
 * the answer and is shared rather than copied.  A difference
 * shorter than n1 would end with zeros; Cell removes them.
 */

static digitListT SubtractDigits(digitListT n1, digitListT n2,
                                 int borrow)
{
    int diff;

    if (n2 == NULL && borrow == 0) return (n1);
    if (n1 == NULL) Error("SubtractDigits: negative result");
    diff = n1->low - borrow;
    if (n2 != NULL) {
        diff -= n2->low;
        n2 = n2->rest;
    }
    borrow = (diff < 0) ? 1 : 0;
    return (Cell(diff + 10 * borrow,
                 SubtractDigits(n1->rest, n2, borrow)));
}

/*
 * Function: MultiplyDigits
 * Usage: product = MultiplyDigits(n1, n2);
 * ----------------------------------------
 * Returns n1 * n2.  A product with a zero factor is zero.
 * Otherwise n1 is its low digit plus 10 times the rest of it, so
 * the product is n2 times that digit, plus the product of n2 and
 * the rest of n1 moved up one position by a cell holding 0.
 */

static digitListT MultiplyDigits(digitListT n1, digitListT n2)
{
    digitListT upper;

    if (n1 == NULL || n2 == NULL) return (NULL);
    upper = MultiplyDigits(n1->rest, n2);
    return (AddDigits(MultiplyByDigit(n2, n1->low, 0),
                      Cell(0, upper), 0));
}

/*
 * Function: MultiplyByDigit
 * Usage: product = MultiplyByDigit(n, digit, carry);
 * --------------------------------------------------
 * Returns n * digit + carry, where digit and carry are both
 * between 0 and 9.  Each cell is multiplied in turn and what
 * exceeds one digit moves on to the next cell; past the last cell
 * only the carry is left.  If digit is 0 every digit of the result
 * comes out as 0 and Cell reduces it to NULL.
 */

static digitListT MultiplyByDigit(digitListT n, int digit, int carry)
{
    int total;

    if (n == NULL) return (Cell(carry, NULL));
    total = n->low * digit + carry;
    return (Cell(total % 10,
                 MultiplyByDigit(n->rest, digit, total / 10)));
}

/*
 * Function: CompareDigits
 * Usage: cmp = CompareDigits(n1, n2);
 * -----------------------------------
 * Compares two nonnegative numbers and returns -1, 0 or +1 when n1
 * is less than, equal to or greater than n2.  The most significant
 * digits matter most, and they are at the far end of the chains,
 * so the remaining cells are compared first (recursively); the low
 * digits are looked at only if the rest is equal.  When one chain
 * ends before the other, the longer one is the larger number,
 * because its remaining cells are a number that is not zero.
 */

static int CompareDigits(digitListT n1, digitListT n2)
{
    int cmp;

    if (n1 == NULL) return ((n2 == NULL) ? 0 : -1);
    if (n2 == NULL) return (+1);
    cmp = CompareDigits(n1->rest, n2->rest);
    if (cmp != 0) return (cmp);
    if (n1->low < n2->low) return (-1);
    if (n1->low > n2->low) return (+1);
    return (0);
}

/*
 * Function: DivideDigits
 * Usage: quotient = DivideDigits(n1, n2, &remainder);
 * ---------------------------------------------------
 * Divides n1 by n2, which must not be zero, and returns the
 * quotient; the remainder is stored in the variable to which the
 * last argument points.  This is long division, stated recursively.
 * Write n1 as 10 * m + d, where d is its low digit and m the
 * number formed by its other digits.  Suppose the recursive call
 * has divided m by n2, so that
 *
 *     m = q * n2 + r        with 0 <= r < n2
 *
 * Then
 *
 *     n1 = 10 * m + d = (10 * q) * n2 + (10 * r + d)
 *
 * The number t = 10 * r + d is what long division obtains by
 * "bringing down" the next digit next to the previous remainder.
 * Because r <= n2 - 1 and d <= 9, t is less than 10 * n2, so n2
 * goes into t some number k of times with k between 0 and 9, and k
 * is found by subtracting n2 from t until what is left is smaller
 * than n2.  That leftover is the remainder of n1 / n2, and the
 * quotient is 10 * q + k: the quotient of the other digits with
 * the new digit k attached.  The simple case is n1 = 0, for which
 * quotient and remainder are both 0.
 */

static digitListT DivideDigits(digitListT n1, digitListT n2,
                               digitListT *remainder)
{
    digitListT quotient, left;
    int k;

    if (n1 == NULL) {
        *remainder = NULL;
        return (NULL);
    }
    quotient = DivideDigits(n1->rest, n2, &left);
    left = Cell(n1->low, left);
    k = 0;
    while (CompareDigits(left, n2) >= 0) {
        left = SubtractDigits(left, n2, 0);
        k++;
    }
    *remainder = left;
    return (Cell(k, quotient));
}
