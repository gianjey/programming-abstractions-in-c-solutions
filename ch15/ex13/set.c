/*
 * File: set.c  (exercise 13)
 * --------------------------
 * Chapter 15, exercise 13.
 * This file is a hybrid implementation of the set.h interface
 * of the book (the interface is the one in setlib/set.h,
 * unchanged).  It is the tree-based package of setlib/set.c,
 * extended with the second representation discussed in section
 * 15.5 of the chapter:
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
 * from the speed): every exported function behaves in the same
 * way with both.  A set that has been converted stays a tree,
 * even if the elements that forced the conversion are deleted
 * later.
 *
 * Only four private functions know that there are two
 * representations: Holds, Admit and Drop, which test, add and
 * remove one element, and ForEachKey, which applies a function
 * to every element in increasing order.  The rest of the file
 * is written in terms of these four, except for the shortcuts
 * that combine two vectors directly.
 *
 * The characteristic vectors are those of exercise 12
 * (ex12/cvector.h); the trees are those of setlib/bst.h.
 */

#include <stdio.h>
#include <string.h>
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
 * This is the concrete type of a set.  The iterator package
 * requires its header to be the first field.
 *
 *   kind  -- class of the set (integers or pointers)
 *   order -- function that compares two elements
 *   size  -- number of elements, kept up to date in both forms
 *   width -- number of bytes in one element
 *   bits  -- the characteristic vector, or NULL
 *   tree  -- the binary search tree, or NULL
 *
 * Exactly one of bits and tree is in use at any time.
 */

struct setCDT {
    iteratorHeaderT header;
    setClassT kind;
    cmpFnT order;
    int size;
    int width;
    cVectorADT bits;
    bstADT tree;
};

/*
 * Type: combinationT
 * ------------------
 * This type names the three ways of combining two sets.
 */

typedef enum { Either, Both, FirstOnly } combinationT;

/*
 * Types: transferT, tallyT
 * ------------------------
 * These records are the client data of the two kinds of walks
 * over the elements of a set.  A transfer copies elements to
 * the set target; if filter is not NULL, an element is copied
 * only when its membership in filter is the one given by
 * member.  A tally counts the elements that do not belong to
 * the set other.
 */

typedef struct {
    setADT target;
    setADT filter;
    bool member;
} transferT;

typedef struct {
    setADT other;
    int absent;
} tallyT;

/* Private function prototypes */

static setADT EmptySet(setClassT kind, cmpFnT order);
static void Demand(setADT set, setClassT kind, string caller);
static void DemandSameKind(setADT s1, setADT s2, string caller);
static void KeepKey(void *np, void *kp, void *clientData);
static bool FitsInVector(int k);
static int Population(cVectorADT cv);
static void BecomeTree(setADT set);
static bool Holds(setADT set, void *kp);
static void Admit(setADT set, void *kp);
static void Drop(setADT set, void *kp);
static void ForEachKey(setADT set, nodeFnT fn, void *clientData);
static setADT Combine(setADT s1, setADT s2, combinationT how,
                      string caller);
static void Transfer(setADT source, setADT target, setADT filter,
                     bool member);
static void TransferKey(void *kp, void *clientData);
static void TallyKey(void *kp, void *clientData);
static iteratorADT SnapshotOfSet(void *collection);
static void SnapshotKey(void *kp, void *clientData);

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
    if (set->bits != NULL) FreeCVector(set->bits);
    if (set->tree != NULL) FreeBST(set->tree, NULL);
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

bool SetEqual(setADT s1, setADT s2)
{
    DemandSameKind(s1, s2, "SetEqual");
    return (s1->size == s2->size && IsSubset(s1, s2));
}

/*
 * Implementation notes: IsSubset
 * ------------------------------
 * When both sets are characteristic vectors, s1 is a subset of
 * s2 exactly when the difference s1 - s2 is empty, and the
 * difference is computed a word at a time.  In the other cases
 * the function counts the elements of s1 that s2 lacks; Holds
 * works whatever the representation of s2 is.
 */

bool IsSubset(setADT s1, setADT s2)
{
    cVectorADT extra;
    tallyT tally;

    DemandSameKind(s1, s2, "IsSubset");
    if (s1->size > s2->size) return (FALSE);
    if (s1->bits != NULL && s2->bits != NULL) {
        extra = CVectorDifference(s1->bits, s2->bits);
        tally.absent = Population(extra);
        FreeCVector(extra);
    } else {
        tally.other = s2;
        tally.absent = 0;
        ForEachKey(s1, TallyKey, &tally);
    }
    return (tally.absent == 0);
}

setADT Union(setADT s1, setADT s2)
{
    return (Combine(s1, s2, Either, "Union"));
}

setADT Intersection(setADT s1, setADT s2)
{
    return (Combine(s1, s2, Both, "Intersection"));
}

setADT SetDifference(setADT s1, setADT s2)
{
    return (Combine(s1, s2, FirstOnly, "SetDifference"));
}

/* The function for the test program (see setpriv.h) */

bool SetUsesCVector(setADT set)
{
    return (set->bits != NULL);
}

/* Private functions */

/*
 * Function: EmptySet
 * Usage: set = EmptySet(kind, order);
 * -----------------------------------
 * This function creates a set with no elements and chooses its
 * initial representation: a characteristic vector for an
 * integer set and a tree for a pointer set.
 */

static setADT EmptySet(setClassT kind, cmpFnT order)
{
    setADT set;

    set = New(setADT);
    set->kind = kind;
    set->order = order;
    set->size = 0;
    set->bits = NULL;
    set->tree = NULL;
    if (kind == IntSet) {
        set->width = sizeof (int);
        set->bits = NewCVector();
    } else {
        set->width = sizeof (void *);
        set->tree = NewBST(set->width, order, KeepKey);
    }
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
 * DemandSameKind verifies that two sets have the same class and
 * the same comparison function; the representation is not part
 * of the kind of a set and is not compared.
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
 * Function: KeepKey
 * ----------------
 * The tree package calls this function when it has created a
 * node for a key it did not have, and never otherwise, so this
 * is where the elements of a tree are counted.  The client data
 * of an insertion is the set that owns the tree.
 */

static void KeepKey(void *np, void *kp, void *clientData)
{
    setADT set;

    set = clientData;
    memcpy(np, kp, set->width);
    set->size++;
}

/*
 * Functions: FitsInVector, Population
 * Usage: if (FitsInVector(k)) . . .
 *        n = Population(cv);
 * -----------------------------------
 * FitsInVector returns TRUE if the integer k can be an element
 * of a characteristic vector.  Population returns the number of
 * elements of the set that a vector represents.
 */

static bool FitsInVector(int k)
{
    return (k >= 0 && k < RangeSize);
}

static int Population(cVectorADT cv)
{
    int k, n;

    n = 0;
    for (k = 0; k < RangeSize; k++) {
        if (CVectorTest(cv, k)) n++;
    }
    return (n);
}

/*
 * Function: BecomeTree
 * Usage: BecomeTree(set);
 * -----------------------
 * This function changes the representation of an integer set
 * from a characteristic vector to a binary search tree with the
 * same elements.  The size is set back to zero first, because
 * KeepKey counts the elements again as they enter the tree.
 */

static void BecomeTree(setADT set)
{
    cVectorADT old;
    int k;

    old = set->bits;
    set->bits = NULL;
    set->tree = NewBST(set->width, set->order, KeepKey);
    set->size = 0;
    for (k = 0; k < RangeSize; k++) {
        if (CVectorTest(old, k)) (void) InsertBSTNode(set->tree, &k, set);
    }
    FreeCVector(old);
}

/*
 * Functions: Holds, Admit, Drop
 * Usage: if (Holds(set, &element)) . . .
 *        Admit(set, &element);
 *        Drop(set, &element);
 * -------------------------------------
 * These functions test, add and remove the element stored at
 * address kp.  Each one deals with the characteristic vector
 * first; a set in that form is an integer set, so kp points to
 * an int.  Admit is the only place where a set changes
 * representation, which happens when the new element does not
 * fit in the vector.  Testing or removing a value that does not
 * fit needs no conversion, because such a value certainly is
 * not in a set stored as a vector.
 */

static bool Holds(setADT set, void *kp)
{
    int k;

    if (set->bits == NULL) return (FindBSTNode(set->tree, kp) != NULL);
    k = *((int *) kp);
    return (FitsInVector(k) && CVectorTest(set->bits, k));
}

static void Admit(setADT set, void *kp)
{
    if (set->bits != NULL && !FitsInVector(*((int *) kp))) {
        BecomeTree(set);
    }
    if (set->bits == NULL) {
        (void) InsertBSTNode(set->tree, kp, set);
    } else if (!Holds(set, kp)) {
        CVectorSet(set->bits, *((int *) kp));
        set->size++;
    }
}

static void Drop(setADT set, void *kp)
{
    void *np;

    if (!Holds(set, kp)) return;
    if (set->bits != NULL) {
        CVectorClear(set->bits, *((int *) kp));
    } else {
        np = DeleteBSTNode(set->tree, kp);
        FreeBlock(np);
    }
    set->size--;
}

/*
 * Function: ForEachKey
 * Usage: ForEachKey(set, fn, clientData);
 * ---------------------------------------
 * This function calls fn(kp, clientData) for every element of
 * the set, where kp is the address of the element.  In both
 * representations the elements are produced in increasing
 * order: by scanning the bits from 0 upward or by an inorder
 * walk of the tree.  The function fn must not change the set.
 */

static void ForEachKey(setADT set, nodeFnT fn, void *clientData)
{
    int k, key;

    if (set->bits == NULL) {
        MapBST(fn, set->tree, InOrder, clientData);
        return;
    }
    for (k = 0; k < RangeSize; k++) {
        if (CVectorTest(set->bits, k)) {
            key = k;
            fn(&key, clientData);
        }
    }
}

/*
 * Function: Combine
 * Usage: set = Combine(s1, s2, how, "Union");
 * -------------------------------------------
 * This function implements Union, Intersection and
 * SetDifference; the last argument is the name used in the
 * error message.
 *
 * If both arguments are characteristic vectors, the result is
 * obtained with the corresponding word-at-a-time function of
 * cvector.h and is itself a characteristic vector.
 *
 * Otherwise the result is filled element by element, exactly as
 * in setlib/set.c.  This path also covers two integer sets with
 * different representations, because it relies on Holds and
 * Admit only.  The result of this path starts as a vector, if
 * it is an integer set, and is converted by Admit if it turns
 * out to need an element outside the range; thus the
 * intersection of a tree with a vector, for example, is a
 * vector again.
 */

static setADT Combine(setADT s1, setADT s2, combinationT how,
                      string caller)
{
    setADT result;

    DemandSameKind(s1, s2, caller);
    result = EmptySet(s1->kind, s1->order);
    if (s1->bits != NULL && s2->bits != NULL) {
        FreeCVector(result->bits);
        switch (how) {
          case Either:
            result->bits = CVectorUnion(s1->bits, s2->bits);
            break;
          case Both:
            result->bits = CVectorIntersection(s1->bits, s2->bits);
            break;
          case FirstOnly:
            result->bits = CVectorDifference(s1->bits, s2->bits);
            break;
        }
        result->size = Population(result->bits);
    } else if (how == Either) {
        Transfer(s1, result, NULL, FALSE);
        Transfer(s2, result, NULL, FALSE);
    } else {
        Transfer(s1, result, s2, how == Both);
    }
    return (result);
}

/*
 * Functions: Transfer, TransferKey
 * Usage: Transfer(source, target, filter, member);
 * ------------------------------------------------
 * Transfer adds elements of source to target: all of them if
 * filter is NULL, otherwise those for which "belongs to filter"
 * has the truth value member.  TransferKey is the function
 * applied to each element of source.
 */

static void Transfer(setADT source, setADT target, setADT filter,
                     bool member)
{
    transferT transfer;

    transfer.target = target;
    transfer.filter = filter;
    transfer.member = member;
    ForEachKey(source, TransferKey, &transfer);
}

static void TransferKey(void *kp, void *clientData)
{
    transferT *tp;

    tp = clientData;
    if (tp->filter != NULL && Holds(tp->filter, kp) != tp->member) return;
    Admit(tp->target, kp);
}

/*
 * Function: TallyKey
 * ------------------
 * This function is applied to each element of a set by
 * IsSubset.  It counts the elements missing from the other set.
 */

static void TallyKey(void *kp, void *clientData)
{
    tallyT *tp;

    tp = clientData;
    if (!Holds(tp->other, kp)) tp->absent++;
}

/*
 * Functions: SnapshotOfSet, SnapshotKey
 * -------------------------------------
 * SnapshotOfSet is the function that EmptySet registers with
 * the iterator package: it creates the iterator for a set.
 * ForEachKey supplies the elements in increasing order whatever
 * the representation is, so the iterator is told not to sort
 * them and iteration looks the same to the client before and
 * after a conversion.
 */

static iteratorADT SnapshotOfSet(void *collection)
{
    setADT set;
    iteratorADT snapshot;

    set = collection;
    snapshot = NewIteratorList(set->width, UnsortedFn);
    ForEachKey(set, SnapshotKey, snapshot);
    return (snapshot);
}

static void SnapshotKey(void *kp, void *clientData)
{
    AddToIteratorList(clientData, kp);
}
