/*
 * File: list.h
 * ------------
 * Chapter 16, exercise 13.  Support module: a minimal linked list of
 * pointers.  The interface follows the list.h interface of Chapter
 * 12 of the book, which the chapter uses for its first adjacency
 * list implementation: a list is either NULL (the empty list) or a
 * cell with a head element and a tail list, and lists are never
 * modified once built.  FreeList is an addition needed by FreeGraph.
 */

#ifndef _list_h
#define _list_h

#include "genlib.h"

typedef void *listElementT;

typedef struct listCDT *listADT;

/*
 * Function: ListCons
 * Usage: list = ListCons(head, tail);
 * -----------------------------------
 * Returns a new list whose first element is head and whose
 * remaining elements are those of the list tail.
 */

listADT ListCons(listElementT head, listADT tail);

/*
 * Functions: ListHead, ListTail
 * Usage: head = ListHead(list);
 *        tail = ListTail(list);
 * -----------------------------
 * These functions return the first element of a nonempty list and
 * the list of the elements that follow it.
 */

listElementT ListHead(listADT list);
listADT ListTail(listADT list);

/*
 * Function: FreeList
 * Usage: FreeList(list);
 * ----------------------
 * Frees every cell of the list (but not the elements).
 */

void FreeList(listADT list);

#endif
