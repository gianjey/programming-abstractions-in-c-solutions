/*
 * File: ex06.c
 * ------------
 * Chapter 13, programming exercise 6.
 *
 * This program implements FindCommonAncestor, which returns the
 * closest ancestor that two people in a family tree have in
 * common.  The function is a client of the famtree.h interface
 * of exercise 5 (the files famtree.h, famtree.c, famio.h and
 * famio.c are the ones in the ex05 folder).
 *
 * The test program reads a family tree, displays it, and then
 * reads pairs of names and reports their common ancestor until
 * the user enters a blank line.
 */

#include <stdio.h>
#include "genlib.h"
#include "simpio.h"
#include "strlib.h"
#include "famtree.h"
#include "famio.h"

/* Private function prototypes */

personADT FindCommonAncestor(personADT p1, personADT p2);
static int Depth(personADT person);

/* Main program */

int main(void)
{
    string filename, name;
    personADT root, p1, p2, ancestor;

    printf("Family tree file [normandy.dat]: ");
    filename = GetLine();
    if (filename == NULL || StringLength(filename) == 0) {
        filename = "normandy.dat";
    }
    root = ReadFamilyTree(filename);
    DisplayFamilyTree(root);
    printf("Enter two names; a blank line stops the program.\n");
    while (TRUE) {
        printf("First person: ");
        name = GetLine();
        if (name == NULL || StringLength(name) == 0) break;
        p1 = FindPerson(root, name);
        if (p1 == NULL) {
            printf("%s is not in the tree.\n", name);
            continue;
        }
        printf("Second person: ");
        name = GetLine();
        p2 = FindPerson(root, name);
        if (p2 == NULL) {
            printf("%s is not in the tree.\n", name);
            continue;
        }
        ancestor = FindCommonAncestor(p1, p2);
        if (ancestor == NULL) {
            printf("%s and %s have no common ancestor.\n",
                   GetName(p1), GetName(p2));
        } else {
            printf("The closest common ancestor of %s and %s is %s.\n",
                   GetName(p1), GetName(p2), GetName(ancestor));
        }
    }
    return (0);
}

/*
 * Function: FindCommonAncestor
 * Usage: ancestor = FindCommonAncestor(p1, p2);
 * ---------------------------------------------
 * This function returns the closest ancestor shared by p1 and p2.
 * As in ordinary usage, nobody is his or her own ancestor: the
 * ancestors of a person are the parent, the parent's parent, and
 * so on up to the root.  As a consequence, if p1 is an ancestor
 * of p2 the result is the parent of p1, and if p1 and p2 are the
 * same person the result is that person's parent.  The function
 * returns NULL if there is no common ancestor, which happens when
 * one of the two is the root or when they are in different trees.
 *
 * The function first moves from each person to the parent.  It
 * then climbs from the deeper of the two nodes until both are at
 * the same depth, and finally climbs from both in step until the
 * two paths meet.
 */

personADT FindCommonAncestor(personADT p1, personADT p2)
{
    personADT a1, a2;
    int d1, d2;

    a1 = GetParent(p1);
    a2 = GetParent(p2);
    if (a1 == NULL || a2 == NULL) return (NULL);
    d1 = Depth(a1);
    d2 = Depth(a2);
    while (d1 > d2) {
        a1 = GetParent(a1);
        d1--;
    }
    while (d2 > d1) {
        a2 = GetParent(a2);
        d2--;
    }
    while (a1 != a2) {
        a1 = GetParent(a1);
        a2 = GetParent(a2);
    }
    return (a1);
}

/*
 * Function: Depth
 * Usage: d = Depth(person);
 * -------------------------
 * This function returns the number of generations between the
 * person and the root of the tree; the depth of the root is 0.
 */

static int Depth(personADT person)
{
    int depth;

    depth = 0;
    while (GetParent(person) != NULL) {
        person = GetParent(person);
        depth++;
    }
    return (depth);
}
