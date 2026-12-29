/*
 * File: cmpfn.h
 * -------------
 * Support module for the Chapter 16 solutions.  The interface follows
 * the cmpfn.h interface used by the book: it exports the type of a
 * comparison function together with the three standard comparison
 * functions.  A comparison function receives the addresses of two
 * values and returns a negative number, zero, or a positive number
 * depending on whether the first value is less than, equal to, or
 * greater than the second.
 */

#ifndef _cmpfn_h
#define _cmpfn_h

typedef int (*cmpFnT)(const void *p1, const void *p2);

/*
 * Functions: IntCmpFn, PtrCmpFn, StringCmpFn
 * ------------------------------------------
 * Comparison functions for values of type int, for arbitrary
 * pointers (compared by address), and for strings.
 */

int IntCmpFn(const void *p1, const void *p2);
int PtrCmpFn(const void *p1, const void *p2);
int StringCmpFn(const void *p1, const void *p2);

#endif
