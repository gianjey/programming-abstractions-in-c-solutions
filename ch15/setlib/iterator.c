/*
 * File: iterator.c
 * ----------------
 * This file implements both the iterator.h and the itertype.h
 * interfaces.  The design is the one described in section 15.4
 * of the book: NewIterator does all the work by building a
 * linked list that holds a copy of every element, and
 * StepIterator hands the copies out one at a time.
 */

#include <stdio.h>
#include <string.h>
#include "genlib.h"
#include "cmpfn.h"
#include "iterator.h"
#include "itertype.h"

/*
 * Constant: IteratorPassword
 * --------------------------
 * This unlikely bit pattern marks the header of a value on
 * which iteration has been enabled.
 */

#define IteratorPassword 3141592653UL

/*
 * Types: cellT, iteratorCDT
 * -------------------------
 * A cell of the list has only its link as a declared field,
 * because the size of an element is known only at run time; the
 * element is stored in the bytes that follow the link, which are
 * allocated together with the cell.  The iterator remembers the
 * last cell as well as the first, so that an element that
 * belongs at the end can be added without walking the list.
 */

typedef struct cellT {
    struct cellT *link;
} cellT;

struct iteratorCDT {
    int elementSize;
    cmpFnT cmpFn;
    cellT *head, *tail;
};

/* Private function prototypes */

static void *CellData(cellT *cp);

/* Part 1 -- the iterator.h interface */

iteratorADT NewIterator(void *collection)
{
    iteratorHeaderT *hp;

    hp = collection;
    if (hp == NULL || hp->password != IteratorPassword) {
        Error("NewIterator: Iteration is not defined for this type");
    }
    return (hp->newFn(collection));
}

bool StepIterator(iteratorADT iterator, void *ep)
{
    cellT *cp;

    cp = iterator->head;
    if (cp == NULL) {
        iterator->tail = NULL;
        return (FALSE);
    }
    memcpy(ep, CellData(cp), iterator->elementSize);
    iterator->head = cp->link;
    FreeBlock(cp);
    return (TRUE);
}

void FreeIterator(iteratorADT iterator)
{
    cellT *cp;

    while ((cp = iterator->head) != NULL) {
        iterator->head = cp->link;
        FreeBlock(cp);
    }
    FreeBlock(iterator);
}

/* Part 2 -- the itertype.h interface */

void EnableIteration(void *collection, newIteratorFnT newFn)
{
    iteratorHeaderT *hp;

    hp = collection;
    hp->password = IteratorPassword;
    hp->newFn = newFn;
}

iteratorADT NewIteratorList(int size, cmpFnT cmpFn)
{
    iteratorADT iterator;

    iterator = New(iteratorADT);
    iterator->elementSize = size;
    iterator->cmpFn = cmpFn;
    iterator->head = iterator->tail = NULL;
    return (iterator);
}

/*
 * Implementation notes: AddToIteratorList
 * ---------------------------------------
 * The new element goes at the end of the list when the list is
 * unsorted or when the element is not smaller than the current
 * last one; this test makes the insertion of elements that
 * arrive already sorted a constant-time operation.  Otherwise
 * the function looks for the first cell that holds a larger
 * element and inserts the new cell before it.
 */

void AddToIteratorList(iteratorADT iterator, void *ep)
{
    cellT *np, **pp;

    np = GetBlock(sizeof (cellT) + iterator->elementSize);
    memcpy(CellData(np), ep, iterator->elementSize);
    if (iterator->head == NULL) {
        np->link = NULL;
        iterator->head = iterator->tail = np;
    } else if (iterator->cmpFn == UnsortedFn
               || iterator->cmpFn(ep, CellData(iterator->tail)) >= 0) {
        np->link = NULL;
        iterator->tail->link = np;
        iterator->tail = np;
    } else {
        pp = &iterator->head;
        while (iterator->cmpFn(ep, CellData(*pp)) >= 0) {
            pp = &(*pp)->link;
        }
        np->link = *pp;
        *pp = np;
    }
}

/* Private functions */

/*
 * Function: CellData
 * Usage: dp = CellData(cp);
 * -------------------------
 * This function returns the address of the element stored in a
 * cell, which is the first byte after the link field.
 */

static void *CellData(cellT *cp)
{
    return ((char *) cp + sizeof (cellT));
}
