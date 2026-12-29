/*
 * File: ex01.c
 * ------------
 * Chapter 12, programming exercise 1.
 * This file defines the recursive function FindStringInList, which
 * returns the position of a string in a list of strings, together
 * with a test program that reads a list and then looks up the
 * strings the user types.
 */

#include <stdio.h>
#include "genlib.h"
#include "simpio.h"
#include "strlib.h"
#include "list.h"
#include "strlist.h"

/* Private function prototypes */

static int FindStringInList(string id, listADT list);

/* Main program */

int main(void)
{
    listADT list;
    string id;

    printf("Enter a list: ");
    list = GetList();
    printf("Enter the strings to look for, one per line");
    printf(" (blank line to stop).\n");
    while (TRUE) {
        printf("String: ");
        id = GetLine();
        if (StringEqual(id, "")) break;
        printf("FindStringInList(\"%s\", list) = %d\n",
               id, FindStringInList(id, list));
    }
    return (0);
}

/*
 * Function: FindStringInList
 * Usage: index = FindStringInList(id, list);
 * ------------------------------------------
 * Returns the index (counting from 0) of the first element of list
 * that is equal to id, or -1 if there is no such element.  The
 * recursive formulation is:
 *
 *   1. Nothing can be found in the empty list.
 *   2. If the head of the list is id, the answer is 0.
 *   3. Otherwise id is searched for in the tail; if it is found
 *      there at index k, its index in the whole list is k + 1.
 */

static int FindStringInList(string id, listADT list)
{
    int index;

    if (list == NULL) return (-1);
    if (StringEqual(id, ListHead(list))) return (0);
    index = FindStringInList(id, ListTail(list));
    return ((index == -1) ? -1 : index + 1);
}
