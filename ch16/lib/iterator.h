/*
 * File: iterator.h
 * ----------------
 * Support module for the Chapter 16 solutions.  The interface follows
 * the polymorphic iterator interface of Chapter 15 of the book: an
 * iterator steps through the elements of any collection type (sets,
 * symbol tables and, in exercise 14, graphs and nodes).
 */

#ifndef _iterator_h
#define _iterator_h

#include "genlib.h"

/*
 * Type: iteratorADT
 * -----------------
 * The abstract type of an iterator.
 */

typedef struct iteratorCDT *iteratorADT;

/*
 * Functions: NewIterator, StepIterator, FreeIterator
 * Usage: iterator = NewIterator(collection);
 *        while (StepIterator(iterator, &element)) { . . . }
 *        FreeIterator(iterator);
 * --------------------------------------------------
 * NewIterator creates an iterator for the collection, which must
 * be a value of a collection type.  The iterator works on a snapshot
 * of the elements taken when it is created.  StepIterator stores the
 * next element in the variable whose address is ep and returns TRUE,
 * or returns FALSE when no elements remain.  FreeIterator releases
 * the storage of the iterator.
 */

iteratorADT NewIterator(void *collection);
bool StepIterator(iteratorADT iterator, void *ep);
void FreeIterator(iteratorADT iterator);

#endif
