/*
 * File: set.c  (exercise 13)
 * --------------------------
 * Chapter 15, exercise 13.
 * This file is a hybrid implementation of the set.h interface
 * of the book (the interface is the one in setlib/set.h,
 * unchanged).  It combines the two representations discussed in
 * the chapter:
 *
 * - An integer set starts its life as a characteristic vector
 *   of RangeSize (256) bits, which makes the basic operations
 *   take constant time and lets union, intersection and
 *   difference work a whole word at a time.
 *
 * - As soon as the client adds an integer outside the range
 *   [0, RangeSize - 1], the set is converted into a binary
 *   search tree, the general representation of section 15.3.
 *   Pointer sets always use a tree.
 *
 * The client cannot tell which representation a set has (apart
 * from the speed): every exported function checks the current
 * representation and behaves in the same way with both.  A set
 * that has been converted stays a tree, even if the elements
 * that forced the conversion are deleted later.
 *
 * The characteristic vectors are those of exercise 12
 * (ex12/cvector.h); the trees are those of setlib/bst.h.
 */

#include <stdio.h>
#include "genlib.h"
#include "cmpfn.h"
#include "bst.h"
#include "cvector.h"
#include "iterator.h"
#include "itertype.h"
#include "set.h"
#include "setpriv.h"

/*
 * Type: setCDT
 * ------------
 * This is the concrete type of a set.  Exactly one of the
 * fields cv and bst is in use and the other is NULL; the set is
 * in characteristic-vector form when cv is not NULL.  The
 * number of elements is kept up to date in both forms.  The
 * iterator header must be the first field.
 */

struct setCDT {
    iteratorHeaderT header;
    setClassT class;
    cmpFnT cmpFn;
    int nElements;
    cVectorADT cv;
    bstADT bst;
};

/*
 * Type: setElementT
 * -----------------
 * A variable of this type has room for an element of either
 * class.
 */

typedef union {
    int intRep;
    void *ptrRep;
} setElementT;

/*
 * Type: operationT
 * ----------------
 * This type names the three operations that combine two sets.
 */

typedef enum { UnionOp, IntersectionOp, DifferenceOp } operationT;

/* Private function prototypes */

static setADT NewSet(setClassT class, cmpFnT cmpFn);
static void InitSetNodeFn(void *np, void *kp, void *clientData);
static void FreeNodeFn(void *np, void *clientData);
static bool InCVectorRange(int k);
static void ConvertToBST(setADT set);
static int CountBits(cVectorADT cv);
static void AddERef(setADT set, void *ep);
static void DeleteERef(setADT set, void *ep);
static bool TestERef(setADT set, void *ep);
static setADT Combine(setADT s1, setADT s2, operationT op, string name);
static void AddAllElements(setADT set, setADT source);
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
    if (set->cv != NULL) {
        FreeCVector(set->cv);
    } else {
        FreeBST(set->bst, FreeNodeFn);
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

bool SetEqual(setADT s1, setADT s2)
{
    CheckSameType(s1, s2, "SetEqual");
    return (s1->nElements == s2->nElements && IsSubset(s1, s2));
}

/*
 * Implementation notes: IsSubset
 * ------------------------------
 * When both sets are characteristic vectors, s1 is a subset of
 * s2 exactly when the difference s1 - s2 is empty, and the
 * difference is computed a word at a time.  In the other cases
 * the function tests the elements of s1 one by one; TestERef
 * works whatever the representation of s2 is.
 */

bool IsSubset(setADT s1, setADT s2)
{
    iteratorADT iterator;
    setElementT element;
    cVectorADT difference;
    bool result;

    CheckSameType(s1, s2, "IsSubset");
    if (s1->nElements > s2->nElements) return (FALSE);
    if (s1->cv != NULL && s2->cv != NULL) {
        difference = CVectorDifference(s1->cv, s2->cv);
        result = (CountBits(difference) == 0);
        FreeCVector(difference);
        return (result);
    }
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
    return (Combine(s1, s2, UnionOp, "Union"));
}

setADT Intersection(setADT s1, setADT s2)
{
    return (Combine(s1, s2, IntersectionOp, "Intersection"));
}

setADT SetDifference(setADT s1, setADT s2)
{
    return (Combine(s1, s2, DifferenceOp, "SetDifference"));
}

/* The function for the test program (see setpriv.h) */

bool SetUsesCVector(setADT set)
{
    return (set->cv != NULL);
}

/* Private functions */

/*
 * Function: NewSet
 * Usage: set = NewSet(class, cmpFn);
 * ----------------------------------
 * This function is the common part of the two constructors.  It
 * chooses the initial representation: a characteristic vector
 * for an integer set and a tree for a pointer set.
 */

static setADT NewSet(setClassT class, cmpFnT cmpFn)
{
    setADT set;

    set = New(setADT);
    EnableIteration(set, NewSetIterator);
    set->class = class;
    set->cmpFn = cmpFn;
    set->nElements = 0;
    if (class == IntSet) {
        set->cv = NewCVector();
        set->bst = NULL;
    } else {
        set->cv = NULL;
        set->bst = NewBST(sizeof (setElementT), cmpFn, InitSetNodeFn);
    }
    return (set);
}

/*
 * Functions: InitSetNodeFn, FreeNodeFn
 * ------------------------------------
 * These are the callback functions the tree package needs.  The
 * first one is called only when a node is really created, so it
 * is the place where a new element of a tree is counted; its
 * client data is the set.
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
 * Function: InCVectorRange
 * Usage: if (InCVectorRange(k)) . . .
 * -----------------------------------
 * This function returns TRUE if the integer k can be stored in
 * a characteristic vector.
 */

static bool InCVectorRange(int k)
{
    return (k >= 0 && k < RangeSize);
}

/*
 * Function: ConvertToBST
 * Usage: ConvertToBST(set);
 * -------------------------
 * This function changes the representation of an integer set
 * from a characteristic vector to a binary search tree with the
 * same elements.  The element count is reset first because the
 * node initialization function counts the elements again as
 * they are inserted into the tree.
 */

static void ConvertToBST(setADT set)
{
    cVectorADT cv;
    int k;

    cv = set->cv;
    set->cv = NULL;
    set->bst = NewBST(sizeof (setElementT), set->cmpFn, InitSetNodeFn);
    set->nElements = 0;
    for (k = 0; k < RangeSize; k++) {
        if (CVectorTest(cv, k)) (void) InsertBSTNode(set->bst, &k, set);
    }
    FreeCVector(cv);
}

/*
 * Function: CountBits
 * Usage: n = CountBits(cv);
 * -------------------------
 * This function returns the number of elements in the set
 * represented by a characteristic vector.
 */

static int CountBits(cVectorADT cv)
{
    int k, count;

    count = 0;
    for (k = 0; k < RangeSize; k++) {
        if (CVectorTest(cv, k)) count++;
    }
    return (count);
}

/*
 * Functions: AddERef, DeleteERef, TestERef
 * ----------------------------------------
 * These functions do the work of the exported functions with
 * the same purpose; they take the address of the element.  Each
 * one begins with the case of the characteristic vector, which
 * can only occur for an integer set.  AddERef is the one place
 * where a set changes representation: that happens when the
 * new element does not fit in the vector.  Deleting or testing
 * an out-of-range value needs no conversion, because such a
 * value certainly is not in a set stored as a vector.
 */

static void AddERef(setADT set, void *ep)
{
    int k;

    if (set->cv != NULL) {
        k = *((int *) ep);
        if (InCVectorRange(k)) {
            if (!CVectorTest(set->cv, k)) {
                CVectorSet(set->cv, k);
                set->nElements++;
            }
            return;
        }
        ConvertToBST(set);
    }
    (void) InsertBSTNode(set->bst, ep, set);
}

static void DeleteERef(setADT set, void *ep)
{
    void *np;
    int k;

    if (set->cv != NULL) {
        k = *((int *) ep);
        if (InCVectorRange(k) && CVectorTest(set->cv, k)) {
            CVectorClear(set->cv, k);
            set->nElements--;
        }
        return;
    }
    np = DeleteBSTNode(set->bst, ep);
    if (np != NULL) {
        FreeBlock(np);
        set->nElements--;
    }
}

static bool TestERef(setADT set, void *ep)
{
    int k;

    if (set->cv != NULL) {
        k = *((int *) ep);
        return (InCVectorRange(k) && CVectorTest(set->cv, k));
    }
    return (FindBSTNode(set->bst, ep) != NULL);
}

/*
 * Function: Combine
 * Usage: set = Combine(s1, s2, op, "Union");
 * ------------------------------------------
 * This function implements Union, Intersection and
 * SetDifference; the last argument is the name used in the
 * error message.
 *
 * If both arguments are characteristic vectors, the result is
 * obtained with the corresponding word-at-a-time function of
 * cvector.h and is itself a characteristic vector.
 *
 * Otherwise the function uses the general algorithm, which goes
 * through the elements with an iterator.  This path also covers
 * the case of two integer sets with different representations,
 * because it is written with AddERef and TestERef only.  The
 * result of the general path starts as a vector, if it is an
 * integer set, and is converted by AddERef if it turns out to
 * need an element outside the range; thus the intersection of a
 * tree with a vector, for example, is a vector again.
 */

static setADT Combine(setADT s1, setADT s2, operationT op, string name)
{
    iteratorADT iterator;
    setElementT element;
    setADT set;
    bool inS2;

    CheckSameType(s1, s2, name);
    set = NewSet(s1->class, s1->cmpFn);
    if (s1->cv != NULL && s2->cv != NULL) {
        FreeCVector(set->cv);
        switch (op) {
          case UnionOp:
            set->cv = CVectorUnion(s1->cv, s2->cv);
            break;
          case IntersectionOp:
            set->cv = CVectorIntersection(s1->cv, s2->cv);
            break;
          case DifferenceOp:
            set->cv = CVectorDifference(s1->cv, s2->cv);
            break;
        }
        set->nElements = CountBits(set->cv);
        return (set);
    }
    if (op == UnionOp) {
        AddAllElements(set, s1);
        AddAllElements(set, s2);
    } else {
        iterator = NewIterator(s1);
        while (StepIterator(iterator, &element)) {
            inS2 = TestERef(s2, &element);
            if (inS2 == (op == IntersectionOp)) AddERef(set, &element);
        }
        FreeIterator(iterator);
    }
    return (set);
}

/*
 * Function: AddAllElements
 * Usage: AddAllElements(set, source);
 * -----------------------------------
 * This function adds every element of source to set.
 */

static void AddAllElements(setADT set, setADT source)
{
    iteratorADT iterator;
    setElementT element;

    iterator = NewIterator(source);
    while (StepIterator(iterator, &element)) {
        AddERef(set, &element);
    }
    FreeIterator(iterator);
}

/*
 * Function: CheckSameType
 * Usage: CheckSameType(s1, s2, "Union");
 * --------------------------------------
 * This function reports an error, which mentions the name of
 * the calling function, unless the two sets have the same class
 * and the same comparison function.  The representation is not
 * part of the type of a set and is not compared.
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
 * package.  In both representations the elements are produced
 * in increasing order (by scanning the bits from 0 upward or by
 * an inorder walk of the tree), so the iterator list is not
 * asked to sort them and iteration looks the same to the client
 * before and after a conversion.
 */

static iteratorADT NewSetIterator(void *collection)
{
    setADT set = collection;
    int elementSize, k;
    iteratorADT iterator;

    elementSize = (set->class == IntSet) ? sizeof (int) : sizeof (void *);
    iterator = NewIteratorList(elementSize, UnsortedFn);
    if (set->cv != NULL) {
        for (k = 0; k < RangeSize; k++) {
            if (CVectorTest(set->cv, k)) AddToIteratorList(iterator, &k);
        }
    } else {
        MapBST(AddElementToIterator, set->bst, InOrder, iterator);
    }
    return (iterator);
}

static void AddElementToIterator(void *np, void *clientData)
{
    AddToIteratorList((iteratorADT) clientData, np);
}
