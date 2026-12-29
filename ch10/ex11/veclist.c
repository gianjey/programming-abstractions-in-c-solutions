/*
 * File: veclist.c
 * ---------------
 * Chapter 10, exercise 11 (linked-list version).
 *
 * Implementation of the vector.h interface in which the
 * elements are stored in a singly linked list.  The list
 * begins with a dummy cell, as in the list-based editor buffer
 * of Chapter 9: the cell in front of position pos then always
 * exists, so insertion and deletion at position 0 need no
 * special treatment.  The number of elements is kept in the
 * record, which makes VectorLength a constant-time operation.
 *
 * Reaching position n requires following n links, so
 * NthElement, InsertElement and DeleteElement take time
 * proportional to the position; once the place is found, the
 * insertion or deletion itself is a constant-time change of
 * pointers and no element has to move.
 */

#include <stdio.h>
#include "genlib.h"
#include "vector.h"

/*
 * Type: cellT
 * -----------
 * One cell of the list.
 */

typedef struct cellT {
    vectorElementT value;
    struct cellT *link;
} cellT;

/*
 * Type: vectorCDT
 * ---------------
 * start -- the dummy cell; the element at position 0 is in the
 *          cell that follows it
 * count -- number of elements
 */

struct vectorCDT {
    cellT *start;
    int count;
};

/* Private function prototypes */

static cellT *CellBefore(vectorADT vec, int pos);

/* Exported entries */

vectorADT NewVector(void)
{
    vectorADT vec;

    vec = New(vectorADT);
    vec->start = New(cellT *);
    vec->start->value = NULL;
    vec->start->link = NULL;
    vec->count = 0;
    return (vec);
}

void FreeVector(vectorADT vec)
{
    cellT *cp, *next;

    for (cp = vec->start; cp != NULL; cp = next) {
        next = cp->link;
        FreeBlock(cp);
    }
    FreeBlock(vec);
}

int VectorLength(vectorADT vec)
{
    return (vec->count);
}

vectorElementT NthElement(vectorADT vec, int n)
{
    if (n < 0 || n >= vec->count) {
        Error("NthElement: index out of range");
    }
    return (CellBefore(vec, n)->link->value);
}

void InsertElement(vectorADT vec, vectorElementT element, int pos)
{
    cellT *cp, *prev;

    if (pos < 0 || pos > vec->count) {
        Error("InsertElement: position out of range");
    }
    prev = CellBefore(vec, pos);
    cp = New(cellT *);
    cp->value = element;
    cp->link = prev->link;
    prev->link = cp;
    vec->count++;
}

void DeleteElement(vectorADT vec, int pos)
{
    cellT *cp, *prev;

    if (pos < 0 || pos >= vec->count) {
        Error("DeleteElement: position out of range");
    }
    prev = CellBefore(vec, pos);
    cp = prev->link;
    prev->link = cp->link;
    FreeBlock(cp);
    vec->count--;
}

/* Private functions */

/*
 * Function: CellBefore
 * Usage: prev = CellBefore(vec, pos);
 * -----------------------------------
 * Returns the cell that precedes position pos: the dummy cell
 * for position 0, the cell of element pos - 1 otherwise.  The
 * caller guarantees that pos is between 0 and the length.
 */

static cellT *CellBefore(vectorADT vec, int pos)
{
    cellT *cp;
    int i;

    cp = vec->start;
    for (i = 0; i < pos; i++) {
        cp = cp->link;
    }
    return (cp);
}
