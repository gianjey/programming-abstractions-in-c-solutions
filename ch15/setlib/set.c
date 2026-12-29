/*
 * File: set.c
 * -----------
 * This file implements the set.h interface.  It adopts the
 * strategy of section 15.3 of the book, which stores the
 * elements of a set as the keys of a binary search tree (bst.h)
 * and makes the set a collection type for iterator.h; the code
 * itself was written for this repository.
 *
 * A node of the tree contains nothing but its key, which is an
 * int in an integer set and a pointer in a pointer set.  The
 * set remembers the size of its keys, so the code below never
 * has to ask which of the two it is dealing with: an element is
 * always handled through its address, the way the tree package
 * and the comparison functions want it.  For the same reason
 * the address of a node of one set can be given directly as the
 * key to insert into, or look up in, another set of the same
 * kind, and the operations on whole sets are written as walks
 * of the tree of one operand.
 */

#include <stdio.h>
#include <string.h>
#include "genlib.h"
#include "cmpfn.h"
#include "bst.h"
#include "iterator.h"
#include "itertype.h"
#include "set.h"

/*
 * Type: setCDT
 * ------------
 * This is the concrete type of a set.  The iterator package
 * requires its header to be the first field.
 *
 *   kind  -- class of the set (integers or pointers)
 *   order -- function that compares two elements
 *   tree  -- binary search tree whose keys are the elements
 *   size  -- number of elements
 *   width -- number of bytes in one element
 */

struct setCDT {
    iteratorHeaderT header;
    setClassT kind;
    cmpFnT order;
    bstADT tree;
    int size;
    int width;
};

/*
 * Type: transferT
 * ---------------
 * This record is the client data of a walk that copies elements
 * from one set to another.  If filter is not NULL, an element
 * is copied only when its membership in filter is the one given
 * by member.
 */

typedef struct {
    setADT target;
    setADT filter;
    bool member;
} transferT;

/*
 * Type: tallyT
 * ------------
 * This record is the client data of a walk that counts the
 * elements that do not belong to another set.
 */

typedef struct {
    setADT other;
    int absent;
} tallyT;

/* Private function prototypes */

static setADT EmptySet(setClassT kind, cmpFnT order);
static void Demand(setADT set, setClassT kind, string caller);
static void DemandSameKind(setADT s1, setADT s2, string caller);
static void KeepKey(void *np, void *kp, void *clientData);
static bool Holds(setADT set, void *kp);
static void Drop(setADT set, void *kp);
static void Transfer(setADT source, setADT target, setADT filter,
                     bool member);
static void TransferKey(void *np, void *clientData);
static void TallyKey(void *np, void *clientData);
static iteratorADT SnapshotOfSet(void *collection);
static void SnapshotKey(void *np, void *clientData);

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
    FreeBST(set->tree, NULL);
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
    (void) InsertBSTNode(set->tree, &element, set);
}

void AddPtrElement(setADT set, void *element)
{
    Demand(set, PtrSet, "AddPtrElement");
    (void) InsertBSTNode(set->tree, &element, set);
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
 * A set with more elements than another cannot be contained in
 * it, so IsSubset walks the tree of s1 only when the sizes
 * allow a positive answer; the walk counts the elements of s1
 * that s2 lacks.  Two sets are equal when they have the same
 * size and one is contained in the other.
 */

bool SetEqual(setADT s1, setADT s2)
{
    DemandSameKind(s1, s2, "SetEqual");
    return (s1->size == s2->size && IsSubset(s1, s2));
}

bool IsSubset(setADT s1, setADT s2)
{
    tallyT tally;

    DemandSameKind(s1, s2, "IsSubset");
    if (s1->size > s2->size) return (FALSE);
    tally.other = s2;
    tally.absent = 0;
    MapBST(TallyKey, s1->tree, InOrder, &tally);
    return (tally.absent == 0);
}

/*
 * Implementation notes: Union, Intersection, SetDifference
 * --------------------------------------------------------
 * Each result starts as an empty set of the same kind as the
 * operands and is filled by Transfer.  The union receives all
 * the elements of both operands (the tree ignores the ones it
 * already has).  The other two results are selections from s1:
 * the elements that are also in s2, and the ones that are not.
 */

setADT Union(setADT s1, setADT s2)
{
    setADT result;

    DemandSameKind(s1, s2, "Union");
    result = EmptySet(s1->kind, s1->order);
    Transfer(s1, result, NULL, FALSE);
    Transfer(s2, result, NULL, FALSE);
    return (result);
}

setADT Intersection(setADT s1, setADT s2)
{
    setADT result;

    DemandSameKind(s1, s2, "Intersection");
    result = EmptySet(s1->kind, s1->order);
    Transfer(s1, result, s2, TRUE);
    return (result);
}

setADT SetDifference(setADT s1, setADT s2)
{
    setADT result;

    DemandSameKind(s1, s2, "SetDifference");
    result = EmptySet(s1->kind, s1->order);
    Transfer(s1, result, s2, FALSE);
    return (result);
}

/* Private functions */

/*
 * Function: EmptySet
 * Usage: set = EmptySet(kind, order);
 * -----------------------------------
 * This function creates a set with no elements.  Both
 * constructors, and the functions that return a new set, use
 * it.
 */

static setADT EmptySet(setClassT kind, cmpFnT order)
{
    setADT set;

    set = New(setADT);
    set->kind = kind;
    set->order = order;
    set->size = 0;
    set->width = (kind == IntSet) ? sizeof (int) : sizeof (void *);
    set->tree = NewBST(set->width, order, KeepKey);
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
 * Function: KeepKey
 * ----------------
 * The tree package calls this function when it has created a
 * node for a key it did not have, and never otherwise, which
 * makes it the place to count the elements.  The client data of
 * an insertion is the set that owns the tree.
 */

static void KeepKey(void *np, void *kp, void *clientData)
{
    setADT set;

    set = clientData;
    memcpy(np, kp, set->width);
    set->size++;
}

/*
 * Functions: Holds, Drop
 * Usage: if (Holds(set, &element)) . . .
 *        Drop(set, &element);
 * --------------------------------------
 * Holds returns TRUE if the element stored at address kp
 * belongs to the set.  Drop removes it, if it is there: the
 * tree package only detaches the node, which must then be
 * freed here.
 */

static bool Holds(setADT set, void *kp)
{
    return (FindBSTNode(set->tree, kp) != NULL);
}

static void Drop(setADT set, void *kp)
{
    void *np;

    np = DeleteBSTNode(set->tree, kp);
    if (np == NULL) return;
    FreeBlock(np);
    set->size--;
}

/*
 * Functions: Transfer, TransferKey
 * Usage: Transfer(source, target, filter, member);
 * ------------------------------------------------
 * Transfer adds elements of source to target: all of them if
 * filter is NULL, otherwise those for which "belongs to filter"
 * has the truth value member.  TransferKey is the function
 * applied to each node of the tree of source.
 */

static void Transfer(setADT source, setADT target, setADT filter,
                     bool member)
{
    transferT transfer;

    transfer.target = target;
    transfer.filter = filter;
    transfer.member = member;
    MapBST(TransferKey, source->tree, InOrder, &transfer);
}

static void TransferKey(void *np, void *clientData)
{
    transferT *tp;

    tp = clientData;
    if (tp->filter != NULL && Holds(tp->filter, np) != tp->member) return;
    (void) InsertBSTNode(tp->target->tree, np, tp->target);
}

/*
 * Function: TallyKey
 * ------------------
 * This function is applied to each node of a tree by IsSubset.
 * It counts the keys that are missing from the other set.
 */

static void TallyKey(void *np, void *clientData)
{
    tallyT *tp;

    tp = clientData;
    if (!Holds(tp->other, np)) tp->absent++;
}

/*
 * Functions: SnapshotOfSet, SnapshotKey
 * -------------------------------------
 * SnapshotOfSet is the function that EmptySet registers with
 * the iterator package: it creates the iterator for a set.  The
 * keys are appended during an inorder walk of the tree, which
 * meets them in increasing order, so the iterator is told not
 * to sort them.
 */

static iteratorADT SnapshotOfSet(void *collection)
{
    setADT set;
    iteratorADT snapshot;

    set = collection;
    snapshot = NewIteratorList(set->width, UnsortedFn);
    MapBST(SnapshotKey, set->tree, InOrder, snapshot);
    return (snapshot);
}

static void SnapshotKey(void *np, void *clientData)
{
    AddToIteratorList(clientData, np);
}
