/*
 * File: cmpfn.c
 * -------------
 * Implementation of the standard comparison functions (cmpfn.h).
 */

#include <stdio.h>
#include <string.h>
#include "genlib.h"
#include "cmpfn.h"

int IntCmpFn(const void *p1, const void *p2)
{
    int v1, v2;

    v1 = *((int *) p1);
    v2 = *((int *) p2);
    return ((v1 > v2) - (v1 < v2));
}

int PtrCmpFn(const void *p1, const void *p2)
{
    char *v1, *v2;

    v1 = *((char **) p1);
    v2 = *((char **) p2);
    return ((v1 > v2) - (v1 < v2));
}

int StringCmpFn(const void *p1, const void *p2)
{
    return (strcmp(*((string *) p1), *((string *) p2)));
}
