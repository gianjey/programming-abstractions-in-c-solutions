/*
 * File: ex08.c
 * ------------
 * Chapter 13, programming exercise 8.
 *
 * This program implements the predicate IsBalanced, which reports
 * whether a binary tree (the simple treeT type of Section 13.2)
 * is balanced, meaning that at every node the heights of the left
 * and right subtrees differ by at most one.
 *
 * Translating the definition directly would compute the height
 * of the subtrees at every node and so visit the nodes many
 * times.  Here the test is combined with the computation of the
 * height: a single recursive function returns both the height of
 * a subtree and whether it is balanced, so every node is looked
 * at exactly once.
 *
 * The test program builds trees from the keys typed by the user,
 * shows their structure and reports whether they are balanced.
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

bool IsBalanced(treeT tree);
static bool CheckBalance(treeT t, int *heightPtr);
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
        printf("The tree is %sbalanced.\n",
               IsBalanced(tree) ? "" : "not ");
    }
    return (0);
}

/*
 * Function: IsBalanced
 * Usage: if (IsBalanced(tree)) . . .
 * ----------------------------------
 * This function returns TRUE if the tree is balanced.  The empty
 * tree is balanced.
 */

bool IsBalanced(treeT tree)
{
    int height;

    return (CheckBalance(tree, &height));
}

/*
 * Function: CheckBalance
 * Usage: ok = CheckBalance(t, &height);
 * -------------------------------------
 * This function returns TRUE if the tree t is balanced and, in
 * that case, stores its height in the variable to which heightPtr
 * points.  If the tree is not balanced the function returns
 * FALSE and the height is not meaningful.  The function makes
 * one call for each node and stops descending as soon as it
 * finds a node that is out of balance.
 */

static bool CheckBalance(treeT t, int *heightPtr)
{
    int leftHeight, rightHeight;

    if (t == NULL) {
        *heightPtr = 0;
        return (TRUE);
    }
    if (!CheckBalance(t->left, &leftHeight)) return (FALSE);
    if (!CheckBalance(t->right, &rightHeight)) return (FALSE);
    if (leftHeight - rightHeight > 1 || rightHeight - leftHeight > 1) {
        return (FALSE);
    }
    *heightPtr = 1 + ((leftHeight > rightHeight) ? leftHeight
                                                 : rightHeight);
    return (TRUE);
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
