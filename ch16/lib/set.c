/*
 * File: set.c
 * -----------
 * Implementation of the set.h interface.  The book stores the
 * elements in a binary search tree; this version keeps them in a
 * sorted dynamic array, which gives O(log N) membership tests by
 * binary search, O(N) insertion, and iteration in sorted order for
 * free.  That is more than adequate for the graphs of this chapter.
 */

#include <stdio.h>
#include <string.h>
#include "genlib.h"
#include "cmpfn.h"
#include "iterator.h"
#include "itertype.h"
#include "set.h"

#define InitialCapacity 8

/*
 * Type: setElementT
 * -----------------
 * An element is either an integer or a pointer.
 */

typedef union {
    int intRep;
    void *ptrRep;
} setElementT;

/*
 * Type: setCDT
 * ------------
 * The header makes the set a collection type.  The array elements
 * holds nElements values in increasing order according to cmpFn.
 */

struct setCDT {
    iteratorHeaderT header;
    setClassT class;
    cmpFnT cmpFn;
    setElementT *elements;
    int nElements, capacity;
};

/* Private function prototypes */

static setADT NewSet(setClassT class, cmpFnT cmpFn);
static iteratorADT NewSetIterator(void *collection);
static int FindElement(setADT set, setElementT element, bool *found);
static void AddElement(setADT set, setElementT element);
static void DeleteElement(setADT set, setElementT element);
static void CheckCompatible(setADT s1, setADT s2, string fn);

/* Exported entries */

setADT NewIntSet(void)
{
    return (NewSet(IntSet, IntCmpFn));
}

setADT NewPtrSet(cmpFnT cmpFn)
{
    return (NewSet(PtrSet, cmpFn));
}

void FreeSet(setADT set)
{
    FreeBlock(set->elements);
    FreeBlock(set);
}

setClassT GetSetClass(setADT set)
{
    return (set->class);
}

cmpFnT GetCompareFunction(setADT set)
{
    return (set->cmpFn);
}

int NElements(setADT set)
{
    return (set->nElements);
}

bool SetIsEmpty(setADT set)
{
    return (set->nElements == 0);
}

void AddIntElement(setADT set, int element)
{
    setElementT value;

    if (set->class != IntSet) Error("AddIntElement: Set is not an integer set");
    value.intRep = element;
    AddElement(set, value);
}

void AddPtrElement(setADT set, void *element)
{
    setElementT value;

    if (set->class != PtrSet) Error("AddPtrElement: Set is not a pointer set");
    value.ptrRep = element;
    AddElement(set, value);
}

void DeleteIntElement(setADT set, int element)
{
    setElementT value;

    if (set->class != IntSet) {
        Error("DeleteIntElement: Set is not an integer set");
    }
    value.intRep = element;
    DeleteElement(set, value);
}

void DeletePtrElement(setADT set, void *element)
{
    setElementT value;

    if (set->class != PtrSet) {
        Error("DeletePtrElement: Set is not a pointer set");
    }
    value.ptrRep = element;
    DeleteElement(set, value);
}

bool IsIntElement(setADT set, int element)
{
    setElementT value;
    bool found;

    if (set->class != IntSet) Error("IsIntElement: Set is not an integer set");
    value.intRep = element;
    (void) FindElement(set, value, &found);
    return (found);
}

bool IsPtrElement(setADT set, void *element)
{
    setElementT value;
    bool found;

    if (set->class != PtrSet) Error("IsPtrElement: Set is not a pointer set");
    value.ptrRep = element;
    (void) FindElement(set, value, &found);
    return (found);
}

bool SetEqual(setADT s1, setADT s2)
{
    return (s1->nElements == s2->nElements && IsSubset(s1, s2));
}

bool IsSubset(setADT s1, setADT s2)
{
    int i;
    bool found;

    CheckCompatible(s1, s2, "IsSubset");
    for (i = 0; i < s1->nElements; i++) {
        (void) FindElement(s2, s1->elements[i], &found);
        if (!found) return (FALSE);
    }
    return (TRUE);
}

setADT Union(setADT s1, setADT s2)
{
    setADT result;
    int i;

    CheckCompatible(s1, s2, "Union");
    result = NewSet(s1->class, s1->cmpFn);
    for (i = 0; i < s1->nElements; i++) AddElement(result, s1->elements[i]);
    for (i = 0; i < s2->nElements; i++) AddElement(result, s2->elements[i]);
    return (result);
}

setADT Intersection(setADT s1, setADT s2)
{
    setADT result;
    int i;
    bool found;

    CheckCompatible(s1, s2, "Intersection");
    result = NewSet(s1->class, s1->cmpFn);
    for (i = 0; i < s1->nElements; i++) {
        (void) FindElement(s2, s1->elements[i], &found);
        if (found) AddElement(result, s1->elements[i]);
    }
    return (result);
}

setADT SetDifference(setADT s1, setADT s2)
{
    setADT result;
    int i;
    bool found;

    CheckCompatible(s1, s2, "SetDifference");
    result = NewSet(s1->class, s1->cmpFn);
    for (i = 0; i < s1->nElements; i++) {
        (void) FindElement(s2, s1->elements[i], &found);
        if (!found) AddElement(result, s1->elements[i]);
    }
    return (result);
}

/* Private functions */

/*
 * Function: NewSet
 * ----------------
 * Common constructor for both classes of set.
 */

static setADT NewSet(setClassT class, cmpFnT cmpFn)
{
    setADT set;

    set = New(setADT);
    EnableIteration(set, NewSetIterator);
    set->class = class;
    set->cmpFn = cmpFn;
    set->capacity = InitialCapacity;
    set->elements = NewArray(set->capacity, setElementT);
    set->nElements = 0;
    return (set);
}

/*
 * Function: NewSetIterator
 * ------------------------
 * Builds the iterator for a set.  The array is already sorted, so
 * the elements are simply appended in order.
 */

static iteratorADT NewSetIterator(void *collection)
{
    setADT set = collection;
    iteratorADT iterator;
    int i;

    if (set->class == IntSet) {
        iterator = NewIteratorList(sizeof (int), UnsortedFn);
        for (i = 0; i < set->nElements; i++) {
            AddToIteratorList(iterator, &set->elements[i].intRep);
        }
    } else {
        iterator = NewIteratorList(sizeof (void *), UnsortedFn);
        for (i = 0; i < set->nElements; i++) {
            AddToIteratorList(iterator, &set->elements[i].ptrRep);
        }
    }
    return (iterator);
}

/*
 * Function: FindElement
 * ---------------------
 * Binary search.  The function returns the index of the element if
 * it is present (*found is TRUE) or the index at which it would have
 * to be inserted (*found is FALSE).
 */

static int FindElement(setADT set, setElementT element, bool *found)
{
    int lh, rh, mid, cmp;

    lh = 0;
    rh = set->nElements - 1;
    while (lh <= rh) {
        mid = (lh + rh) / 2;
        if (set->class == IntSet) {
            cmp = set->cmpFn(&element.intRep, &set->elements[mid].intRep);
        } else {
            cmp = set->cmpFn(&element.ptrRep, &set->elements[mid].ptrRep);
        }
        if (cmp == 0) {
            *found = TRUE;
            return (mid);
        }
        if (cmp < 0) {
            rh = mid - 1;
        } else {
            lh = mid + 1;
        }
    }
    *found = FALSE;
    return (lh);
}

static void AddElement(setADT set, setElementT element)
{
    setElementT *array;
    int pos, i;
    bool found;

    pos = FindElement(set, element, &found);
    if (found) return;
    if (set->nElements == set->capacity) {
        set->capacity *= 2;
        array = NewArray(set->capacity, setElementT);
        for (i = 0; i < set->nElements; i++) array[i] = set->elements[i];
        FreeBlock(set->elements);
        set->elements = array;
    }
    for (i = set->nElements; i > pos; i--) {
        set->elements[i] = set->elements[i - 1];
    }
    set->elements[pos] = element;
    set->nElements++;
}

static void DeleteElement(setADT set, setElementT element)
{
    int pos, i;
    bool found;

    pos = FindElement(set, element, &found);
    if (!found) return;
    for (i = pos; i < set->nElements - 1; i++) {
        set->elements[i] = set->elements[i + 1];
    }
    set->nElements--;
}

static void CheckCompatible(setADT s1, setADT s2, string fn)
{
    if (s1->class != s2->class || s1->cmpFn != s2->cmpFn) {
        Error("%s: Sets have different types", fn);
    }
}
