/*
 * File: list.c
 * ------------
 * Chapter 12 -- support module shared by exercises 1 to 6.
 * This file implements the list.h interface.  The interface is the
 * one of Figure 12-1 in the book; the implementation was written
 * for this repository.
 */

#include <stdio.h>
#include "genlib.h"
#include "list.h"

/*
 * Type: listCDT
 * -------------
 * A nonempty list is a pointer to a node that records the first
 * element and the list of the others.  Nodes are never changed
 * after ListCons has filled them in, so any number of lists can
 * have the same node as their continuation.
 */

struct listCDT {
    listElementT first;
    listADT rest;
};

/* Exported entries */

listADT ListCons(listElementT head, listADT tail)
{
    listADT node;

    node = New(listADT);
    node->rest = tail;
    node->first = head;
    return (node);
}

listElementT ListHead(listADT list)
{
    if (list == NULL) Error("ListHead: the list is empty");
    return (list->first);
}

listADT ListTail(listADT list)
{
    if (list == NULL) Error("ListTail: the list is empty");
    return (list->rest);
}
