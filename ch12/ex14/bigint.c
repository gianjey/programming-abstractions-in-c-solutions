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
 * decimal digit per cell, units digit first.  That list represents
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
 * A list of decimal digits representing a nonnegative integer.  It
 * is either NULL, which stands for 0, or a cell holding a digit d
 * and a digitListT n, which stands for 10 * n + d.  Lists never
 * have leading zeros (the last cell never holds 0) and, like the
 * values they are part of, are never modified once built.
 */

typedef struct digitCellT {
    int finalDigit;
    struct digitCellT *leadingDigits;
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
static digitListT DigitCons(digitListT n, int digit);
static digitListT LeadingDigits(digitListT n);
static int FinalDigit(digitListT n);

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
 * Function: UnsignedToDigits
 * Usage: digits = UnsignedToDigits(u);
 * ------------------------------------
 * Returns the list of the decimal digits of u.
 */

static digitListT UnsignedToDigits(unsigned u)
{
    if (u == 0) return (NULL);
    return (DigitCons(UnsignedToDigits(u / 10), u % 10));
}

/*
 * Function: StringToDigits
 * Usage: digits = StringToDigits(str);
 * ------------------------------------
 * Converts a string made only of digits into a digit list.  The
 * empty string has the value 0; the value of any other string is
 * 10 times the value of all its characters but the last, plus the
 * last digit.  Leading zeros in the string are dropped by DigitCons.
 */

static digitListT StringToDigits(string str)
{
    int len;
    char ch;

    len = StringLength(str);
    if (len == 0) return (NULL);
    ch = str[len - 1];
    if (!isdigit((unsigned char) ch)) {
        Error("StringToBigInt: illegal digit %c", ch);
    }
    return (DigitCons(StringToDigits(SubString(str, 0, len - 2)),
                      ch - '0'));
}

/*
 * Function: DigitsToString
 * Usage: str = DigitsToString(digits);
 * ------------------------------------
 * Returns the decimal representation of a digit list.  The empty
 * list is displayed as 0.
 */

static string DigitsToString(digitListT n)
{
    string last;

    last = CharToString(FinalDigit(n) + '0');
    if (LeadingDigits(n) == NULL) return (last);
    return (Concat(DigitsToString(LeadingDigits(n)), last));
}

/*
 * Function: AddDigits
 * Usage: sum = AddDigits(n1, n2, carry);
 * --------------------------------------
 * Returns n1 + n2 + carry, where carry is 0 or 1.  The final digit
 * of the result comes from the sum of the two final digits and the
 * carry; a sum of 10 or more produces a carry into the sum of the
 * leading digits, which is computed recursively.
 */

static digitListT AddDigits(digitListT n1, digitListT n2, int carry)
{
    int sum;

    if (n1 == NULL && n2 == NULL && carry == 0) return (NULL);
    sum = FinalDigit(n1) + FinalDigit(n2) + carry;
    return (DigitCons(AddDigits(LeadingDigits(n1), LeadingDigits(n2),
                                sum / 10),
                      sum % 10));
}

/*
 * Function: SubtractDigits
 * Usage: diff = SubtractDigits(n1, n2, borrow);
 * ---------------------------------------------
 * Returns n1 - n2 - borrow, where borrow is 0 or 1.  The caller
 * must guarantee that the result is not negative.  The function
 * follows the pencil-and-paper method: the final digit of n2 and
 * the borrow are taken away from the final digit of n1; if that
 * gives a negative digit, 10 is added to it and 1 is borrowed from
 * the leading digits, whose difference is computed recursively.
 * When nothing is left to subtract, the rest of n1 is the answer
 * and is shared rather than copied.  A difference shorter than n1
 * would end with zeros; DigitCons removes them.
 */

static digitListT SubtractDigits(digitListT n1, digitListT n2,
                                 int borrow)
{
    int diff;

    if (n2 == NULL && borrow == 0) return (n1);
    if (n1 == NULL) Error("SubtractDigits: negative result");
    diff = FinalDigit(n1) - FinalDigit(n2) - borrow;
    borrow = 0;
    if (diff < 0) {
        diff += 10;
        borrow = 1;
    }
    return (DigitCons(SubtractDigits(LeadingDigits(n1),
                                     LeadingDigits(n2), borrow),
                      diff));
}

/*
 * Function: MultiplyDigits
 * Usage: product = MultiplyDigits(n1, n2);
 * ----------------------------------------
 * Returns n1 * n2.  If d is the final digit of n1 and m the number
 * formed by its leading digits, n1 * n2 = d * n2 + 10 * (m * n2);
 * the multiplication by 10 is the addition of a 0 digit in front
 * of the list.
 */

static digitListT MultiplyDigits(digitListT n1, digitListT n2)
{
    if (n1 == NULL) return (NULL);
    return (AddDigits(MultiplyByDigit(n2, FinalDigit(n1), 0),
                      DigitCons(MultiplyDigits(LeadingDigits(n1), n2),
                                0),
                      0));
}

/*
 * Function: MultiplyByDigit
 * Usage: product = MultiplyByDigit(n, digit, carry);
 * --------------------------------------------------
 * Returns n * digit + carry, where digit and carry are both
 * between 0 and 9.
 */

static digitListT MultiplyByDigit(digitListT n, int digit, int carry)
{
    int product;

    if (n == NULL) return (DigitCons(NULL, carry));
    product = FinalDigit(n) * digit + carry;
    return (DigitCons(MultiplyByDigit(LeadingDigits(n), digit,
                                      product / 10),
                      product % 10));
}

/*
 * Function: CompareDigits
 * Usage: cmp = CompareDigits(n1, n2);
 * -----------------------------------
 * Compares two nonnegative numbers and returns -1, 0 or +1 when n1
 * is less than, equal to or greater than n2.  The most significant
 * digits matter most, and they are at the far end of the lists, so
 * the leading digits are compared first (recursively); the final
 * digits are looked at only if the leading parts are equal.  When
 * one list is shorter, FinalDigit and LeadingDigits supply zeros
 * for its missing digits.
 */

static int CompareDigits(digitListT n1, digitListT n2)
{
    int cmp;

    if (n1 == NULL && n2 == NULL) return (0);
    cmp = CompareDigits(LeadingDigits(n1), LeadingDigits(n2));
    if (cmp != 0) return (cmp);
    if (FinalDigit(n1) < FinalDigit(n2)) return (-1);
    if (FinalDigit(n1) > FinalDigit(n2)) return (+1);
    return (0);
}

/*
 * Function: DivideDigits
 * Usage: quotient = DivideDigits(n1, n2, &remainder);
 * ---------------------------------------------------
 * Divides n1 by n2, which must not be zero, and returns the
 * quotient; the remainder is stored in the variable to which the
 * last argument points.  This is long division, stated recursively.
 * Write n1 as 10 * m + d, where d is its final digit and m the
 * number formed by its leading digits.  Suppose the recursive call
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
 * quotient is 10 * q + k: the quotient of the leading digits with
 * the new digit k attached.  The simple case is n1 = 0, for which
 * quotient and remainder are both 0.
 */

static digitListT DivideDigits(digitListT n1, digitListT n2,
                               digitListT *remainder)
{
    digitListT quotient, rest;
    int k;

    if (n1 == NULL) {
        *remainder = NULL;
        return (NULL);
    }
    quotient = DivideDigits(LeadingDigits(n1), n2, &rest);
    rest = DigitCons(rest, FinalDigit(n1));
    k = 0;
    while (CompareDigits(rest, n2) >= 0) {
        rest = SubtractDigits(rest, n2, 0);
        k++;
    }
    *remainder = rest;
    return (DigitCons(quotient, k));
}

/*
 * Function: DigitCons
 * Usage: n = DigitCons(leadingDigits, finalDigit);
 * ------------------------------------------------
 * Returns the number 10 * leadingDigits + finalDigit.  A zero is
 * never attached to the number 0: this is what guarantees that
 * lists have no leading zeros and that 0 is always NULL.
 */

static digitListT DigitCons(digitListT n, int digit)
{
    digitListT cell;

    if (n == NULL && digit == 0) return (NULL);
    cell = New(digitListT);
    cell->finalDigit = digit;
    cell->leadingDigits = n;
    return (cell);
}

/*
 * Functions: LeadingDigits, FinalDigit
 * Usage: prefix = LeadingDigits(n);
 *        last = FinalDigit(n);
 * ------------------------------------
 * These functions return n / 10 and n % 10.  They accept NULL,
 * whose leading digits and final digit are both zero.
 */

static digitListT LeadingDigits(digitListT n)
{
    return ((n == NULL) ? NULL : n->leadingDigits);
}

static int FinalDigit(digitListT n)
{
    return ((n == NULL) ? 0 : n->finalDigit);
}
