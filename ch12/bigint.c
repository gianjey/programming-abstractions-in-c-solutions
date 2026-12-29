/*
 * File: bigint.c
 * --------------
 * Chapter 12 -- support module for exercises 9 and 10.
 * This file implements the bigint.h interface with the data
 * structure described in the chapter: a linked list with one
 * decimal digit per cell, units digit first.  The code was written
 * for this repository; exercise 11 replaces it with a more compact
 * representation.
 */

#include <stdio.h>
#include <ctype.h>
#include "genlib.h"
#include "strlib.h"
#include "bigint.h"

/*
 * Type: bigIntCDT
 * ---------------
 * A bigIntADT is either NULL, which stands for 0, or a cell holding
 * a digit d and a bigIntADT n, which stands for 10 * n + d.
 */

struct bigIntCDT {
    int finalDigit;
    bigIntADT leadingDigits;
};

/* Private function prototypes */

static bigIntADT AddWithCarry(bigIntADT n1, bigIntADT n2, int carry);
static bigIntADT MultiplyByDigit(bigIntADT n, int digit, int carry);
static bigIntADT DigitCons(bigIntADT n, int digit);
static bigIntADT LeadingDigits(bigIntADT n);
static int FinalDigit(bigIntADT n);

/* Exported entries */

bigIntADT NewBigInt(int i)
{
    if (i < 0) Error("NewBigInt: negative integers are not supported");
    if (i == 0) return (NULL);
    return (DigitCons(NewBigInt(i / 10), i % 10));
}

/*
 * Implementation notes: StringToBigInt
 * ------------------------------------
 * The value of a string of digits is 10 times the value of all the
 * digits but the last, plus the last digit.  The empty string is
 * given the value 0.
 */

bigIntADT StringToBigInt(string str)
{
    int len;
    char ch;

    len = StringLength(str);
    if (len == 0) return (NULL);
    ch = str[len - 1];
    if (!isdigit((unsigned char) ch)) {
        Error("StringToBigInt: illegal digit %c", ch);
    }
    return (DigitCons(StringToBigInt(SubString(str, 0, len - 2)),
                      ch - '0'));
}

string BigIntToString(bigIntADT n)
{
    string last;

    last = CharToString(FinalDigit(n) + '0');
    if (LeadingDigits(n) == NULL) return (last);
    return (Concat(BigIntToString(LeadingDigits(n)), last));
}

bigIntADT AddBigInt(bigIntADT n1, bigIntADT n2)
{
    return (AddWithCarry(n1, n2, 0));
}

/*
 * Implementation notes: MultiplyBigInt
 * ------------------------------------
 * If d is the final digit of n1 and m the number formed by its
 * leading digits, then n1 * n2 = d * n2 + 10 * (m * n2).
 */

bigIntADT MultiplyBigInt(bigIntADT n1, bigIntADT n2)
{
    if (n1 == NULL) return (NULL);
    return (AddBigInt(MultiplyByDigit(n2, FinalDigit(n1), 0),
                      DigitCons(MultiplyBigInt(LeadingDigits(n1), n2),
                                0)));
}

/* Private functions */

/*
 * Function: AddWithCarry
 * Usage: n = AddWithCarry(n1, n2, carry);
 * ---------------------------------------
 * Returns n1 + n2 + carry.  The final digit of the result comes
 * from the sum of the two final digits and the carry; whatever
 * exceeds 9 is carried into the sum of the leading digits.
 */

static bigIntADT AddWithCarry(bigIntADT n1, bigIntADT n2, int carry)
{
    int sum;

    if (n1 == NULL && n2 == NULL && carry == 0) return (NULL);
    sum = FinalDigit(n1) + FinalDigit(n2) + carry;
    return (DigitCons(AddWithCarry(LeadingDigits(n1),
                                   LeadingDigits(n2), sum / 10),
                      sum % 10));
}

/*
 * Function: MultiplyByDigit
 * Usage: n = MultiplyByDigit(n, digit, carry);
 * --------------------------------------------
 * Returns n * digit + carry, where digit is between 0 and 9.
 */

static bigIntADT MultiplyByDigit(bigIntADT n, int digit, int carry)
{
    int product;

    if (n == NULL) return (NewBigInt(carry));
    product = FinalDigit(n) * digit + carry;
    return (DigitCons(MultiplyByDigit(LeadingDigits(n), digit,
                                      product / 10),
                      product % 10));
}

/*
 * Function: DigitCons
 * Usage: n = DigitCons(leadingDigits, finalDigit);
 * ------------------------------------------------
 * Returns the number 10 * leadingDigits + finalDigit.  A zero is
 * never attached to the number 0, so that no value ever has
 * leading zeros and 0 is always represented by NULL.
 */

static bigIntADT DigitCons(bigIntADT n, int digit)
{
    bigIntADT cell;

    if (n == NULL && digit == 0) return (NULL);
    cell = New(bigIntADT);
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

static bigIntADT LeadingDigits(bigIntADT n)
{
    return ((n == NULL) ? NULL : n->leadingDigits);
}

static int FinalDigit(bigIntADT n)
{
    return ((n == NULL) ? 0 : n->finalDigit);
}
