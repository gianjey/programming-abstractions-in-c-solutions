/*
 * File: ex05.c
 * ------------
 * Chapter 12, programming exercise 5.
 * This file defines the function type listFnT and the recursive
 * function MapList, which calls a client function on every element
 * of a list.  The test program reads a list of strings and uses
 * MapList three times, with three different callback functions and
 * three different kinds of client data.
 */

#include <stdio.h>
#include "genlib.h"
#include "strlib.h"
#include "list.h"
#include "strlist.h"

/*
 * Type: listFnT
 * -------------
 * The type of the functions that MapList can call.  Such a function
 * receives one element of the list and the clientData pointer that
 * was passed to MapList, and returns nothing.  The client data is
 * the channel through which the caller and the function exchange
 * any further information.
 */

typedef void (*listFnT)(listElementT element, void *clientData);

/*
 * Type: longestT
 * --------------
 * Client data used by FindLongest: the longest string seen so far
 * (NULL before the first one) and its length.
 */

typedef struct {
    string str;
    int length;
} longestT;

/* Private function prototypes */

static void MapList(listFnT fn, listADT list, void *clientData);
static void PrintElement(listElementT element, void *clientData);
static void CountElement(listElementT element, void *clientData);
static void FindLongest(listElementT element, void *clientData);

/* Main program */

int main(void)
{
    listADT list;
    int count;
    longestT longest;

    printf("Enter a list: ");
    list = GetList();
    printf("Elements, one per line:\n");
    MapList(PrintElement, list, "  - ");
    count = 0;
    MapList(CountElement, list, &count);
    printf("Number of elements: %d\n", count);
    longest.str = NULL;
    longest.length = -1;
    MapList(FindLongest, list, &longest);
    if (longest.str == NULL) {
        printf("The list has no longest element.\n");
    } else {
        printf("Longest element: %s (%d characters)\n",
               longest.str, longest.length);
    }
    return (0);
}

/*
 * Function: MapList
 * Usage: MapList(fn, list, clientData);
 * -------------------------------------
 * Calls fn(element, clientData) for each element of list, from the
 * first to the last.  There is nothing to do for the empty list;
 * for any other list the function is applied to the head and then,
 * recursively, to the elements of the tail.
 */

static void MapList(listFnT fn, listADT list, void *clientData)
{
    if (list != NULL) {
        fn(ListHead(list), clientData);
        MapList(fn, ListTail(list), clientData);
    }
}

/*
 * Function: PrintElement
 * ----------------------
 * Callback that prints a string element on a line of its own.  The
 * client data is a string to print in front of it.
 */

static void PrintElement(listElementT element, void *clientData)
{
    printf("%s%s\n", (string) clientData, (string) element);
}

/*
 * Function: CountElement
 * ----------------------
 * Callback that counts the elements.  The client data is a pointer
 * to the integer counter.
 */

static void CountElement(listElementT element, void *clientData)
{
    (*(int *) clientData)++;
}

/*
 * Function: FindLongest
 * ---------------------
 * Callback that keeps track of the longest string.  The client data
 * is a pointer to a longestT record; of several strings with the
 * maximum length the first one is kept.
 */

static void FindLongest(listElementT element, void *clientData)
{
    longestT *lp;
    int length;

    lp = clientData;
    length = StringLength(element);
    if (length > lp->length) {
        lp->str = element;
        lp->length = length;
    }
}
