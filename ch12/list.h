/*
 * File: list.h
 * ------------
 * Chapter 12 -- support module shared by exercises 1 to 6.
 * This interface defines an immutable list abstraction.  It follows
 * the list.h interface presented in Figure 12-1 of the book: a list
 * is either the empty list (NULL) or an element followed by a list.
 */

#ifndef _list_h
#define _list_h

#include "genlib.h"

/*
 * Type: listElementT
 * ------------------
 * The type of the values stored in a list.  Here it is the generic
 * pointer type, so a list can hold strings, other lists, and so on.
 */

typedef void *listElementT;

/*
 * Type: listADT
 * -------------
 * The abstract type of a list.  The empty list is always NULL.
 */

typedef struct listCDT *listADT;

/*
 * Function: ListCons
 * Usage: list = ListCons(head, tail);
 * -----------------------------------
 * Returns a new list whose first element is head and whose
 * remaining elements are those of tail.  Neither argument changes.
 */

listADT ListCons(listElementT head, listADT tail);

/*
 * Functions: ListHead, ListTail
 * Usage: head = ListHead(list);
 *        tail = ListTail(list);
 * -----------------------------
 * These functions return the first element of a list and the list
 * of the elements that follow it.  Calling either one on the empty
 * list is an error.
 */

listElementT ListHead(listADT list);
listADT ListTail(listADT list);

#endif
