/*
 * File: list.c
 * ------------
 * Chapter 16, exercise 13.  Implementation of the list.h interface.
 */

#include <stdio.h>
#include "genlib.h"
#include "list.h"

struct listCDT {
    listElementT head;
    listADT tail;
};

listADT ListCons(listElementT head, listADT tail)
{
    listADT list;

    list = New(listADT);
    list->head = head;
    list->tail = tail;
    return (list);
}

listElementT ListHead(listADT list)
{
    if (list == NULL) Error("ListHead called on the empty list");
    return (list->head);
}

listADT ListTail(listADT list)
{
    if (list == NULL) Error("ListTail called on the empty list");
    return (list->tail);
}

void FreeList(listADT list)
{
    listADT tail;

    while (list != NULL) {
        tail = list->tail;
        FreeBlock(list);
        list = tail;
    }
}
