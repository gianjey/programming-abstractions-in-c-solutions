/*
 * File: cmpfn.c
 * -------------
 * This file implements the comparison functions exported by
 * the cmpfn.h interface.
 */

#include <stdio.h>
#include <string.h>
#include "genlib.h"
#include "cmpfn.h"

/*
 * Macro: CompareValues
 * --------------------
 * Every numeric comparison function has the same body except
 * for the type of the values, so the body is written once here.
 * The values are compared rather than subtracted because a
 * subtraction can overflow.
 */

#define CompareValues(type, p1, p2) \
    { \
        type v1 = *((const type *) (p1)); \
        type v2 = *((const type *) (p2)); \
        if (v1 < v2) return (-1); \
        if (v1 > v2) return (+1); \
        return (0); \
    }

int IntCmpFn(const void *p1, const void *p2)
{
    CompareValues(int, p1, p2)
}

int ShortCmpFn(const void *p1, const void *p2)
{
    CompareValues(short, p1, p2)
}

int LongCmpFn(const void *p1, const void *p2)
{
    CompareValues(long, p1, p2)
}

int CharCmpFn(const void *p1, const void *p2)
{
    CompareValues(unsigned char, p1, p2)
}

int FloatCmpFn(const void *p1, const void *p2)
{
    CompareValues(float, p1, p2)
}

int DoubleCmpFn(const void *p1, const void *p2)
{
    CompareValues(double, p1, p2)
}

int UnsignedCmpFn(const void *p1, const void *p2)
{
    CompareValues(unsigned, p1, p2)
}

int UnsignedLongCmpFn(const void *p1, const void *p2)
{
    CompareValues(unsigned long, p1, p2)
}

int StringCmpFn(const void *p1, const void *p2)
{
    return (strcmp(*((char * const *) p1), *((char * const *) p2)));
}

int PtrCmpFn(const void *p1, const void *p2)
{
    const char *v1 = *((char * const *) p1);
    const char *v2 = *((char * const *) p2);

    if (v1 < v2) return (-1);
    if (v1 > v2) return (+1);
    return (0);
}
