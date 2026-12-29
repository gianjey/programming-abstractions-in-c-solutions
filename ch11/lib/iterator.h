/*
 * File: iterator.h
 * ----------------
 * Iterator over the keys of a symbol table.  The interface follows
 * the iterator.h interface presented in Chapter 11 of the book.
 */

#ifndef _iterator_h
#define _iterator_h

#include "genlib.h"
#include "symtab.h"

/*
 * Type: iteratorADT
 * -----------------
 * The abstract type of an iterator.
 */

typedef struct iteratorCDT *iteratorADT;

/*
 * Functions: NewIterator, StepIterator, FreeIterator
 * Usage: iterator = NewIterator(table);
 *        while (StepIterator(iterator, &key)) {
 *            . . . code that uses key . . .
 *        }
 *        FreeIterator(iterator);
 * --------------------------------------------------
 * NewIterator takes a snapshot of the keys of the table, in ASCII
 * order.  Each call to StepIterator stores the next key in *pKey
 * and returns TRUE, or returns FALSE when no keys are left.
 * FreeIterator releases the iterator.
 */

iteratorADT NewIterator(symtabADT table);
bool StepIterator(iteratorADT iterator, string *pKey);
void FreeIterator(iteratorADT iterator);

#endif
