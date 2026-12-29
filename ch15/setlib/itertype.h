/*
 * File: itertype.h
 * ----------------
 * This interface is for the implementors of collection types,
 * not for the programs that merely use iterators.  It follows
 * the itertype.h interface of section 15.4 of the book.  A
 * package makes its type iterable in three steps:
 *
 * 1. it puts an iteratorHeaderT at the very beginning of the
 *    concrete record of the type;
 * 2. its constructor calls EnableIteration, giving the function
 *    that creates an iterator for a value of the type;
 * 3. that function calls NewIteratorList, then AddToIteratorList
 *    once per element, and returns the iterator.
 */

#ifndef _itertype_h
#define _itertype_h

#include "genlib.h"
#include "iterator.h"
#include "cmpfn.h"

/*
 * Type: newIteratorFnT
 * --------------------
 * This is the class of functions that create an iterator for a
 * collection.
 */

typedef iteratorADT (*newIteratorFnT)(void *collection);

/*
 * Constant: UnsortedFn
 * --------------------
 * This null function pointer is passed to NewIteratorList in
 * place of a comparison function when the elements must stay in
 * the order in which they are added.
 */

#define UnsortedFn ((cmpFnT) 0)

/*
 * Type: iteratorHeaderT
 * ---------------------
 * This record must be the first field of the concrete structure
 * of every collection type.
 */

typedef struct {
    unsigned long password;
    newIteratorFnT newFn;
} iteratorHeaderT;

/*
 * Function: EnableIteration
 * Usage: EnableIteration(collection, newFn);
 * ------------------------------------------
 * This function initializes the header of the collection so
 * that NewIterator can recognize it and call newFn.
 */

void EnableIteration(void *collection, newIteratorFnT newFn);

/*
 * Function: NewIteratorList
 * Usage: iterator = NewIteratorList(sizeof (type), cmpFn);
 * --------------------------------------------------------
 * This function creates an iterator with no elements.  The
 * first argument is the size of one element.  The second is the
 * comparison function that defines the order of the elements,
 * or UnsortedFn to keep them in order of arrival.
 */

iteratorADT NewIteratorList(int size, cmpFnT cmpFn);

/*
 * Function: AddToIteratorList
 * Usage: AddToIteratorList(iterator, &element);
 * ---------------------------------------------
 * This function copies the element stored at address ep into
 * the list of the iterator.
 */

void AddToIteratorList(iteratorADT iterator, void *ep);

#endif
