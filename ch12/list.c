/*
 * File: list.c
 * ------------
 * Chapter 12 -- support module shared by exercises 1 to 6.
 * This file implements the list.h interface (the interface is the
 * one of Figure 12-1 in the book).
 */

#include <stdio.h>
#include "genlib.h"
#include "list.h"

/*
 * Type: listCDT
 * -------------
 * Because lists are immutable, the concrete type is simply the
 * linked-list cell: one element plus the list that follows it.
 */

struct listCDT {
    listElementT head;
    listADT tail;
};

/* Exported entries */

listADT ListCons(listElementT head, listADT tail)
{
    listADT cell;

    cell = New(listADT);
    cell->head = head;
    cell->tail = tail;
    return (cell);
}

listElementT ListHead(listADT list)
{
    if (list == NULL) Error("ListHead: the list is empty");
    return (list->head);
}

listADT ListTail(listADT list)
{
    if (list == NULL) Error("ListTail: the list is empty");
    return (list->tail);
}
