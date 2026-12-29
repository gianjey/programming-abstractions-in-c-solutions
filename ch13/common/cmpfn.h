/*
 * File: cmpfn.h
 * -------------
 * Chapter 13: support file for exercises 10 to 14.
 *
 * This interface exports comparison functions for the standard
 * types.  It is not part of the library in ../cslib, so the
 * chapter supplies its own version; the type and function names
 * are those of the cmpfn.h interface used by the book.
 */

#ifndef _cmpfn_h
#define _cmpfn_h

/*
 * Type: cmpFnT
 * ------------
 * This type is the class of comparison functions.  Such a
 * function takes the addresses of two values and returns a
 * negative integer, zero or a positive integer depending on
 * whether the first value is less than, equal to or greater
 * than the second.
 */

typedef int (*cmpFnT)(const void *p1, const void *p2);

/*
 * Standard comparison functions
 * -----------------------------
 * Each function compares two values of the type that appears in
 * its name; the arguments are pointers to those values.
 * StringCmpFn compares the strings in lexicographic order, and
 * PtrCmpFn compares two pointers by address.
 */

int IntCmpFn(const void *p1, const void *p2);
int ShortCmpFn(const void *p1, const void *p2);
int LongCmpFn(const void *p1, const void *p2);
int UnsignedCmpFn(const void *p1, const void *p2);
int UnsignedShortCmpFn(const void *p1, const void *p2);
int UnsignedLongCmpFn(const void *p1, const void *p2);
int CharCmpFn(const void *p1, const void *p2);
int FloatCmpFn(const void *p1, const void *p2);
int DoubleCmpFn(const void *p1, const void *p2);
int StringCmpFn(const void *p1, const void *p2);
int PtrCmpFn(const void *p1, const void *p2);

#endif
