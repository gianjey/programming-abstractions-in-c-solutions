/*
 * File: ex02.c
 * ------------
 * Chapter 13, programming exercise 2.
 *
 * This program implements DisplayFamilyTree, which prints the
 * people in a family tree and shows the hierarchy by indenting
 * each child two spaces to the right of its parent.  The tree is
 * read by the ReadFamilyTree function from exercise 1 and uses
 * the book's representation, in which every node holds a fixed
 * array of MaxChildren child pointers.
 */

#include <stdio.h>
#include <ctype.h>
#include "genlib.h"
#include "simpio.h"
#include "strlib.h"

/*
 * Constant: MaxChildren
 * ---------------------
 * The maximum number of children a single node can have.
 */

#define MaxChildren 5

/*
 * Types: familyNodeT, familyTreeT
 * -------------------------------
 * These definitions follow the ones given in the book.
 */

typedef struct familyNodeT {
    string name;
    struct familyNodeT *children[MaxChildren];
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
 * is empty, if a line has no colon, if a parent has not been
 * defined earlier in the file, or if a parent would end up with
 * more than MaxChildren children.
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
    for (i = 0; i < MaxChildren; i++) {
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
    int i;

    node = New(familyTreeT);
    node->name = name;
    for (i = 0; i < MaxChildren; i++) {
        node->children[i] = NULL;
    }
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

    if (tree == NULL) return (NULL);
    if (StringEqual(tree->name, name)) return (tree);
    for (i = 0; i < MaxChildren; i++) {
        result = FindPerson(tree->children[i], name);
        if (result != NULL) return (result);
    }
    return (NULL);
}

/*
 * Function: AddChild
 * Usage: AddChild(parent, child);
 * -------------------------------
 * This function stores child in the first free position of the
 * parent's array of children.
 */

static void AddChild(familyTreeT parent, familyTreeT child)
{
    int i;

    for (i = 0; i < MaxChildren; i++) {
        if (parent->children[i] == NULL) {
            parent->children[i] = child;
            return;
        }
    }
    Error("%s has more than %d children", parent->name, MaxChildren);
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
