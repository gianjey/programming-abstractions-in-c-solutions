/*
 * File: bigint.h
 * --------------
 * Chapter 12, programming exercise 13.
 * This interface provides integers of unlimited size.  It is the
 * signed version of bigint.h developed in exercise 12 (itself an
 * extension of Figure 12-3 of the book: negative integers and
 * subtraction) with one more function, CompareBigInt.
 */

#ifndef _bigint_h
#define _bigint_h

#include "genlib.h"

/*
 * Type: bigIntADT
 * ---------------
 * The abstract type of an integer of arbitrary size, which may be
 * positive, negative or zero.  Values of this type are immutable.
 */

typedef struct bigIntCDT *bigIntADT;

/*
 * Function: NewBigInt
 * Usage: n = NewBigInt(i);
 * ------------------------
 * Returns a bigIntADT whose value is the integer i, which may be
 * negative.
 */

bigIntADT NewBigInt(int i);

/*
 * Functions: StringToBigInt, BigIntToString
 * Usage: n = StringToBigInt(str);
 *        str = BigIntToString(n);
 * -----------------------------------------
 * These functions convert between strings and values of type
 * bigIntADT.  The string accepted by StringToBigInt consists of an
 * optional sign (- or +) followed by one or more decimal digits;
 * anything else is an error.  BigIntToString produces a minus sign
 * in front of negative numbers and no sign otherwise; zero is
 * always written as 0.
 */

bigIntADT StringToBigInt(string str);
string BigIntToString(bigIntADT n);

/*
 * Functions: AddBigInt, SubtractBigInt, MultiplyBigInt
 * Usage: n = AddBigInt(n1, n2);
 *        n = SubtractBigInt(n1, n2);
 *        n = MultiplyBigInt(n1, n2);
 * ----------------------------------------------------
 * These functions return a new bigIntADT whose value is the sum
 * n1 + n2, the difference n1 - n2 and the product n1 * n2,
 * respectively.  The arguments may have any sign.
 */

bigIntADT AddBigInt(bigIntADT n1, bigIntADT n2);
bigIntADT SubtractBigInt(bigIntADT n1, bigIntADT n2);
bigIntADT MultiplyBigInt(bigIntADT n1, bigIntADT n2);

/*
 * Function: CompareBigInt
 * Usage: if (CompareBigInt(n1, n2) < 0) . . .
 * -------------------------------------------
 * Compares two integers and returns -1 if n1 is less than n2, 0 if
 * they are equal, and +1 if n1 is greater than n2.
 */

int CompareBigInt(bigIntADT n1, bigIntADT n2);

#endif
