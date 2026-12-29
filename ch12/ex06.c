/*
 * File: ex06.c
 * ------------
 * Chapter 12, programming exercise 6.
 * Because listElementT is void *, the elements of a list can be
 * lists themselves.  This file defines the recursive function
 * ExpandList, which takes such a two-level list (a list of lists)
 * and returns the one-level list of all the elements of the inner
 * lists, in order.  The test program reads the inner lists from the
 * user, one per line, and displays the expanded list.
 */

#include <stdio.h>
#include "genlib.h"
#include "strlib.h"
#include "list.h"
#include "strlist.h"

/* Private function prototypes */

static listADT ExpandList(listADT list);
static listADT ExpandFrom(listADT sublist, listADT others);
static listADT ReadListOfLists(int n);
static void DisplayListOfLists(listADT list);

/* Main program */

int main(void)
{
    listADT list;

    printf("This program expands a list of lists.\n");
    printf("Enter the sublists one per line; (end) stops the input.\n");
    list = ReadListOfLists(1);
    printf("Two-level list:\n");
    DisplayListOfLists(list);
    printf("Expanded list:\n");
    DisplayStringList(ExpandList(list));
    return (0);
}

/*
 * Function: ExpandList
 * Usage: flat = ExpandList(list);
 * -------------------------------
 * Takes a list whose elements are lists and returns a new list made
 * of the elements of those sublists linked together in order.  The
 * expansion of the empty list is empty.  Neither the argument nor
 * its sublists are changed.  The work is done by ExpandFrom, which
 * is started with no sublist in progress.
 */

static listADT ExpandList(listADT list)
{
    return (ExpandFrom(NULL, list));
}

/*
 * Function: ExpandFrom
 * Usage: flat = ExpandFrom(sublist, others);
 * ------------------------------------------
 * Returns the elements of sublist followed by the elements of all
 * the lists that are the elements of others.  As long as sublist
 * has elements, its head is the head of the result and the same
 * problem is solved for its tail.  When it runs out, the next
 * sublist is taken from others; when others is empty as well,
 * nothing is left and the result is the empty list.
 */

static listADT ExpandFrom(listADT sublist, listADT others)
{
    if (sublist != NULL) {
        return (ListCons(ListHead(sublist),
                         ExpandFrom(ListTail(sublist), others)));
    }
    if (others == NULL) return (NULL);
    return (ExpandFrom(ListHead(others), ListTail(others)));
}

/*
 * Function: ReadListOfLists
 * Usage: list = ReadListOfLists(1);
 * ---------------------------------
 * Reads lists of strings from the user until the one-element list
 * (end) appears, and returns the list of those lists.  The argument
 * is the number shown in the prompt for the next sublist.
 */

static listADT ReadListOfLists(int n)
{
    listADT sublist;

    printf("Sublist %d: ", n);
    sublist = GetList();
    if (sublist != NULL && ListTail(sublist) == NULL
                        && StringEqual(ListHead(sublist), "end")) {
        return (NULL);
    }
    return (ListCons(sublist, ReadListOfLists(n + 1)));
}

/*
 * Function: DisplayListOfLists
 * Usage: DisplayListOfLists(list);
 * --------------------------------
 * Displays each sublist of a two-level list on a line of its own.
 */

static void DisplayListOfLists(listADT list)
{
    if (list != NULL) {
        printf("  ");
        DisplayStringList(ListHead(list));
        DisplayListOfLists(ListTail(list));
    }
}
