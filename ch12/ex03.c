/*
 * File: ex03.c
 * ------------
 * Chapter 12, programming exercise 3.
 * This file defines the recursive function ReverseList, which
 * returns a new list holding the elements of its argument in the
 * opposite order, and a test program that reverses the lists
 * entered by the user.
 */

#include <stdio.h>
#include "genlib.h"
#include "list.h"
#include "strlist.h"

/* Private function prototypes */

static listADT ReverseList(listADT list);
static listADT ReverseOnto(listADT list, listADT result);

/* Main program */

int main(void)
{
    listADT list;

    printf("This program reverses the lists you enter; () stops it.\n");
    while (TRUE) {
        printf("Enter a list: ");
        list = GetList();
        printf("Reversed:     ");
        DisplayStringList(ReverseList(list));
        printf("Original:     ");
        DisplayStringList(list);
        if (list == NULL) break;
    }
    return (0);
}

/*
 * Function: ReverseList
 * Usage: reversed = ReverseList(list);
 * ------------------------------------
 * Returns a new list with the elements of list in reverse order.
 * The original list is not changed.  ReverseList is a wrapper for
 * the recursive function ReverseOnto, which does the work in time
 * proportional to the length of the list.
 */

static listADT ReverseList(listADT list)
{
    return (ReverseOnto(list, NULL));
}

/*
 * Function: ReverseOnto
 * Usage: reversed = ReverseOnto(list, result);
 * --------------------------------------------
 * Returns the elements of list, in reverse order, followed by the
 * elements of result.  If list is empty, the answer is result.
 * Otherwise the head of list must come immediately before result
 * and after the reversal of everything else, which means that it
 * can be moved to the front of result before the recursive call
 * on the tail.
 */

static listADT ReverseOnto(listADT list, listADT result)
{
    if (list == NULL) return (result);
    return (ReverseOnto(ListTail(list),
                        ListCons(ListHead(list), result)));
}
