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
 * support the relational operators.
 */

#define DefineCmpFn(name, type) \
    int name(const void *p1, const void *p2) \
    { \
        type v1; \
        type v2; \
        v1 = *((type *) p1); \
        v2 = *((type *) p2); \
        if (v1 == v2) return (0); \
        return ((v1 < v2) ? -1 : +1); \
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
