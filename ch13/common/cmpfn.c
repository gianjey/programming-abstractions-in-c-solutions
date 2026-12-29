/*
 * File: cmpfn.c
 * -------------
 * Chapter 13: support file for exercises 10 to 14.
 *
 * This file implements the cmpfn.h interface.  All the functions
 * for the numeric types have the same form, so they are generated
 * by a macro.
 */

#include <stdio.h>
#include <string.h>
#include "genlib.h"
#include "cmpfn.h"

/*
 * Macro: DefineCmpFn
 * ------------------
 * This macro expands into the definition of a comparison
 * function called name for values of the given type, which must
 * support the relational operators.  The function answers -1 if
 * the first value is the smaller one; otherwise its result is
 * the truth value of "the two values differ", that is 0 or 1.
 */

#define DefineCmpFn(name, type) \
    int name(const void *p1, const void *p2) \
    { \
        type const *first = p1; \
        type const *second = p2; \
        return ((*first < *second) ? -1 : (*first != *second)); \
    }

DefineCmpFn(IntCmpFn, int)
DefineCmpFn(ShortCmpFn, short)
DefineCmpFn(LongCmpFn, long)
DefineCmpFn(UnsignedCmpFn, unsigned)
DefineCmpFn(UnsignedShortCmpFn, unsigned short)
DefineCmpFn(UnsignedLongCmpFn, unsigned long)
DefineCmpFn(CharCmpFn, char)
DefineCmpFn(FloatCmpFn, float)
DefineCmpFn(DoubleCmpFn, double)
DefineCmpFn(PtrCmpFn, char *)

int StringCmpFn(const void *p1, const void *p2)
{
    return (strcmp(*((string *) p1), *((string *) p2)));
}
