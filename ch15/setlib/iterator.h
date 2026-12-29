/*
 * File: iterator.h
 * ----------------
 * This interface exports the polymorphic iterator described in
 * section 15.4 of the book: the same three functions step
 * through the elements of any collection type (a set, a symbol
 * table, ...) that has been prepared for iteration with the
 * tools in itertype.h.  The usual idiom is
 *
 *     iterator = NewIterator(collection);
 *     while (StepIterator(iterator, &element)) {
 *         . . . body of the loop, which uses element . . .
 *     }
 *     FreeIterator(iterator);
 *
 * The iterator works on a snapshot taken by NewIterator, so the
 * loop may change the collection.
 */

#ifndef _iterator_h
#define _iterator_h

#include "genlib.h"

/*
 * Type: iteratorADT
 * -----------------
 * This is the abstract type of an iterator.
 */

typedef struct iteratorCDT *iteratorADT;

/*
 * Function: NewIterator
 * Usage: iterator = NewIterator(collection);
 * ------------------------------------------
 * This function creates an iterator for the collection, which
 * must be a value of a type that supports iteration.  Any other
 * argument is reported as an error.
 */

iteratorADT NewIterator(void *collection);

/*
 * Function: StepIterator
 * Usage: while (StepIterator(iterator, &element)) . . .
 * -----------------------------------------------------
 * This function stores the next element in the variable whose
 * address is ep and returns TRUE.  When no elements are left it
 * returns FALSE and stores nothing.  The variable must have the
 * element type of the collection (int for integer sets, a
 * pointer for pointer sets, string for symbol tables).
 */

bool StepIterator(iteratorADT iterator, void *ep);

/*
 * Function: FreeIterator
 * Usage: FreeIterator(iterator);
 * ------------------------------
 * This function frees the storage of the iterator.
 */

void FreeIterator(iteratorADT iterator);

#endif
