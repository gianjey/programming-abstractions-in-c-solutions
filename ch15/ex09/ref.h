/*
 * File: ref.h
 * -----------
 * This interface exports functions that allocate pointers to
 * values of the atomic types and functions that recover the
 * values.  It is the ref.h interface of Figure 8-6 of the book,
 * with the same functions and prototypes; only the
 * implementation is new (Chapter 15, exercise 9).
 */

#ifndef _ref_h
#define _ref_h

#include "genlib.h"

/*
 * Part 1 -- Functions that create a pointer from a value
 * ------------------------------------------------------
 * Each function copies its argument into newly allocated memory
 * and returns the address of the copy.  For example,
 * NewRefInt(17) returns a pointer to a copy of the integer 17.
 */

void *NewRefInt(int value);
void *NewRefShort(short value);
void *NewRefLong(long value);
void *NewRefFloat(float value);
void *NewRefDouble(double value);
void *NewRefChar(char value);
void *NewRefBool(bool value);
void *NewRefUnsigned(unsigned value);
void *NewRefUnsignedShort(unsigned short value);
void *NewRefUnsignedLong(unsigned long value);
void *NewRefUnsignedChar(unsigned char value);

/*
 * Part 2 -- Functions that return the value behind a pointer
 * ----------------------------------------------------------
 * Each function takes a pointer created by the function of
 * part 1 for the same type and returns the value stored there.
 * For example, RefToInt(ref) returns the integer to which ref
 * points; ref must come from NewRefInt.
 */

int RefToInt(void *ref);
short RefToShort(void *ref);
long RefToLong(void *ref);
float RefToFloat(void *ref);
double RefToDouble(void *ref);
char RefToChar(void *ref);
bool RefToBool(void *ref);
unsigned RefToUnsigned(void *ref);
unsigned short RefToUnsignedShort(void *ref);
unsigned long RefToUnsignedLong(void *ref);
unsigned char RefToUnsignedChar(void *ref);

#endif
