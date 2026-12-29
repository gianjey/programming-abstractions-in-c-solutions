/*
 * File: set.c
 * -----------
 * Implementation of the set.h interface, written for this
 * repository.  The book stores the elements in a binary search
 * tree; this version keeps them in one block of memory, packed side
 * by side in increasing order.  An element occupies a fixed number
 * of bytes (the size of an int or of a pointer, depending on the
 * class of the set), and the comparison function always receives
 * the addresses of two such elements, so the same code serves both
 * classes.  Membership tests use binary search and take O(log N)
 * time; insertion and deletion move the elements that follow and
 * take O(N) time; iteration in sorted order needs no work at all.
 * That is more than adequate for the graphs of this chapter.
 */

#include <stdio.h>
#include <string.h>
#include "genlib.h"
#include "cmpfn.h"
#include "iterator.h"
#include "itertype.h"
#include "set.h"

/*
 * Constant: StartingRoom
 * ----------------------
 * The number of elements for which a new set has room.
 */

#define StartingRoom 8

/*
 * Type: setCDT
 * ------------
 * header -- Makes the set a collection type (must come first)
 * kind   -- Class of the set
 * order  -- Comparison function
 * width  -- Size of one element in bytes
 * block  -- Storage for room elements, of which the first count
 *           are in use and sorted
 */

struct setCDT {
    iteratorHeaderT header;
    setClassT kind;
    cmpFnT order;
    int width;
    char *block;
    int count, room;
};

/* Private function prototypes */

static setADT EmptySet(setClassT kind, cmpFnT order);
static setADT EmptySetLike(setADT model);
static iteratorADT SetIterator(void *collection);
static char *Slot(setADT set, int index);
static bool Search(setADT set, const void *ep, int *position);
static bool Holds(setADT set, const void *ep);
static void Insert(setADT set, const void *ep);
static void Remove(setADT set, const void *ep);
static void RequireClass(setADT set, setClassT kind, string caller);
static void RequireSameType(setADT s1, setADT s2, string caller);

/* Exported entries: creation and properties */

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
    FreeBlock(set->block);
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
    return (set->count);
}

bool SetIsEmpty(setADT set)
{
    return (set->count == 0);
}

/* Exported entries: elements */

void AddIntElement(setADT set, int element)
{
    RequireClass(set, IntSet, "AddIntElement");
    Insert(set, &element);
}

void AddPtrElement(setADT set, void *element)
{
    RequireClass(set, PtrSet, "AddPtrElement");
    Insert(set, &element);
}

void DeleteIntElement(setADT set, int element)
{
    RequireClass(set, IntSet, "DeleteIntElement");
    Remove(set, &element);
}

void DeletePtrElement(setADT set, void *element)
{
    RequireClass(set, PtrSet, "DeletePtrElement");
    Remove(set, &element);
}

bool IsIntElement(setADT set, int element)
{
    RequireClass(set, IntSet, "IsIntElement");
    return (Holds(set, &element));
}

bool IsPtrElement(setADT set, void *element)
{
    RequireClass(set, PtrSet, "IsPtrElement");
    return (Holds(set, &element));
}

/* Exported entries: operations on whole sets */

bool SetEqual(setADT s1, setADT s2)
{
    if (s1->count != s2->count) return (FALSE);
    return (IsSubset(s1, s2));
}

bool IsSubset(setADT s1, setADT s2)
{
    int i;

    RequireSameType(s1, s2, "IsSubset");
    for (i = 0; i < s1->count; i++) {
        if (!Holds(s2, Slot(s1, i))) return (FALSE);
    }
    return (TRUE);
}

setADT Union(setADT s1, setADT s2)
{
    setADT both;
    int i;

    RequireSameType(s1, s2, "Union");
    both = EmptySetLike(s1);
    for (i = 0; i < s1->count; i++) {
        Insert(both, Slot(s1, i));
    }
    for (i = 0; i < s2->count; i++) {
        Insert(both, Slot(s2, i));
    }
    return (both);
}

setADT Intersection(setADT s1, setADT s2)
{
    setADT common;
    int i;

    RequireSameType(s1, s2, "Intersection");
    common = EmptySetLike(s1);
    for (i = 0; i < s1->count; i++) {
        if (Holds(s2, Slot(s1, i))) Insert(common, Slot(s1, i));
    }
    return (common);
}

setADT SetDifference(setADT s1, setADT s2)
{
    setADT rest;
    int i;

    RequireSameType(s1, s2, "SetDifference");
    rest = EmptySetLike(s1);
    for (i = 0; i < s1->count; i++) {
        if (!Holds(s2, Slot(s1, i))) Insert(rest, Slot(s1, i));
    }
    return (rest);
}

/* Private functions */

/*
 * Functions: EmptySet, EmptySetLike
 * ---------------------------------
 * EmptySet creates a set of the given class and order; EmptySetLike
 * creates one of the same class and order as an existing set.
 */

static setADT EmptySet(setClassT kind, cmpFnT order)
{
    setADT set;

    set = New(setADT);
    EnableIteration(set, SetIterator);
    set->kind = kind;
    set->order = order;
    set->width = (kind == IntSet) ? sizeof (int) : sizeof (void *);
    set->room = StartingRoom;
    set->block = GetBlock(set->room * set->width);
    set->count = 0;
    return (set);
}

static setADT EmptySetLike(setADT model)
{
    return (EmptySet(model->kind, model->order));
}

/*
 * Function: SetIterator
 * ---------------------
 * The function NewIterator calls for a set.  The elements are
 * already in order, so they are handed over as they are.
 */

static iteratorADT SetIterator(void *collection)
{
    setADT set = collection;
    iteratorADT iterator;
    int i;

    iterator = NewIteratorList(set->width, UnsortedFn);
    for (i = 0; i < set->count; i++) {
        AddToIteratorList(iterator, Slot(set, i));
    }
    return (iterator);
}

/*
 * Function: Slot
 * Usage: ep = Slot(set, index);
 * -----------------------------
 * Returns the address of the element at the given position.
 */

static char *Slot(setADT set, int index)
{
    return (set->block + index * set->width);
}

/*
 * Function: Search
 * Usage: if (Search(set, ep, &position)) . . .
 * --------------------------------------------
 * Looks for the element whose address is ep, by binary search.  If
 * the set contains it, the function returns TRUE and stores its
 * position; otherwise it returns FALSE and stores the position at
 * which the element would have to be inserted.  The invariant of the
 * loop is that every element before low is smaller than the one
 * sought and every element from high on is larger.
 */

static bool Search(setADT set, const void *ep, int *position)
{
    int low, high, middle, sign;

    low = 0;
    high = set->count;
    while (low < high) {
        middle = low + (high - low) / 2;
        sign = set->order(ep, Slot(set, middle));
        if (sign == 0) {
            *position = middle;
            return (TRUE);
        }
        if (sign > 0) {
            low = middle + 1;
        } else {
            high = middle;
        }
    }
    *position = low;
    return (FALSE);
}

static bool Holds(setADT set, const void *ep)
{
    int position;

    return (Search(set, ep, &position));
}

/*
 * Functions: Insert, Remove
 * -------------------------
 * These functions add and delete the element whose address is ep.
 * Adding an element that is present, or deleting one that is not,
 * has no effect.  The block doubles in size when it is full.
 */

static void Insert(setADT set, const void *ep)
{
    char *larger, *place;
    int position;

    if (Search(set, ep, &position)) return;
    if (set->count == set->room) {
        larger = GetBlock(2 * set->room * set->width);
        memcpy(larger, set->block, set->count * set->width);
        FreeBlock(set->block);
        set->block = larger;
        set->room *= 2;
    }
    place = Slot(set, position);
    memmove(place + set->width, place, (set->count - position) * set->width);
    memcpy(place, ep, set->width);
    set->count++;
}

static void Remove(setADT set, const void *ep)
{
    char *place;
    int position;

    if (!Search(set, ep, &position)) return;
    place = Slot(set, position);
    set->count--;
    memmove(place, place + set->width, (set->count - position) * set->width);
}

/*
 * Functions: RequireClass, RequireSameType
 * ----------------------------------------
 * Argument checks.  The first reports an error if the set is not of
 * the class the calling function works on; the second if two sets
 * that must be combined differ in class or in comparison function.
 */

static void RequireClass(setADT set, setClassT kind, string caller)
{
    if (set->kind != kind) {
        Error("%s: this operation needs a set of %s", caller,
              (kind == IntSet) ? "integers" : "pointers");
    }
}

static void RequireSameType(setADT s1, setADT s2, string caller)
{
    if (s1->kind != s2->kind || s1->order != s2->order) {
        Error("%s: the two sets are not of the same type", caller);
    }
}
