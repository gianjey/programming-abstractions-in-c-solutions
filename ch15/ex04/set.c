/*
 * File: set.c  (exercise 4)
 * -------------------------
 * Chapter 15, exercise 4.
 * This file is a second implementation of the set.h interface
 * of the book (the interface itself is the one in setlib/set.h,
 * unchanged).  A set is represented as a linked list of its
 * elements, kept in the order defined by the comparison
 * function of the set.  The code is simpler than the one based
 * on binary search trees, but adding, deleting and finding an
 * element take linear time.
 *
 * Keeping the list sorted has two advantages.  The iterator
 * delivers the elements in order without sorting them, and the
 * operations that combine two sets can be written as a single
 * simultaneous pass over the two lists, in the style of the
 * merge step of merge sort.
 */

#include <stdio.h>
#include <string.h>
#include "genlib.h"
#include "cmpfn.h"
#include "iterator.h"
#include "itertype.h"
#include "set.h"

/*
 * Type: itemT
 * -----------
 * This is one cell of the list.  The key is the element: an int
 * in an integer set, a pointer in a pointer set.  The address
 * of the union is also the address of whichever member is in
 * use, which is what a comparison function expects to receive.
 */

typedef struct itemT {
    struct itemT *next;
    union {
        int number;
        void *address;
    } key;
} itemT;

/*
 * Type: setCDT
 * ------------
 * This is the concrete type of a set.  The iterator package
 * requires its header to be the first field.
 *
 *   kind  -- class of the set (integers or pointers)
 *   order -- function that compares two elements
 *   size  -- number of elements
 *   width -- number of bytes in one element
 *   first -- first cell of the sorted list, NULL if the set is
 *            empty
 */

struct setCDT {
    iteratorHeaderT header;
    setClassT kind;
    cmpFnT order;
    int size;
    int width;
    itemT *first;
};

/*
 * Type: combinationT
 * ------------------
 * This type names the three results that Merge can produce.
 */

typedef enum { Either, Both, FirstOnly } combinationT;

/* Private function prototypes */

static setADT EmptySet(setClassT kind, cmpFnT order);
static void Demand(setADT set, setClassT kind, string caller);
static void DemandSameKind(setADT s1, setADT s2, string caller);
static itemT **Seek(setADT set, void *kp, bool *present);
static void Admit(setADT set, void *kp);
static void Drop(setADT set, void *kp);
static bool Holds(setADT set, void *kp);
static setADT Merge(setADT s1, setADT s2, combinationT how);
static itemT **Extend(setADT set, itemT **end, itemT *ip);
static iteratorADT SnapshotOfSet(void *collection);

/* Exported entries */

setADT NewIntSet(void)
{
    return (EmptySet(IntSet, IntCmpFn));
}

setADT NewPtrSet(cmpFnT cmpFn)
{
    return (EmptySet(PtrSet, cmpFn));
}

void FreeSet(setADT set)
{
    itemT *ip;

    while ((ip = set->first) != NULL) {
        set->first = ip->next;
        FreeBlock(ip);
    }
    FreeBlock(set);
}

setClassT GetSetClass(setADT set)
{
    return (set->kind);
}

cmpFnT GetCompareFunction(setADT set)
{
    return (set->order);
}

int NElements(setADT set)
{
    return (set->size);
}

bool SetIsEmpty(setADT set)
{
    return (set->size == 0);
}

void AddIntElement(setADT set, int element)
{
    Demand(set, IntSet, "AddIntElement");
    Admit(set, &element);
}

void AddPtrElement(setADT set, void *element)
{
    Demand(set, PtrSet, "AddPtrElement");
    Admit(set, &element);
}

void DeleteIntElement(setADT set, int element)
{
    Demand(set, IntSet, "DeleteIntElement");
    Drop(set, &element);
}

void DeletePtrElement(setADT set, void *element)
{
    Demand(set, PtrSet, "DeletePtrElement");
    Drop(set, &element);
}

bool IsIntElement(setADT set, int element)
{
    Demand(set, IntSet, "IsIntElement");
    return (Holds(set, &element));
}

bool IsPtrElement(setADT set, void *element)
{
    Demand(set, PtrSet, "IsPtrElement");
    return (Holds(set, &element));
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
    itemT *i1, *i2;

    DemandSameKind(s1, s2, "SetEqual");
    if (s1->size != s2->size) return (FALSE);
    i2 = s2->first;
    for (i1 = s1->first; i1 != NULL; i1 = i1->next) {
        if (s1->order(&i1->key, &i2->key) != 0) return (FALSE);
        i2 = i2->next;
    }
    return (TRUE);
}

bool IsSubset(setADT s1, setADT s2)
{
    itemT *i1, *i2;

    DemandSameKind(s1, s2, "IsSubset");
    if (s1->size > s2->size) return (FALSE);
    i2 = s2->first;
    for (i1 = s1->first; i1 != NULL; i1 = i1->next) {
        while (i2 != NULL && s1->order(&i2->key, &i1->key) < 0) {
            i2 = i2->next;
        }
        if (i2 == NULL || s1->order(&i2->key, &i1->key) != 0) {
            return (FALSE);
        }
        i2 = i2->next;
    }
    return (TRUE);
}

setADT Union(setADT s1, setADT s2)
{
    DemandSameKind(s1, s2, "Union");
    return (Merge(s1, s2, Either));
}

setADT Intersection(setADT s1, setADT s2)
{
    DemandSameKind(s1, s2, "Intersection");
    return (Merge(s1, s2, Both));
}

setADT SetDifference(setADT s1, setADT s2)
{
    DemandSameKind(s1, s2, "SetDifference");
    return (Merge(s1, s2, FirstOnly));
}

/* Private functions */

/*
 * Function: EmptySet
 * Usage: set = EmptySet(kind, order);
 * -----------------------------------
 * This function creates a set with no elements.  Both
 * constructors, and Merge, use it.
 */

static setADT EmptySet(setClassT kind, cmpFnT order)
{
    setADT set;

    set = New(setADT);
    set->kind = kind;
    set->order = order;
    set->size = 0;
    set->width = (kind == IntSet) ? sizeof (int) : sizeof (void *);
    set->first = NULL;
    EnableIteration(set, SnapshotOfSet);
    return (set);
}

/*
 * Functions: Demand, DemandSameKind
 * Usage: Demand(set, IntSet, "AddIntElement");
 *        DemandSameKind(s1, s2, "Union");
 * --------------------------------------------
 * These functions check the arguments of the exported function
 * named by caller and report an error on its behalf.  Demand
 * verifies that a set has the class the function is meant for.
 * DemandSameKind verifies that two sets can be combined, that
 * is, that they have the same class and are ordered by the same
 * comparison function.
 */

static void Demand(setADT set, setClassT kind, string caller)
{
    if (set->kind == kind) return;
    if (kind == IntSet) {
        Error("%s: The elements of this set are not integers", caller);
    } else {
        Error("%s: The elements of this set are not pointers", caller);
    }
}

static void DemandSameKind(setADT s1, setADT s2, string caller)
{
    if (s1->kind != s2->kind || s1->order != s2->order) {
        Error("%s: The two sets are not of the same kind", caller);
    }
}

/*
 * Function: Seek
 * Usage: place = Seek(set, kp, &present);
 * ---------------------------------------
 * This function looks in the list for the element stored at
 * address kp.  It returns the address of the link that points
 * to the first cell whose element is not smaller than the one
 * sought (or of the link that ends the list), and sets present
 * to tell whether that cell holds the element.  The result is
 * the place where the element is, or where it must be inserted,
 * so the function serves all three basic operations.
 */

static itemT **Seek(setADT set, void *kp, bool *present)
{
    itemT **place;
    int cmp;

    cmp = 1;
    place = &set->first;
    while (*place != NULL) {
        cmp = set->order(kp, &(*place)->key);
        if (cmp <= 0) break;
        place = &(*place)->next;
    }
    *present = (cmp == 0);
    return (place);
}

/*
 * Functions: Admit, Drop, Holds
 * Usage: Admit(set, &element);
 *        Drop(set, &element);
 *        if (Holds(set, &element)) . . .
 * -------------------------------------
 * These functions add, remove and test the element stored at
 * address kp.  They do not depend on the class of the set,
 * because the set knows how many bytes an element occupies.
 */

static void Admit(setADT set, void *kp)
{
    itemT **place, *ip;
    bool present;

    place = Seek(set, kp, &present);
    if (present) return;
    ip = New(itemT *);
    memcpy(&ip->key, kp, set->width);
    ip->next = *place;
    *place = ip;
    set->size++;
}

static void Drop(setADT set, void *kp)
{
    itemT **place, *ip;
    bool present;

    place = Seek(set, kp, &present);
    if (!present) return;
    ip = *place;
    *place = ip->next;
    FreeBlock(ip);
    set->size--;
}

static bool Holds(setADT set, void *kp)
{
    bool present;

    (void) Seek(set, kp, &present);
    return (present);
}

/*
 * Function: Merge
 * Usage: set = Merge(s1, s2, how);
 * --------------------------------
 * This function builds the union, the intersection or the
 * difference of two sets of the same kind.  It advances along
 * the two sorted lists at the same time.  At each step the
 * smaller of the two current elements belongs to one set only,
 * while two equal elements belong to both; the argument how
 * decides which of these cases are copied to the result.
 * Because the elements are met in increasing order, each copy
 * is simply attached at the end of the new list.  When one list
 * is exhausted, what remains of the other belongs to that set
 * only.
 */

static setADT Merge(setADT s1, setADT s2, combinationT how)
{
    setADT set;
    itemT *i1, *i2, **end;
    int cmp;

    set = EmptySet(s1->kind, s1->order);
    end = &set->first;
    i1 = s1->first;
    i2 = s2->first;
    while (i1 != NULL || i2 != NULL) {
        if (i2 == NULL) {
            cmp = -1;
        } else if (i1 == NULL) {
            cmp = +1;
        } else {
            cmp = s1->order(&i1->key, &i2->key);
        }
        if (cmp < 0) {
            if (how != Both) end = Extend(set, end, i1);
            i1 = i1->next;
        } else if (cmp > 0) {
            if (how == Either) end = Extend(set, end, i2);
            i2 = i2->next;
        } else {
            if (how != FirstOnly) end = Extend(set, end, i1);
            i1 = i1->next;
            i2 = i2->next;
        }
    }
    return (set);
}

/*
 * Function: Extend
 * Usage: end = Extend(set, end, ip);
 * ----------------------------------
 * This function adds a copy of the cell ip at the end of the
 * list of set.  The argument end is the address of the link
 * that currently ends the list; the function returns the
 * address of the new final link.
 */

static itemT **Extend(setADT set, itemT **end, itemT *ip)
{
    itemT *copy;

    copy = New(itemT *);
    copy->key = ip->key;
    copy->next = NULL;
    *end = copy;
    set->size++;
    return (&copy->next);
}

/*
 * Function: SnapshotOfSet
 * -----------------------
 * This is the function that EmptySet registers with the
 * iterator package: it creates the iterator for a set.  The
 * list is already sorted, so its elements are appended to the
 * iterator in the order in which they are found.
 */

static iteratorADT SnapshotOfSet(void *collection)
{
    setADT set;
    iteratorADT snapshot;
    itemT *ip;

    set = collection;
    snapshot = NewIteratorList(set->width, UnsortedFn);
    for (ip = set->first; ip != NULL; ip = ip->next) {
        AddToIteratorList(snapshot, &ip->key);
    }
    return (snapshot);
}
