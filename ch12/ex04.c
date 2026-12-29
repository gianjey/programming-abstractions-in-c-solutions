/*
 * File: ex04.c
 * ------------
 * Chapter 12, programming exercise 4.
 * This file defines the recursive function SortStringList, which
 * returns a new list holding the strings of its argument in
 * lexicographic order, and a test program that sorts the lists
 * entered by the user.
 */

#include <stdio.h>
#include "genlib.h"
#include "strlib.h"
#include "list.h"
#include "strlist.h"

/* Private function prototypes */

static listADT SortStringList(listADT list);
static listADT InsertString(string str, listADT sorted);

/* Main program */

int main(void)
{
    listADT list;

    printf("This program sorts the lists you enter; () stops it.\n");
    while (TRUE) {
        printf("Enter a list: ");
        list = GetList();
        printf("Sorted:       ");
        DisplayStringList(SortStringList(list));
        printf("Original:     ");
        DisplayStringList(list);
        if (list == NULL) break;
    }
    return (0);
}

/*
 * Function: SortStringList
 * Usage: sorted = SortStringList(list);
 * -------------------------------------
 * Returns a new list with the strings of list in lexicographic
 * order (the order defined by StringCompare, in which upper case
 * letters precede lower case ones).  The original list is not
 * changed.  The function is a recursive insertion sort: the empty
 * list is already sorted, and any other list is sorted by sorting
 * its tail and then inserting its head at the right place.
 */

static listADT SortStringList(listADT list)
{
    if (list == NULL) return (NULL);
    return (InsertString(ListHead(list),
                         SortStringList(ListTail(list))));
}

/*
 * Function: InsertString
 * Usage: sorted = InsertString(str, sorted);
 * ------------------------------------------
 * Returns the list obtained by adding str at its proper position
 * in a list that is already sorted.  If the list is empty or str
 * does not follow the head, str becomes the new head, and the old
 * list is shared as the tail.  Otherwise the head stays where it is
 * and str is inserted into the tail.  Inserting before an equal
 * string keeps equal strings in their original relative order.
 */

static listADT InsertString(string str, listADT sorted)
{
    if (sorted == NULL || StringCompare(str, ListHead(sorted)) <= 0) {
        return (ListCons(str, sorted));
    }
    return (ListCons(ListHead(sorted),
                     InsertString(str, ListTail(sorted))));
}
