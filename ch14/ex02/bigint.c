/*
 * File: bigint.c
 * --------------
 * Exercise 14.2: this file implements the bigint.h interface.
 */

#include <stdio.h>
#include <ctype.h>
#include "genlib.h"
#include "strlib.h"
#include "bigint.h"

/*
 * Type: bigintCDT
 * ---------------
 * A number is stored as a sign and a magnitude.  The magnitude is
 * a dynamic array of decimal digits (values 0 to 9), least
 * significant digit first, with no leading zeros; ndigits is the
 * number of digits.  Zero has ndigits equal to 0 and is never
 * negative.
 */

struct bigintCDT {
    bool negative;
    int ndigits;
    char *digits;
};

/* Private function prototypes */

static bigintADT NewMagnitude(int size);
static void Normalize(bigintADT n);
static int CompareMagnitudes(char *d1, int n1, char *d2, int n2);
static bigintADT AddMagnitudes(bigintADT n1, bigintADT n2);
static bigintADT SubtractMagnitudes(bigintADT n1, bigintADT n2);
static bigintADT AddSigned(bigintADT n1, bigintADT n2, bool negate2);

/* Exported entries */

bigintADT NewBigInt(int i)
{
    bigintADT n;
    long long value;

    n = NewMagnitude(3 * sizeof (int) + 1);
    value = i;
    if (value < 0) {
        n->negative = TRUE;
        value = -value;
    }
    n->ndigits = 0;
    while (value > 0) {
        n->digits[n->ndigits++] = value % 10;
        value /= 10;
    }
    return (n);
}

bigintADT StringToBigInt(string str)
{
    bigintADT n;
    int i, len, start;

    len = StringLength(str);
    start = (str[0] == '-') ? 1 : 0;
    if (len == start) Error("Illegal number \"%s\"", str);
    n = NewMagnitude(len - start);
    for (i = start; i < len; i++) {
        if (!isdigit((unsigned char) str[i])) {
            Error("Illegal number \"%s\"", str);
        }
        n->digits[len - 1 - i] = str[i] - '0';
    }
    n->negative = (start == 1);
    Normalize(n);
    return (n);
}

string BigIntToString(bigintADT n)
{
    string str;
    int i, pos;

    if (n->ndigits == 0) return (CopyString("0"));
    str = GetBlock(n->ndigits + 2);
    pos = 0;
    if (n->negative) str[pos++] = '-';
    for (i = n->ndigits - 1; i >= 0; i--) {
        str[pos++] = n->digits[i] + '0';
    }
    str[pos] = '\0';
    return (str);
}

bigintADT AddBigInt(bigintADT n1, bigintADT n2)
{
    return (AddSigned(n1, n2, FALSE));
}

bigintADT SubtractBigInt(bigintADT n1, bigintADT n2)
{
    return (AddSigned(n1, n2, TRUE));
}

/*
 * Implementation notes: MultiplyBigInt
 * ------------------------------------
 * This is the method taught in school: each digit of n1 is
 * multiplied by each digit of n2 and the product is added, with
 * its carry, at the position given by the sum of the two indices.
 */

bigintADT MultiplyBigInt(bigintADT n1, bigintADT n2)
{
    bigintADT result;
    int i, j, carry, t;

    result = NewMagnitude(n1->ndigits + n2->ndigits);
    for (i = 0; i < result->ndigits; i++) {
        result->digits[i] = 0;
    }
    for (i = 0; i < n1->ndigits; i++) {
        carry = 0;
        for (j = 0; j < n2->ndigits; j++) {
            t = result->digits[i + j] + n1->digits[i] * n2->digits[j] + carry;
            result->digits[i + j] = t % 10;
            carry = t / 10;
        }
        result->digits[i + n2->ndigits] = carry;
    }
    result->negative = (n1->negative != n2->negative);
    Normalize(result);
    return (result);
}

/*
 * Implementation notes: DivideBigInt
 * ----------------------------------
 * This is long division.  The digits of n1 are brought down one at
 * a time, from the most significant, into a running remainder; the
 * quotient digit is the number of times the divisor can be
 * subtracted from that remainder.  The remainder is kept in rem,
 * least significant digit first, like the other magnitudes.
 */

bigintADT DivideBigInt(bigintADT n1, bigintADT n2)
{
    bigintADT result;
    char *rem;
    int i, j, nrem, count, borrow, t;

    if (n2->ndigits == 0) Error("Division by zero");
    result = NewMagnitude(n1->ndigits);
    rem = GetBlock(n2->ndigits + 2);
    nrem = 0;
    for (i = n1->ndigits - 1; i >= 0; i--) {
        for (j = nrem; j > 0; j--) {
            rem[j] = rem[j - 1];
        }
        rem[0] = n1->digits[i];
        nrem++;
        while (nrem > 0 && rem[nrem - 1] == 0) nrem--;
        count = 0;
        while (CompareMagnitudes(rem, nrem, n2->digits, n2->ndigits) >= 0) {
            borrow = 0;
            for (j = 0; j < nrem; j++) {
                t = rem[j] - borrow - (j < n2->ndigits ? n2->digits[j] : 0);
                borrow = (t < 0);
                if (t < 0) t += 10;
                rem[j] = t;
            }
            while (nrem > 0 && rem[nrem - 1] == 0) nrem--;
            count++;
        }
        result->digits[i] = count;
    }
    FreeBlock(rem);
    result->negative = (n1->negative != n2->negative);
    Normalize(result);
    return (result);
}

bool BigIntIsZero(bigintADT n)
{
    return (n->ndigits == 0);
}

/* Private functions */

/*
 * Function: NewMagnitude
 * Usage: n = NewMagnitude(size);
 * ------------------------------
 * This function allocates a nonnegative number with room for size
 * digits.  The digits themselves are not initialized.
 */

static bigintADT NewMagnitude(int size)
{
    bigintADT n;

    n = New(bigintADT);
    n->negative = FALSE;
    n->ndigits = size;
    n->digits = GetBlock(size > 0 ? size : 1);
    return (n);
}

/*
 * Function: Normalize
 * Usage: Normalize(n);
 * --------------------
 * This function removes the leading zeros of a number that is
 * being built and makes sure that zero is not negative.
 */

static void Normalize(bigintADT n)
{
    while (n->ndigits > 0 && n->digits[n->ndigits - 1] == 0) {
        n->ndigits--;
    }
    if (n->ndigits == 0) n->negative = FALSE;
}

/*
 * Function: CompareMagnitudes
 * Usage: sign = CompareMagnitudes(d1, n1, d2, n2);
 * ------------------------------------------------
 * This function compares two digit arrays without leading zeros
 * (d1 with n1 digits, d2 with n2 digits) and returns a negative
 * number, zero or a positive number according to whether the first
 * is less than, equal to or greater than the second.
 */

static int CompareMagnitudes(char *d1, int n1, char *d2, int n2)
{
    int i;

    if (n1 != n2) return (n1 - n2);
    for (i = n1 - 1; i >= 0; i--) {
        if (d1[i] != d2[i]) return (d1[i] - d2[i]);
    }
    return (0);
}

/*
 * Function: AddMagnitudes
 * Usage: n = AddMagnitudes(n1, n2);
 * ---------------------------------
 * This function returns |n1| + |n2| as a nonnegative number.
 */

static bigintADT AddMagnitudes(bigintADT n1, bigintADT n2)
{
    bigintADT result;
    int i, size, carry, t;

    size = (n1->ndigits > n2->ndigits) ? n1->ndigits : n2->ndigits;
    result = NewMagnitude(size + 1);
    carry = 0;
    for (i = 0; i <= size; i++) {
        t = carry;
        if (i < n1->ndigits) t += n1->digits[i];
        if (i < n2->ndigits) t += n2->digits[i];
        result->digits[i] = t % 10;
        carry = t / 10;
    }
    Normalize(result);
    return (result);
}

/*
 * Function: SubtractMagnitudes
 * Usage: n = SubtractMagnitudes(n1, n2);
 * --------------------------------------
 * This function returns |n1| - |n2| as a nonnegative number.  The
 * caller guarantees that |n1| is not smaller than |n2|.
 */

static bigintADT SubtractMagnitudes(bigintADT n1, bigintADT n2)
{
    bigintADT result;
    int i, borrow, t;

    result = NewMagnitude(n1->ndigits);
    borrow = 0;
    for (i = 0; i < n1->ndigits; i++) {
        t = n1->digits[i] - borrow;
        if (i < n2->ndigits) t -= n2->digits[i];
        borrow = (t < 0);
        if (t < 0) t += 10;
        result->digits[i] = t;
    }
    Normalize(result);
    return (result);
}

/*
 * Function: AddSigned
 * Usage: n = AddSigned(n1, n2, negate2);
 * --------------------------------------
 * This function returns n1 + n2, or n1 - n2 when negate2 is TRUE.
 * Numbers of the same sign have their magnitudes added; otherwise
 * the smaller magnitude is subtracted from the larger and the
 * result takes the sign of the larger.
 */

static bigintADT AddSigned(bigintADT n1, bigintADT n2, bool negate2)
{
    bigintADT result;
    bool negative2;

    negative2 = (n2->negative != negate2);
    if (n1->negative == negative2) {
        result = AddMagnitudes(n1, n2);
        result->negative = n1->negative;
    } else if (CompareMagnitudes(n1->digits, n1->ndigits,
                                 n2->digits, n2->ndigits) >= 0) {
        result = SubtractMagnitudes(n1, n2);
        result->negative = n1->negative;
    } else {
        result = SubtractMagnitudes(n2, n1);
        result->negative = negative2;
    }
    Normalize(result);
    return (result);
}
