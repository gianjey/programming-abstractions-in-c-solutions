/*
 * File: ex04.c
 * ------------
 * Chapter 13, programming exercise 4.
 *
 * This program repeats exercises 1 and 2 with a linked
 * representation of the family tree.  A node needs only two
 * pointers, whatever the number of children: one to its eldest
 * child and one to its next younger sibling.  The children of a
 * person therefore form a linked list that starts at the child
 * field and continues through the sibling fields.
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
 * Types: familyNodeT, familyTreeT
 * -------------------------------
 * A node contains the name of the person, a pointer to the
 * eldest child (NULL if there are no children) and a pointer to
 * the next younger sibling (NULL for the youngest child and for
 * the root).
 */

typedef struct familyNodeT {
    string name;
    struct familyNodeT *child;
    struct familyNodeT *sibling;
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
    familyTreeT cp;

    if (tree == NULL) return;
    printf("%*s%s\n", 2 * depth, "", tree->name);
    for (cp = tree->child; cp != NULL; cp = cp->sibling) {
        RecDisplayTree(cp, depth + 1);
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
    node->child = NULL;
    node->sibling = NULL;
    return (node);
}

/*
 * Function: FindPerson
 * Usage: node = FindPerson(tree, name);
 * -------------------------------------
 * This function searches the tree for a person with the given
 * name and returns the corresponding node, or NULL if there is
 * no such person.  The node itself is checked first and then
 * the subtree of each child, so that when a name occurs twice
 * the search finds the one that comes first in a preorder walk.
 */

static familyTreeT FindPerson(familyTreeT tree, string name)
{
    familyTreeT cp, result;

    if (tree == NULL) return (NULL);
    if (StringEqual(tree->name, name)) return (tree);
    for (cp = tree->child; cp != NULL; cp = cp->sibling) {
        result = FindPerson(cp, name);
        if (result != NULL) return (result);
    }
    return (NULL);
}

/*
 * Function: AddChild
 * Usage: AddChild(parent, child);
 * -------------------------------
 * This function makes child the youngest child of parent by
 * appending it to the end of the list of siblings.
 */

static void AddChild(familyTreeT parent, familyTreeT child)
{
    familyTreeT cp;

    if (parent->child == NULL) {
        parent->child = child;
    } else {
        cp = parent->child;
        while (cp->sibling != NULL) {
            cp = cp->sibling;
        }
        cp->sibling = child;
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
