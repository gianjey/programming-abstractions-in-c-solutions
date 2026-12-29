/*
 * File: famio.c
 * -------------
 * Chapter 13, programming exercises 5 and 6.
 *
 * This file implements the famio.h interface using only the
 * operations exported by famtree.h.
 */

#include <stdio.h>
#include <ctype.h>
#include "genlib.h"
#include "simpio.h"
#include "strlib.h"
#include "famtree.h"
#include "famio.h"

/* Private function prototypes */

static void RecDisplayTree(personADT person, int depth);
static string TrimSpaces(string s);

/* Exported entries */

personADT ReadFamilyTree(string filename)
{
    FILE *infile;
    string line, child, parent;
    personADT root, pp;
    int cp;

    infile = fopen(filename, "r");
    if (infile == NULL) Error("Can't open %s", filename);
    root = NULL;
    while ((line = ReadLine(infile)) != NULL) {
        if (StringLength(TrimSpaces(line)) == 0) continue;
        if (root == NULL) {
            root = NewPerson(TrimSpaces(line), NULL);
        } else {
            cp = FindChar(':', line, 0);
            if (cp == -1) Error("Missing colon in line \"%s\"", line);
            child = TrimSpaces(SubString(line, 0, cp - 1));
            parent = TrimSpaces(SubString(line, cp + 1,
                                          StringLength(line) - 1));
            pp = FindPerson(root, parent);
            if (pp == NULL) Error("Undefined parent \"%s\"", parent);
            (void) NewPerson(child, pp);
        }
        FreeBlock(line);
    }
    fclose(infile);
    if (root == NULL) Error("The file %s is empty", filename);
    return (root);
}

void DisplayFamilyTree(personADT root)
{
    if (root != NULL) RecDisplayTree(root, 0);
}

personADT FindPerson(personADT root, string name)
{
    personADT result;
    int i, n;

    if (root == NULL) return (NULL);
    if (StringEqual(GetName(root), name)) return (root);
    n = NChildren(root);
    for (i = 0; i < n; i++) {
        result = FindPerson(IthChild(root, i), name);
        if (result != NULL) return (result);
    }
    return (NULL);
}

/* Private functions */

/*
 * Function: RecDisplayTree
 * Usage: RecDisplayTree(person, depth);
 * -------------------------------------
 * This function displays the subtree rooted at person, whose
 * distance from the root of the whole tree is depth.
 */

static void RecDisplayTree(personADT person, int depth)
{
    int i, n;

    printf("%*s%s\n", 2 * depth, "", GetName(person));
    n = NChildren(person);
    for (i = 0; i < n; i++) {
        RecDisplayTree(IthChild(person, i), depth + 1);
    }
}

/*
 * Function: TrimSpaces
 * Usage: t = TrimSpaces(s);
 * -------------------------
 * This function returns a copy of s without its leading and
 * trailing white space.
 */

static string TrimSpaces(string s)
{
    int start, finish;

    start = 0;
    finish = StringLength(s) - 1;
    while (start <= finish && isspace((unsigned char) s[start])) start++;
    while (finish >= start && isspace((unsigned char) s[finish])) finish--;
    return (SubString(s, start, finish));
}
