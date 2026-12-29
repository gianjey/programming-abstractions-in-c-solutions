/*
 * File: itertype.h
 * ----------------
 * Support module for the Chapter 16 solutions.  The interface follows
 * the itertype.h interface of Chapter 15 of the book, which is the
 * one used by packages that export a collection type.  Such a package
 *
 *   1. puts an iteratorHeaderT at the very beginning of its concrete
 *      structure;
 *   2. calls EnableIteration in its constructor;
 *   3. supplies a function that builds an iterator by calling
 *      NewIteratorList once and AddToIteratorList for each element.
 */

#ifndef _itertype_h
#define _itertype_h

#include "genlib.h"
#include "iterator.h"
#include "cmpfn.h"

/*
 * Type: newIteratorFnT
 * --------------------
 * The class of functions that create an iterator for a collection.
 */

typedef iteratorADT (*newIteratorFnT)(void *collection);

/*
 * Constant: UnsortedFn
 * --------------------
 * Passed in place of a comparison function to keep the elements in
 * the order in which they are added.
 */

#define UnsortedFn ((cmpFnT) 0)

/*
 * Type: iteratorHeaderT
 * ---------------------
 * This structure must be the first field of any collection type.
 */

typedef struct {
    unsigned long password;
    newIteratorFnT newFn;
} iteratorHeaderT;

/*
 * Function: EnableIteration
 * Usage: EnableIteration(collection, newFn);
 * ------------------------------------------
 * Initializes the header of the collection so that NewIterator calls
 * newFn to create iterators for it.
 */

void EnableIteration(void *collection, newIteratorFnT newFn);

/*
 * Function: NewIteratorList
 * Usage: iterator = NewIteratorList(sizeof (type), cmpFn);
 * --------------------------------------------------------
 * Creates an iterator with no elements.  The first argument is the
 * size of an element; the second is the comparison function used to
 * keep the elements sorted, or UnsortedFn.
 */

iteratorADT NewIteratorList(int size, cmpFnT cmpFn);

/*
 * Function: AddToIteratorList
 * Usage: AddToIteratorList(iterator, &element);
 * ---------------------------------------------
 * Adds a copy of the element addressed by ep to the iterator.
 */

void AddToIteratorList(iteratorADT iterator, void *ep);

#endif
