/*
 * File: ex07.c
 * ------------
 * Chapter 13, programming exercise 7.
 *
 * This program implements the function Height, which returns the
 * height of a binary search tree declared with the simple treeT
 * type of Section 13.2.  Following the definition in the chapter,
 * the height is the number of nodes on the longest path from the
 * root to a leaf, so the empty tree has height 0 and a tree with
 * a single node has height 1.
 *
 * The test program builds trees from the keys typed by the user,
 * shows their structure and reports their height.
 */

#include <stdio.h>
#include "genlib.h"
#include "simpio.h"
#include "strlib.h"

/*
 * Types: nodeT, treeT
 * -------------------
 * These types define a node of a binary search tree whose only
 * data is a string key, as in Section 13.2 of the book.
 */

typedef struct nodeT {
    string key;
    struct nodeT *left, *right;
} nodeT, *treeT;

/* Private function prototypes */

int Height(treeT tree);
static void AddKey(treeT *rootPtr, string key);
static void DisplayStructure(treeT t, int depth);

/* Main program */

int main(void)
{
    treeT tree;
    string key;

    printf("This program builds binary search trees without balancing.\n");
    printf("Enter the keys one per line.  A blank line ends a tree;\n");
    printf("a blank line in place of the first key ends the program.\n");
    while (TRUE) {
        tree = NULL;
        while (TRUE) {
            printf("Key: ");
            key = GetLine();
            if (key == NULL || StringLength(key) == 0) break;
            AddKey(&tree, key);
        }
        if (tree == NULL) break;
        DisplayStructure(tree, 0);
        printf("Height: %d\n", Height(tree));
    }
    return (0);
}

/*
 * Function: Height
 * Usage: h = Height(tree);
 * ------------------------
 * This function returns the height of the tree, which is 0 for
 * the empty tree and otherwise one more than the height of the
 * taller of the two subtrees.
 */

int Height(treeT tree)
{
    int leftHeight, rightHeight;

    if (tree == NULL) return (0);
    leftHeight = Height(tree->left);
    rightHeight = Height(tree->right);
    return (1 + ((leftHeight > rightHeight) ? leftHeight : rightHeight));
}

/*
 * Function: AddKey
 * Usage: AddKey(&tree, key);
 * --------------------------
 * This function adds a copy of key to the binary search tree
 * whose root pointer is the variable at the address rootPtr.  It
 * follows the links down from that variable until it either
 * meets the key, in which case there is nothing to add, or
 * arrives at an empty link, which is where the new node goes.
 * No balancing is done.
 */

static void AddKey(treeT *rootPtr, string key)
{
    treeT *link, node;
    int cmp;

    for (link = rootPtr; *link != NULL; ) {
        cmp = StringCompare(key, (*link)->key);
        if (cmp == 0) return;
        link = (cmp < 0) ? &(*link)->left : &(*link)->right;
    }
    node = New(treeT);
    node->left = NULL;
    node->right = NULL;
    node->key = CopyString(key);
    *link = node;
}

/*
 * Function: DisplayStructure
 * Usage: DisplayStructure(tree, 0);
 * ---------------------------------
 * This function shows the shape of the tree by printing it on
 * its side: the root is at the left margin, each level is
 * indented four more spaces, and the right subtree of a node
 * appears above the node and the left subtree below it.
 */

static void DisplayStructure(treeT t, int depth)
{
    if (t == NULL) return;
    DisplayStructure(t->right, depth + 1);
    printf("%*s%s\n", 4 * depth, "", t->key);
    DisplayStructure(t->left, depth + 1);
}
