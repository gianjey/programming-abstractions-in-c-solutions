/*
 * File: set.c
 * -----------
 * This file implements the set.h interface on top of the binary
 * search tree package, which is the strategy of section 15.3 of
 * the book: each element is the key of one node of a tree.  The
 * set is also a collection type, as explained in section 15.4,
 * so that the functions in iterator.h work on it.
 */

#include <stdio.h>
#include "genlib.h"
#include "cmpfn.h"
#include "bst.h"
#include "iterator.h"
#include "itertype.h"
#include "set.h"

/*
 * Type: setCDT
 * ------------
 * This is the concrete type of a set.  The iterator header must
 * be the first field.
 */

struct setCDT {
    iteratorHeaderT header;
    setClassT class;
    cmpFnT cmpFn;
    int nElements;
    bstADT bst;
};

/*
 * Type: setElementT
 * -----------------
 * A variable of this type has room for an element of either
 * class.  The private functions receive the address of such a
 * variable, which lets most of the code ignore the class.
 */

typedef union {
    int intRep;
    void *ptrRep;
} setElementT;

/* Private function prototypes */

static setADT NewSet(setClassT class, cmpFnT cmpFn);
static void InitSetNodeFn(void *np, void *kp, void *clientData);
static void FreeNodeFn(void *np, void *clientData);
static void AddERef(setADT set, void *ep);
static void DeleteERef(setADT set, void *ep);
static bool TestERef(setADT set, void *ep);
static void CheckSameType(setADT s1, setADT s2, string name);
static iteratorADT NewSetIterator(void *collection);
static void AddElementToIterator(void *np, void *clientData);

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
    FreeBST(set->bst, FreeNodeFn);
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

bool SetEqual(setADT s1, setADT s2)
{
    CheckSameType(s1, s2, "SetEqual");
    return (s1->nElements == s2->nElements && IsSubset(s1, s2));
}

bool IsSubset(setADT s1, setADT s2)
{
    iteratorADT iterator;
    setElementT element;
    bool result;

    CheckSameType(s1, s2, "IsSubset");
    result = TRUE;
    iterator = NewIterator(s1);
    while (result && StepIterator(iterator, &element)) {
        if (!TestERef(s2, &element)) result = FALSE;
    }
    FreeIterator(iterator);
    return (result);
}

setADT Union(setADT s1, setADT s2)
{
    iteratorADT iterator;
    setElementT element;
    setADT set;

    CheckSameType(s1, s2, "Union");
    set = NewSet(s1->class, s1->cmpFn);
    iterator = NewIterator(s1);
    while (StepIterator(iterator, &element)) {
        AddERef(set, &element);
    }
    FreeIterator(iterator);
    iterator = NewIterator(s2);
    while (StepIterator(iterator, &element)) {
        AddERef(set, &element);
    }
    FreeIterator(iterator);
    return (set);
}

setADT Intersection(setADT s1, setADT s2)
{
    iteratorADT iterator;
    setElementT element;
    setADT set;

    CheckSameType(s1, s2, "Intersection");
    set = NewSet(s1->class, s1->cmpFn);
    iterator = NewIterator(s1);
    while (StepIterator(iterator, &element)) {
        if (TestERef(s2, &element)) AddERef(set, &element);
    }
    FreeIterator(iterator);
    return (set);
}

setADT SetDifference(setADT s1, setADT s2)
{
    iteratorADT iterator;
    setElementT element;
    setADT set;

    CheckSameType(s1, s2, "SetDifference");
    set = NewSet(s1->class, s1->cmpFn);
    iterator = NewIterator(s1);
    while (StepIterator(iterator, &element)) {
        if (!TestERef(s2, &element)) AddERef(set, &element);
    }
    FreeIterator(iterator);
    return (set);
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
    set->bst = NewBST(sizeof (setElementT), cmpFn, InitSetNodeFn);
    return (set);
}

/*
 * Functions: InitSetNodeFn, FreeNodeFn
 * ------------------------------------
 * These are the callback functions the tree package needs.  The
 * first one is called only when a node is really created, which
 * makes it the right place to count the new element; its client
 * data is the set.
 */

static void InitSetNodeFn(void *np, void *kp, void *clientData)
{
    setADT set = (setADT) clientData;

    switch (set->class) {
      case IntSet: *((int *) np) = *((int *) kp); break;
      case PtrSet: *((void **) np) = *((void **) kp); break;
    }
    set->nElements++;
}

static void FreeNodeFn(void *np, void *clientData)
{
    FreeBlock(np);
}

/*
 * Functions: AddERef, DeleteERef, TestERef
 * ----------------------------------------
 * These functions do the work of the exported functions with
 * the same purpose.  They take the address of the element, so
 * they are the same for both classes.
 */

static void AddERef(setADT set, void *ep)
{
    (void) InsertBSTNode(set->bst, ep, set);
}

static void DeleteERef(setADT set, void *ep)
{
    void *np;

    np = DeleteBSTNode(set->bst, ep);
    if (np != NULL) {
        FreeBlock(np);
        set->nElements--;
    }
}

static bool TestERef(setADT set, void *ep)
{
    return (FindBSTNode(set->bst, ep) != NULL);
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
 * Functions: NewSetIterator, AddElementToIterator
 * -----------------------------------------------
 * NewSetIterator is the function registered with the iterator
 * package.  An inorder walk of the tree delivers the elements
 * in increasing order, so the iterator list does not need to
 * sort them again.
 */

static iteratorADT NewSetIterator(void *collection)
{
    setADT set = collection;
    int elementSize;
    iteratorADT iterator;

    elementSize = (set->class == IntSet) ? sizeof (int) : sizeof (void *);
    iterator = NewIteratorList(elementSize, UnsortedFn);
    MapBST(AddElementToIterator, set->bst, InOrder, iterator);
    return (iterator);
}

static void AddElementToIterator(void *np, void *clientData)
{
    AddToIteratorList((iteratorADT) clientData, np);
}
