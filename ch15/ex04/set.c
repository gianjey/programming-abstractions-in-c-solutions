/*
 * File: set.c  (exercise 4)
 * -------------------------
 * Chapter 15, exercise 4.
 * This file is a second implementation of the set.h interface
 * of the book (the interface itself is the one in setlib/set.h,
 * unchanged).  A set is represented as a linked list of its
 * elements, kept in the order defined by the comparison
 * function of the set.  The code is much shorter than the one
 * based on binary search trees, but adding, deleting and
 * finding an element take linear time.
 *
 * Keeping the list sorted has two advantages.  The iterator
 * delivers the elements in order without sorting them, and the
 * operations that combine two sets can be written as a single
 * simultaneous pass over the two lists, in the style of the
 * merge step of merge sort.
 */

#include <stdio.h>
#include "genlib.h"
#include "cmpfn.h"
#include "iterator.h"
#include "itertype.h"
#include "set.h"

/*
 * Type: setElementT
 * -----------------
 * This union has room for an element of either class.  Its
 * address is also the address of the int or of the pointer it
 * contains, which is what a comparison function expects.
 */

typedef union {
    int intRep;
    void *ptrRep;
} setElementT;

/*
 * Type: cellT
 * -----------
 * This is a cell of the list: one element and the link.
 */

typedef struct cellT {
    setElementT element;
    struct cellT *link;
} cellT;

/*
 * Type: setCDT
 * ------------
 * This is the concrete type of a set.  The iterator header must
 * come first.  The list has no dummy cell: head is NULL when
 * the set is empty.
 */

struct setCDT {
    iteratorHeaderT header;
    setClassT class;
    cmpFnT cmpFn;
    int nElements;
    cellT *head;
};

/*
 * Type: operationT
 * ----------------
 * This type names the three operations performed by Combine.
 */

typedef enum { UnionOp, IntersectionOp, DifferenceOp } operationT;

/* Private function prototypes */

static setADT NewSet(setClassT class, cmpFnT cmpFn);
static cellT **FindERef(setADT set, void *ep, bool *found);
static void AddERef(setADT set, void *ep);
static void DeleteERef(setADT set, void *ep);
static bool TestERef(setADT set, void *ep);
static void StoreElement(setADT set, setElementT *dst, void *ep);
static setADT Combine(setADT s1, setADT s2, operationT op);
static cellT **AppendCopy(setADT set, cellT **tail, cellT *cp);
static void CheckSameType(setADT s1, setADT s2, string name);
static iteratorADT NewSetIterator(void *collection);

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
    cellT *cp, *next;

    for (cp = set->head; cp != NULL; cp = next) {
        next = cp->link;
        FreeBlock(cp);
    }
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
    if (set->class != IntSet) Error("Set is not an integer set");
    AddERef(set, &element);
}

void AddPtrElement(setADT set, void *element)
{
    if (set->class != PtrSet) Error("Set is not a pointer set");
    AddERef(set, &element);
}

void DeleteIntElement(setADT set, int element)
{
    if (set->class != IntSet) Error("Set is not an integer set");
    DeleteERef(set, &element);
}

void DeletePtrElement(setADT set, void *element)
{
    if (set->class != PtrSet) Error("Set is not a pointer set");
    DeleteERef(set, &element);
}

bool IsIntElement(setADT set, int element)
{
    if (set->class != IntSet) Error("Set is not an integer set");
    return (TestERef(set, &element));
}

bool IsPtrElement(setADT set, void *element)
{
    if (set->class != PtrSet) Error("Set is not a pointer set");
    return (TestERef(set, &element));
}

/*
 * Implementation notes: SetEqual, IsSubset
 * ----------------------------------------
 * Two sets are equal when their sorted lists have the same
 * length and match cell by cell.  For the subset test the two
 * lists are scanned together: for each element of s1 the scan
 * of s2 moves forward until it reaches an element that is not
 * smaller; s1 is a subset only if that element is equal.  Both
 * functions take time proportional to the sizes of the sets.
 */

bool SetEqual(setADT s1, setADT s2)
{
    cellT *c1, *c2;

    CheckSameType(s1, s2, "SetEqual");
    if (s1->nElements != s2->nElements) return (FALSE);
    c1 = s1->head;
    c2 = s2->head;
    while (c1 != NULL) {
        if (s1->cmpFn(&c1->element, &c2->element) != 0) return (FALSE);
        c1 = c1->link;
        c2 = c2->link;
    }
    return (TRUE);
}

bool IsSubset(setADT s1, setADT s2)
{
    cellT *c1, *c2;

    CheckSameType(s1, s2, "IsSubset");
    if (s1->nElements > s2->nElements) return (FALSE);
    c2 = s2->head;
    for (c1 = s1->head; c1 != NULL; c1 = c1->link) {
        while (c2 != NULL && s1->cmpFn(&c2->element, &c1->element) < 0) {
            c2 = c2->link;
        }
        if (c2 == NULL || s1->cmpFn(&c2->element, &c1->element) != 0) {
            return (FALSE);
        }
        c2 = c2->link;
    }
    return (TRUE);
}

setADT Union(setADT s1, setADT s2)
{
    CheckSameType(s1, s2, "Union");
    return (Combine(s1, s2, UnionOp));
}

setADT Intersection(setADT s1, setADT s2)
{
    CheckSameType(s1, s2, "Intersection");
    return (Combine(s1, s2, IntersectionOp));
}

setADT SetDifference(setADT s1, setADT s2)
{
    CheckSameType(s1, s2, "SetDifference");
    return (Combine(s1, s2, DifferenceOp));
}

/* Private functions */

/*
 * Function: NewSet
 * Usage: set = NewSet(class, cmpFn);
 * ----------------------------------
 * This function is the common part of the two constructors.
 */

static setADT NewSet(setClassT class, cmpFnT cmpFn)
{
    setADT set;

    set = New(setADT);
    EnableIteration(set, NewSetIterator);
    set->class = class;
    set->cmpFn = cmpFn;
    set->nElements = 0;
    set->head = NULL;
    return (set);
}

/*
 * Function: FindERef
 * Usage: pp = FindERef(set, ep, &found);
 * --------------------------------------
 * This function looks in the list for the element stored at
 * address ep.  It returns the address of the link that points
 * to the first cell whose element is not smaller than the one
 * sought (or of the link that ends the list), and sets found to
 * tell whether that cell holds the element.  The result is the
 * place where the element is, or where it must be inserted, so
 * the function serves all three basic operations.
 */

static cellT **FindERef(setADT set, void *ep, bool *found)
{
    cellT **pp;
    int sign;

    *found = FALSE;
    for (pp = &set->head; *pp != NULL; pp = &(*pp)->link) {
        sign = set->cmpFn(ep, &(*pp)->element);
        if (sign == 0) *found = TRUE;
        if (sign <= 0) break;
    }
    return (pp);
}

static void AddERef(setADT set, void *ep)
{
    cellT **pp, *cp;
    bool found;

    pp = FindERef(set, ep, &found);
    if (found) return;
    cp = New(cellT *);
    StoreElement(set, &cp->element, ep);
    cp->link = *pp;
    *pp = cp;
    set->nElements++;
}

static void DeleteERef(setADT set, void *ep)
{
    cellT **pp, *cp;
    bool found;

    pp = FindERef(set, ep, &found);
    if (!found) return;
    cp = *pp;
    *pp = cp->link;
    FreeBlock(cp);
    set->nElements--;
}

static bool TestERef(setADT set, void *ep)
{
    bool found;

    (void) FindERef(set, ep, &found);
    return (found);
}

/*
 * Function: StoreElement
 * Usage: StoreElement(set, &cell->element, ep);
 * ---------------------------------------------
 * This function copies the element at address ep, whose type
 * depends on the class of the set, into the union dst.
 */

static void StoreElement(setADT set, setElementT *dst, void *ep)
{
    switch (set->class) {
      case IntSet: dst->intRep = *((int *) ep); break;
      case PtrSet: dst->ptrRep = *((void **) ep); break;
    }
}

/*
 * Function: Combine
 * Usage: set = Combine(s1, s2, op);
 * ---------------------------------
 * This function builds the union, the intersection or the
 * difference of two sets of the same type.  It advances along
 * the two sorted lists at the same time.  At each step the
 * smaller of the two current elements belongs to one set only,
 * while two equal elements belong to both; the operation
 * decides which of these cases are copied to the result.
 * Because the elements are met in increasing order, each copy
 * is simply appended at the end of the new list.
 */

static setADT Combine(setADT s1, setADT s2, operationT op)
{
    setADT set;
    cellT *c1, *c2, **tail;
    int sign;

    set = NewSet(s1->class, s1->cmpFn);
    tail = &set->head;
    c1 = s1->head;
    c2 = s2->head;
    while (c1 != NULL && c2 != NULL) {
        sign = s1->cmpFn(&c1->element, &c2->element);
        if (sign < 0) {
            if (op != IntersectionOp) tail = AppendCopy(set, tail, c1);
            c1 = c1->link;
        } else if (sign > 0) {
            if (op == UnionOp) tail = AppendCopy(set, tail, c2);
            c2 = c2->link;
        } else {
            if (op != DifferenceOp) tail = AppendCopy(set, tail, c1);
            c1 = c1->link;
            c2 = c2->link;
        }
    }
    if (op != IntersectionOp) {
        for (; c1 != NULL; c1 = c1->link) {
            tail = AppendCopy(set, tail, c1);
        }
    }
    if (op == UnionOp) {
        for (; c2 != NULL; c2 = c2->link) {
            tail = AppendCopy(set, tail, c2);
        }
    }
    return (set);
}

/*
 * Function: AppendCopy
 * Usage: tail = AppendCopy(set, tail, cp);
 * ----------------------------------------
 * This function adds a copy of the cell cp at the end of the
 * list of set.  The argument tail is the address of the link
 * that currently ends the list; the function returns the
 * address of the new final link.
 */

static cellT **AppendCopy(setADT set, cellT **tail, cellT *cp)
{
    cellT *np;

    np = New(cellT *);
    np->element = cp->element;
    np->link = NULL;
    *tail = np;
    set->nElements++;
    return (&np->link);
}

/*
 * Function: CheckSameType
 * Usage: CheckSameType(s1, s2, "Union");
 * --------------------------------------
 * This function reports an error, which mentions the name of
 * the calling function, unless the two sets have the same class
 * and the same comparison function.
 */

static void CheckSameType(setADT s1, setADT s2, string name)
{
    if (s1->class != s2->class || s1->cmpFn != s2->cmpFn) {
        Error("%s: Set types do not match", name);
    }
}

/*
 * Function: NewSetIterator
 * ------------------------
 * This is the function registered with the iterator package.
 * The list is already sorted, so its elements are added to the
 * iterator in the order in which they are found.
 */

static iteratorADT NewSetIterator(void *collection)
{
    setADT set = collection;
    int elementSize;
    iteratorADT iterator;
    cellT *cp;

    elementSize = (set->class == IntSet) ? sizeof (int) : sizeof (void *);
    iterator = NewIteratorList(elementSize, UnsortedFn);
    for (cp = set->head; cp != NULL; cp = cp->link) {
        AddToIteratorList(iterator, &cp->element);
    }
    return (iterator);
}
