/*
 * File: ex03.c
 * ------------
 * Chapter 13, programming exercise 3.
 *
 * This program repeats exercises 1 and 2 with a different
 * representation of the family tree.  The fixed array of
 * MaxChildren pointers is replaced by a dynamic array, so a
 * node can have any number of children.  Each node records how
 * many children it has (nChildren) and how many the array can
 * hold at the moment (capacity); when the array is full, AddChild
 * replaces it with one twice as large.
 *
 * ReadFamilyTree and DisplayFamilyTree behave as before: the
 * first line of the file names the root, the others have the
 * form child:parent, and the display indents each generation
 * by two more spaces.
 */

#include <stdio.h>
#include <ctype.h>
#include "genlib.h"
#include "simpio.h"
#include "strlib.h"

/*
 * Constant: InitialCapacity
 * -------------------------
 * The number of children for which space is allocated the first
 * time a child is added to a node.
 */

#define InitialCapacity 2

/*
 * Types: familyNodeT, familyTreeT
 * -------------------------------
 * A node contains the name of the person and a dynamic array of
 * pointers to the children.  The array is NULL until the first
 * child is added.
 */

typedef struct familyNodeT {
    string name;
    struct familyNodeT **children;
    int nChildren;
    int capacity;
} familyNodeT, *familyTreeT;

/* Private function prototypes */

familyTreeT ReadFamilyTree(string filename);
void DisplayFamilyTree(familyTreeT tree);
static void RecDisplayTree(familyTreeT tree, int depth);
static familyTreeT NewFamilyNode(string name);
static familyTreeT FindPerson(familyTreeT tree, string name);
static void AddChild(familyTreeT parent, familyTreeT child);
static string TrimSpaces(string s);

/* Main program */

int main(void)
{
    string filename;
    familyTreeT tree;

    printf("Family tree file [normandy.dat]: ");
    filename = GetLine();
    if (filename == NULL || StringLength(filename) == 0) {
        filename = "normandy.dat";
    }
    tree = ReadFamilyTree(filename);
    DisplayFamilyTree(tree);
    return (0);
}

/*
 * Function: ReadFamilyTree
 * Usage: tree = ReadFamilyTree(filename);
 * ---------------------------------------
 * This function reads the family tree stored in the named file
 * and returns a pointer to its root.  Blank lines are ignored.
 * The function calls Error if the file cannot be opened, if it
 * is empty, if a line has no colon, or if a parent has not
 * been defined earlier in the file.
 */

familyTreeT ReadFamilyTree(string filename)
{
    FILE *infile;
    string line, child, parent;
    familyTreeT tree, pp;
    int cp;

    infile = fopen(filename, "r");
    if (infile == NULL) Error("Can't open %s", filename);
    tree = NULL;
    while ((line = ReadLine(infile)) != NULL) {
        if (StringLength(TrimSpaces(line)) == 0) continue;
        if (tree == NULL) {
            tree = NewFamilyNode(TrimSpaces(line));
        } else {
            cp = FindChar(':', line, 0);
            if (cp == -1) Error("Missing colon in line \"%s\"", line);
            child = TrimSpaces(SubString(line, 0, cp - 1));
            parent = TrimSpaces(SubString(line, cp + 1,
                                          StringLength(line) - 1));
            pp = FindPerson(tree, parent);
            if (pp == NULL) Error("Undefined parent \"%s\"", parent);
            AddChild(pp, NewFamilyNode(child));
        }
        FreeBlock(line);
    }
    fclose(infile);
    if (tree == NULL) Error("The file %s is empty", filename);
    return (tree);
}

/*
 * Function: DisplayFamilyTree
 * Usage: DisplayFamilyTree(tree);
 * -------------------------------
 * This function lists everyone in the family tree, one name per
 * line.  Each person appears before his or her descendants, and
 * every generation is indented two spaces more than the previous
 * one.  The work is done by RecDisplayTree, which takes the
 * depth of the node as an extra argument.
 */

void DisplayFamilyTree(familyTreeT tree)
{
    RecDisplayTree(tree, 0);
}

static void RecDisplayTree(familyTreeT tree, int depth)
{
    int i;

    if (tree == NULL) return;
    printf("%*s%s\n", 2 * depth, "", tree->name);
    for (i = 0; i < tree->nChildren; i++) {
        RecDisplayTree(tree->children[i], depth + 1);
    }
}

/*
 * Function: NewFamilyNode
 * Usage: node = NewFamilyNode(name);
 * ----------------------------------
 * This function allocates a node with the given name and no
 * children.
 */

static familyTreeT NewFamilyNode(string name)
{
    familyTreeT node;

    node = New(familyTreeT);
    node->name = name;
    node->children = NULL;
    node->nChildren = 0;
    node->capacity = 0;
    return (node);
}

/*
 * Function: FindPerson
 * Usage: node = FindPerson(tree, name);
 * -------------------------------------
 * This function searches the tree for a person with the given
 * name and returns the corresponding node, or NULL if there is
 * no such person.  The node itself is checked first and then
 * each of its subtrees, so that when a name occurs twice the
 * search finds the one that comes first in a preorder walk.
 */

static familyTreeT FindPerson(familyTreeT tree, string name)
{
    familyTreeT result;
    int i;

    if (StringEqual(tree->name, name)) return (tree);
    for (i = 0; i < tree->nChildren; i++) {
        result = FindPerson(tree->children[i], name);
        if (result != NULL) return (result);
    }
    return (NULL);
}

/*
 * Function: AddChild
 * Usage: AddChild(parent, child);
 * -------------------------------
 * This function adds child at the end of the parent's array of
 * children.  If the array is full, the function first copies it
 * into a new array with twice the capacity.
 */

static void AddChild(familyTreeT parent, familyTreeT child)
{
    familyTreeT *array;
    int i, newCapacity;

    if (parent->nChildren == parent->capacity) {
        newCapacity = (parent->capacity == 0) ? InitialCapacity
                                              : 2 * parent->capacity;
        array = NewArray(newCapacity, familyTreeT);
        for (i = 0; i < parent->nChildren; i++) {
            array[i] = parent->children[i];
        }
        if (parent->children != NULL) FreeBlock(parent->children);
        parent->children = array;
        parent->capacity = newCapacity;
    }
    parent->children[parent->nChildren++] = child;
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
