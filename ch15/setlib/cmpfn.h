/*
 * File: cmpfn.h
 * -------------
 * This interface exports the type used for comparison functions
 * and a few comparison functions for the most common types.  It
 * follows the cmpfn.h interface used by the book (Chapter 11).
 * A comparison function takes the ADDRESSES of the two values
 * and returns a negative integer, zero or a positive integer
 * when the first value is less than, equal to or greater than
 * the second one.
 */

#ifndef _cmpfn_h
#define _cmpfn_h

/*
 * Type: cmpFnT
 * ------------
 * This type defines the class of comparison functions.
 */

typedef int (*cmpFnT)(const void *p1, const void *p2);

/*
 * Standard comparison functions
 * -----------------------------
 * Each function compares two values of the type that appears
 * in its name.  PtrCmpFn compares two pointers by address;
 * StringCmpFn compares two strings in lexicographic order.
 */

int IntCmpFn(const void *p1, const void *p2);
int ShortCmpFn(const void *p1, const void *p2);
int LongCmpFn(const void *p1, const void *p2);
int CharCmpFn(const void *p1, const void *p2);
int FloatCmpFn(const void *p1, const void *p2);
int DoubleCmpFn(const void *p1, const void *p2);
int UnsignedCmpFn(const void *p1, const void *p2);
int UnsignedLongCmpFn(const void *p1, const void *p2);
int StringCmpFn(const void *p1, const void *p2);
int PtrCmpFn(const void *p1, const void *p2);

#endif
