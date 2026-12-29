/*
 * File: set.h
 * -----------
 * This interface exports the type setADT, a set whose elements
 * are either integers (or any other scalar type) or pointers.
 * It follows the set.h interface of Figure 15-1 of the book.
 * The class of a set is fixed when the set is created.  The
 * functions that mention an element come in two forms, one per
 * class; all the others work for both classes.
 *
 * A set is a collection type in the sense of iterator.h, so its
 * elements can be visited, in increasing order, like this:
 *
 *     iterator = NewIterator(set);
 *     while (StepIterator(iterator, &x)) {
 *         . . . body of the loop, which uses x . . .
 *     }
 *     FreeIterator(iterator);
 */

#ifndef _set_h
#define _set_h

#include "genlib.h"
#include "cmpfn.h"

/*
 * Type: setClassT
 * ---------------
 * This type lists the two classes of sets.
 */

typedef enum { IntSet, PtrSet } setClassT;

/*
 * Type: setADT
 * ------------
 * This is the abstract type of a set of either class.
 */

typedef struct setCDT *setADT;

/*
 * Functions: NewIntSet, NewPtrSet
 * Usage: set = NewIntSet();
 *        set = NewPtrSet(cmpFn);
 * -------------------------------
 * These functions create an empty set of integers and an empty
 * set of pointers.  The argument of NewPtrSet is the function
 * the set uses to compare two of its elements.
 */

setADT NewIntSet(void);
setADT NewPtrSet(cmpFnT cmpFn);

/*
 * Function: FreeSet
 * Usage: FreeSet(set);
 * --------------------
 * This function frees the storage of a set of either class.  It
 * does not free what the elements of a pointer set point to.
 */

void FreeSet(setADT set);

/*
 * Functions: GetSetClass, GetCompareFunction
 * Usage: class = GetSetClass(set);
 *        fn = GetCompareFunction(set);
 * ------------------------------------------
 * These functions return the class and the comparison function
 * of a set.
 */

setClassT GetSetClass(setADT set);
cmpFnT GetCompareFunction(setADT set);

/*
 * Functions: NElements, SetIsEmpty
 * Usage: n = NElements(set);
 *        if (SetIsEmpty(set)) . . .
 * --------------------------------
 * NElements returns the number of elements in the set;
 * SetIsEmpty returns TRUE if there are none.
 */

int NElements(setADT set);
bool SetIsEmpty(setADT set);

/*
 * Functions: AddIntElement, AddPtrElement
 * Usage: AddIntElement(set, element);
 *        AddPtrElement(set, element);
 * ---------------------------------------
 * These functions add an element to a set of the matching
 * class.  Adding an element that is already there has no effect.
 */

void AddIntElement(setADT set, int element);
void AddPtrElement(setADT set, void *element);

/*
 * Functions: DeleteIntElement, DeletePtrElement
 * Usage: DeleteIntElement(set, element);
 *        DeletePtrElement(set, element);
 * ---------------------------------------------
 * These functions remove an element from a set, if it is there.
 */

void DeleteIntElement(setADT set, int element);
void DeletePtrElement(setADT set, void *element);

/*
 * Functions: IsIntElement, IsPtrElement
 * Usage: if (IsIntElement(set, element)) . . .
 *        if (IsPtrElement(set, element)) . . .
 * --------------------------------------------
 * These functions return TRUE if the element is in the set.
 */

bool IsIntElement(setADT set, int element);
bool IsPtrElement(setADT set, void *element);

/*
 * Functions: SetEqual, IsSubset
 * Usage: if (SetEqual(s1, s2)) . . .
 *        if (IsSubset(s1, s2)) . . .
 * ----------------------------------
 * SetEqual returns TRUE if the two sets have the same elements;
 * IsSubset returns TRUE if every element of s1 is in s2.  The
 * two sets must have the same class and comparison function.
 */

bool SetEqual(setADT s1, setADT s2);
bool IsSubset(setADT s1, setADT s2);

/*
 * Functions: Union, Intersection, SetDifference
 * Usage: set = Union(s1, s2);
 *        set = Intersection(s1, s2);
 *        set = SetDifference(s1, s2);
 * ---------------------------------------------
 * Each function returns a new set: the elements in s1 or in s2,
 * the elements in both, and the elements in s1 that are not in
 * s2.  The arguments must have the same class and comparison
 * function, and are not changed.
 */

setADT Union(setADT s1, setADT s2);
setADT Intersection(setADT s1, setADT s2);
setADT SetDifference(setADT s1, setADT s2);

#endif
