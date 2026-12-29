/*
 * File: bigint.h
 * --------------
 * Exercise 14.2: integers of arbitrary size for the extended-
 * precision interpreter.  The type name and the functions
 * NewBigInt, StringToBigInt, BigIntToString, AddBigInt and
 * MultiplyBigInt follow the bigint.h interface of chapter 12 of the
 * book.  That interface handles only nonnegative numbers and only
 * addition and multiplication; because the interpreter also has the
 * operators - and /, this version adds signed values,
 * SubtractBigInt, DivideBigInt and BigIntIsZero.  The implementation
 * was written for this repository.
 *
 * Values of type bigintADT are immutable: every function returns a
 * new value and never changes its arguments.
 */

#ifndef _bigint_h
#define _bigint_h

#include "genlib.h"

/*
 * Type: bigintADT
 * ---------------
 * Abstract type of an integer of arbitrary size.
 */

typedef struct bigintCDT *bigintADT;

/*
 * Function: NewBigInt
 * Usage: n = NewBigInt(i);
 * ------------------------
 * This function creates a bigintADT with the value i.
 */

bigintADT NewBigInt(int i);

/*
 * Functions: StringToBigInt, BigIntToString
 * Usage: n = StringToBigInt(str);
 *        str = BigIntToString(n);
 * -----------------------------------------
 * These functions convert between strings of decimal digits
 * (with an optional leading minus sign) and bigintADT values.
 * StringToBigInt calls Error if str is not such a string.
 */

bigintADT StringToBigInt(string str);
string BigIntToString(bigintADT n);

/*
 * Functions: AddBigInt, SubtractBigInt, MultiplyBigInt
 * Usage: n = AddBigInt(n1, n2);
 *        n = SubtractBigInt(n1, n2);
 *        n = MultiplyBigInt(n1, n2);
 * ----------------------------------------------------
 * These functions return n1 + n2, n1 - n2 and n1 * n2.
 */

bigintADT AddBigInt(bigintADT n1, bigintADT n2);
bigintADT SubtractBigInt(bigintADT n1, bigintADT n2);
bigintADT MultiplyBigInt(bigintADT n1, bigintADT n2);

/*
 * Function: DivideBigInt
 * Usage: n = DivideBigInt(n1, n2);
 * --------------------------------
 * This function returns the quotient n1 / n2 with the fraction
 * discarded (truncation toward zero, as for int in C).  It calls
 * Error if n2 is zero.
 */

bigintADT DivideBigInt(bigintADT n1, bigintADT n2);

/*
 * Function: BigIntIsZero
 * Usage: if (BigIntIsZero(n)) . . .
 * ---------------------------------
 * This function returns TRUE if n is zero.
 */

bool BigIntIsZero(bigintADT n);

#endif
