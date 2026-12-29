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
static listADT ListConcat(listADT list1, listADT list2);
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
 * expansion of the empty list is empty.  Otherwise the result is
 * the first sublist followed by the expansion of the remaining
 * ones.  Neither the argument nor its sublists are changed; the
 * cells of the last sublist are shared with the result, which is
 * safe because lists are immutable.
 */

static listADT ExpandList(listADT list)
{
    if (list == NULL) return (NULL);
    return (ListConcat(ListHead(list), ExpandList(ListTail(list))));
}

/*
 * Function: ListConcat
 * Usage: list = ListConcat(list1, list2);
 * ---------------------------------------
 * Returns the list of the elements of list1 followed by those of
 * list2.  This is the concatenation function discussed in the
 * chapter, written again here: the cells of list1 are copied and
 * list2 is shared.
 */

static listADT ListConcat(listADT list1, listADT list2)
{
    if (list1 == NULL) return (list2);
    return (ListCons(ListHead(list1),
                     ListConcat(ListTail(list1), list2)));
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
