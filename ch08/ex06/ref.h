/*
 * File: ref.h
 * -----------
 * Chapter 8, programming exercise 6.
 *
 * Interface to a set of functions that convert values of the
 * atomic types into generic pointers and back, so that they can be
 * stored in abstractions whose element type is void *.  The
 * function names and prototypes are those of the ref.h interface
 * given in the book (Figure 8-6).
 */

#ifndef _ref_h
#define _ref_h

#include "genlib.h"

/*
 * Functions: NewRefInt, NewRefShort, NewRefLong, . . .
 * Usage: ref = NewRefInt(value);
 * ----------------------------------------------------
 * Each function allocates enough memory for one value of the type
 * in its name, stores a copy of its argument there and returns the
 * address of that memory.  The memory can be released with
 * FreeBlock when the reference is no longer needed.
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
 * Functions: RefToInt, RefToShort, RefToLong, . . .
 * Usage: value = RefToInt(ref);
 * -------------------------------------------------
 * Each function returns the value stored at the address ref, which
 * must point to a value of the type in the function name (normally
 * a pointer returned by the corresponding NewRef function).  A
 * NULL reference is reported by calling Error.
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
