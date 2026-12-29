/*
 * File: setcmp.h
 * --------------
 * Chapter 15, exercise 5.
 * This interface exports a function that puts two sets in
 * order and the corresponding comparison function, which makes
 * it possible to store sets as the elements of a pointer set.
 */

#ifndef _setcmp_h
#define _setcmp_h

#include "genlib.h"
#include "set.h"

/*
 * Function: SetCompare
 * Usage: sign = SetCompare(s1, s2);
 * ---------------------------------
 * This function compares two sets, which must have the same
 * class and the same comparison function (anything else is an
 * error), and returns -1, 0 or +1 according to these rules:
 *
 * 1. The set with fewer elements is the smaller one.
 * 2. Two sets of the same size are compared element by element,
 *    in the order in which their iterators deliver the
 *    elements.  At the first position where the elements
 *    differ, the set with the smaller element is the smaller.
 * 3. Two sets with the same elements are equal: the result is 0.
 */

int SetCompare(setADT s1, setADT s2);

/*
 * Function: SetCmpFn
 * Usage: set = NewPtrSet(SetCmpFn);
 * ---------------------------------
 * This function is SetCompare in the form required of a
 * comparison function: its arguments are the addresses of two
 * variables of type setADT.
 */

int SetCmpFn(const void *p1, const void *p2);

#endif
