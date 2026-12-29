/*
 * File: setcmp.c
 * --------------
 * Chapter 15, exercise 5.
 * This file implements the setcmp.h interface.  It is written
 * entirely in terms of the set.h and iterator.h interfaces of
 * the book, so it works with any implementation of sets.
 */

#include <stdio.h>
#include "genlib.h"
#include "cmpfn.h"
#include "set.h"
#include "iterator.h"
#include "setcmp.h"

/*
 * Type: elementT
 * --------------
 * A variable of this type can receive an element of a set of
 * either class from StepIterator.  Since the element is stored
 * at the beginning of the union, the address of the variable is
 * the address the comparison function of the set expects.
 */

typedef union {
    int intRep;
    void *ptrRep;
} elementT;

/*
 * Implementation notes: SetCompare
 * --------------------------------
 * The elements are compared with the comparison function of the
 * sets, which GetCompareFunction returns for integer sets as
 * well.  The two iterators deliver the elements in the order
 * defined by that same function, so the loop looks at the
 * smallest elements first.  The loop stops at the first
 * difference; the iterators are freed in any case.
 */

int SetCompare(setADT s1, setADT s2)
{
    iteratorADT it1, it2;
    elementT e1, e2;
    cmpFnT cmpFn;
    int sign;

    cmpFn = GetCompareFunction(s1);
    if (GetSetClass(s1) != GetSetClass(s2)
        || cmpFn != GetCompareFunction(s2)) {
        Error("SetCompare: The two sets are not of the same kind");
    }
    if (NElements(s1) < NElements(s2)) return (-1);
    if (NElements(s1) > NElements(s2)) return (+1);
    sign = 0;
    it1 = NewIterator(s1);
    it2 = NewIterator(s2);
    while (sign == 0 && StepIterator(it1, &e1) && StepIterator(it2, &e2)) {
        sign = cmpFn(&e1, &e2);
    }
    FreeIterator(it1);
    FreeIterator(it2);
    if (sign < 0) return (-1);
    if (sign > 0) return (+1);
    return (0);
}

int SetCmpFn(const void *p1, const void *p2)
{
    return (SetCompare(*((setADT const *) p1), *((setADT const *) p2)));
}
