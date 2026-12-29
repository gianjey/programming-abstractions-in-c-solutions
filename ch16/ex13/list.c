/*
 * File: list.c
 * ------------
 * Chapter 16, exercise 13.  Implementation of the list.h interface.
 * A nonempty list is a pointer to a cell that holds the first
 * element and the list of the remaining ones; the empty list is
 * NULL.  Cells are never changed after ListCons has filled them, so
 * several lists can safely share a common ending.
 */

#include <stdio.h>
#include "genlib.h"
#include "list.h"

struct listCDT {
    listElementT first;
    listADT rest;
};

/* Private function prototypes */

static listADT NonEmpty(listADT list, string caller);

/* Exported entries */

listADT ListCons(listElementT head, listADT tail)
{
    listADT cell;

    cell = New(listADT);
    cell->first = head;
    cell->rest = tail;
    return (cell);
}

listElementT ListHead(listADT list)
{
    return (NonEmpty(list, "ListHead")->first);
}

listADT ListTail(listADT list)
{
    return (NonEmpty(list, "ListTail")->rest);
}

void FreeList(listADT list)
{
    listADT cell;

    while ((cell = list) != NULL) {
        list = cell->rest;
        FreeBlock(cell);
    }
}

/* Private functions */

/*
 * Function: NonEmpty
 * Usage: cell = NonEmpty(list, "FunctionName");
 * ---------------------------------------------
 * Returns its argument, after reporting an error on behalf of the
 * calling function if the list is empty.
 */

static listADT NonEmpty(listADT list, string caller)
{
    if (list == NULL) Error("%s: the empty list has no parts", caller);
    return (list);
}
