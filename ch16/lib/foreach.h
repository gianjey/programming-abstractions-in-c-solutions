/*
 * File: foreach.h
 * ---------------
 * Support module for the Chapter 16 solutions.  It provides the
 * foreach statement that the book uses with collection types:
 *
 *     foreach (element in collection) {
 *         . . . body . . .
 *     }
 *
 * The statement creates an iterator for the collection, runs the body
 * once for each element, and frees the iterator when the elements
 * are exhausted.  This version is built on a C99 for statement; the
 * iterator is not freed if the body leaves the loop early with break
 * or return, which costs a little memory but is otherwise harmless.
 * Because "in" becomes a macro, a file that includes this interface
 * cannot use "in" as an identifier.
 */

#ifndef _foreach_h
#define _foreach_h

#include "genlib.h"
#include "iterator.h"

#define in ,
#define foreach(arg) _foreach(arg)
#define _foreach(e, c) \
    for (iteratorADT _fe = NewIterator(c); StepForEach(_fe, &(e)); )

/*
 * Function: StepForEach
 * ---------------------
 * Private to the foreach macro.  It behaves like StepIterator but
 * frees the iterator before returning FALSE.
 */

bool StepForEach(iteratorADT iterator, void *ep);

#endif
