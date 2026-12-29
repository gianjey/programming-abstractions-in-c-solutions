/*
 * File: bigint.h
 * --------------
 * Chapter 12, programming exercise 11.
 * This interface provides nonnegative integers of unlimited size.
 * It is the same interface used in exercises 9 and 10 (the one of
 * Figure 12-3 of the book): no negative numbers, and no operations
 * other than addition and multiplication.  What changes in this
 * exercise is the implementation, which stores three decimal digits
 * in each list cell instead of one.
 */

#ifndef _bigint_h
#define _bigint_h

#include "genlib.h"

/*
 * Type: bigIntADT
 * ---------------
 * The abstract type of a nonnegative integer of arbitrary size.
 * Values of this type are immutable.
 */

typedef struct bigIntCDT *bigIntADT;

/*
 * Function: NewBigInt
 * Usage: n = NewBigInt(i);
 * ------------------------
 * Returns a bigIntADT whose value is the nonnegative integer i.
 */

bigIntADT NewBigInt(int i);

/*
 * Functions: StringToBigInt, BigIntToString
 * Usage: n = StringToBigInt(str);
 *        str = BigIntToString(n);
 * -----------------------------------------
 * These functions convert a string of decimal digits into a
 * bigIntADT and a bigIntADT into a string of decimal digits.
 */

bigIntADT StringToBigInt(string str);
string BigIntToString(bigIntADT n);

/*
 * Function: AddBigInt
 * Usage: n = AddBigInt(n1, n2);
 * -----------------------------
 * Returns a new bigIntADT whose value is n1 + n2.
 */

bigIntADT AddBigInt(bigIntADT n1, bigIntADT n2);

/*
 * Function: MultiplyBigInt
 * Usage: n = MultiplyBigInt(n1, n2);
 * ----------------------------------
 * Returns a new bigIntADT whose value is n1 * n2.
 */

bigIntADT MultiplyBigInt(bigIntADT n1, bigIntADT n2);

#endif
