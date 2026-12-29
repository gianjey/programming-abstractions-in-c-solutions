/*
 * File: ex05.c
 * ------------
 * Chapter 13, programming exercise 5.
 *
 * This program tests the implementation of the famtree.h
 * interface (famtree.c, which stores the children of a person in
 * a dynamic array).  It reads a family tree from a file, displays
 * it, and then exercises each of the exported functions: for
 * every person it prints the parent and the list of children.
 */

#include <stdio.h>
#include "genlib.h"
#include "simpio.h"
#include "strlib.h"
#include "famtree.h"
#include "famio.h"

/* Private function prototypes */

static void ListRelatives(personADT person);

/* Main program */

int main(void)
{
    string filename;
    personADT root;

    printf("Family tree file [normandy.dat]: ");
    filename = GetLine();
    if (filename == NULL || StringLength(filename) == 0) {
        filename = "normandy.dat";
    }
    root = ReadFamilyTree(filename);
    DisplayFamilyTree(root);
    printf("\n");
    ListRelatives(root);
    return (0);
}

/*
 * Function: ListRelatives
 * Usage: ListRelatives(person);
 * -----------------------------
 * For the given person and for each descendant, this function
 * prints a line with the name of the parent and the names of
 * the children.
 */

static void ListRelatives(personADT person)
{
    personADT parent;
    int i, n;

    parent = GetParent(person);
    n = NChildren(person);
    printf("%s: parent = %s; %d child%s", GetName(person),
           (parent == NULL) ? "(none)" : GetName(parent),
           n, (n == 1) ? "" : "ren");
    for (i = 0; i < n; i++) {
        printf("%s %s", (i == 0) ? ":" : ",", GetName(IthChild(person, i)));
    }
    printf("\n");
    for (i = 0; i < n; i++) {
        ListRelatives(IthChild(person, i));
    }
}
