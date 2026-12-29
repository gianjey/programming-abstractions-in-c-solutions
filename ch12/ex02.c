/*
 * File: ex02.c
 * ------------
 * Chapter 12, programming exercise 2.
 * This program tests the function GetList, which reads a list of
 * strings typed as a sequence of tokens enclosed in parentheses.
 * The function itself is defined in strlist.c (interface strlist.h)
 * so that the other exercises of the chapter can use it as well;
 * it relies on the scanner in scanadt.c to divide the line into
 * tokens.  The program reads lists and echoes them until the user
 * enters the empty list.
 */

#include <stdio.h>
#include "genlib.h"
#include "list.h"
#include "strlist.h"

/* Main program */

int main(void)
{
    listADT list;

    printf("This program echoes the lists you enter; () stops it.\n");
    while (TRUE) {
        printf("Enter a list: ");
        list = GetList();
        DisplayStringList(list);
        if (list == NULL) break;
    }
    return (0);
}
