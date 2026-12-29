/*
 * File: set.h
 * -----------
 * Support module for the Chapter 16 solutions.  The interface follows
 * the set.h interface of Chapter 15 of the book: a set is a
 * collection of distinct elements whose base type is either int or a
 * pointer.  Sets are collection types, so their elements can be
 * processed with an iterator or with the foreach statement, in the
 * order defined by the comparison function of the set.
 */

#ifndef _set_h
#define _set_h

#include "genlib.h"
#include "cmpfn.h"

/*
 * Type: setClassT
 * ---------------
 * The class of a set: a set of integers or a set of pointers.
 */

typedef enum { IntSet, PtrSet } setClassT;

/*
 * Type: setADT
 * ------------
 * The abstract type of a set.
 */

typedef struct setCDT *setADT;

/*
 * Functions: NewIntSet, NewPtrSet
 * Usage: set = NewIntSet();
 *        set = NewPtrSet(cmpFn);
 * -------------------------------
 * These functions create an empty set of integers and an empty set
 * of pointers.  The comparison function of a pointer set decides
 * both when two elements are the same and the order of iteration;
 * PtrCmpFn compares the addresses themselves.
 */

setADT NewIntSet(void);
setADT NewPtrSet(cmpFnT cmpFn);

/*
 * Function: FreeSet
 * Usage: FreeSet(set);
 * --------------------
 * Frees the storage of the set (but not what its elements point to).
 */

void FreeSet(setADT set);

/*
 * Functions: GetSetClass, GetCompareFunction
 * ------------------------------------------
 * These functions return the class and the comparison function.
 */

setClassT GetSetClass(setADT set);
cmpFnT GetCompareFunction(setADT set);

/*
 * Functions: NElements, SetIsEmpty
 * --------------------------------
 * NElements returns the number of elements; SetIsEmpty returns TRUE
 * if there are none.
 */

int NElements(setADT set);
bool SetIsEmpty(setADT set);

/*
 * Functions: AddIntElement, AddPtrElement
 * ---------------------------------------
 * These functions add an element; adding one already present has no
 * effect.
 */

void AddIntElement(setADT set, int element);
void AddPtrElement(setADT set, void *element);

/*
 * Functions: DeleteIntElement, DeletePtrElement
 * ---------------------------------------------
 * These functions remove an element if it is present.
 */

void DeleteIntElement(setADT set, int element);
void DeletePtrElement(setADT set, void *element);

/*
 * Functions: IsIntElement, IsPtrElement
 * -------------------------------------
 * These functions return TRUE if the element belongs to the set.
 */

bool IsIntElement(setADT set, int element);
bool IsPtrElement(setADT set, void *element);

/*
 * Functions: SetEqual, IsSubset
 * -----------------------------
 * SetEqual returns TRUE if the sets have the same elements;
 * IsSubset returns TRUE if every element of s1 is in s2.
 */

bool SetEqual(setADT s1, setADT s2);
bool IsSubset(setADT s1, setADT s2);

/*
 * Functions: Union, Intersection, SetDifference
 * ---------------------------------------------
 * These functions return a new set: the elements in either set, the
 * elements in both, and the elements of s1 that are not in s2.
 */

setADT Union(setADT s1, setADT s2);
setADT Intersection(setADT s1, setADT s2);
setADT SetDifference(setADT s1, setADT s2);

#endif
