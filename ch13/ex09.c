/*
 * File: ex09.c
 * ------------
 * Chapter 13, programming exercise 9.
 *
 * This program implements the predicate HasBinarySearchProperty,
 * which checks whether a binary tree (the simple treeT type of
 * Section 13.2) is a legal binary search tree: the key in every
 * node must come after all the keys in its left subtree and
 * before all the keys in its right subtree.
 *
 * Comparing a node only with its two children is not enough,
 * because a key deep inside a subtree can be on the wrong side
 * of an ancestor.  The function relies instead on the fact that
 * a tree has the property if and only if an inorder walk meets
 * the keys in strictly increasing order.
 *
 * A tree that breaks the rule cannot be produced by inserting
 * keys in the ordinary way, as the InsertNode function of the
 * chapter does, so the test program assembles its trees node by
 * node.
 */

#include <stdio.h>
#include "genlib.h"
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

bool HasBinarySearchProperty(treeT tree);
static bool CheckOrder(treeT t, string *lastKeyPtr);
static treeT MakeNode(string key, treeT left, treeT right);
static void DisplayStructure(treeT t, int depth);
static void Test(string title, treeT tree);

/* Main program */

int main(void)
{
    Test("Empty tree", NULL);
    Test("Single node", MakeNode("M", NULL, NULL));
    Test("Legal tree with seven nodes",
         MakeNode("Grumpy",
                  MakeNode("Doc",
                           MakeNode("Bashful", NULL, NULL),
                           MakeNode("Dopey", NULL, NULL)),
                  MakeNode("Sleepy",
                           MakeNode("Happy", NULL, NULL),
                           MakeNode("Sneezy", NULL, NULL))));
    Test("Legal tree that is a chain",
         MakeNode("A", NULL,
                  MakeNode("B", NULL,
                           MakeNode("C", NULL, NULL))));
    Test("Left child larger than its parent",
         MakeNode("M", MakeNode("T", NULL, NULL), NULL));
    Test("Right child smaller than its parent",
         MakeNode("M", NULL, MakeNode("C", NULL, NULL)));
    Test("Every node agrees with its children, but P is left of M",
         MakeNode("M",
                  MakeNode("F",
                           MakeNode("B", NULL, NULL),
                           MakeNode("P", NULL, NULL)),
                  MakeNode("T", NULL, NULL)));
    Test("Every node agrees with its children, but D is right of M",
         MakeNode("M",
                  MakeNode("F", NULL, NULL),
                  MakeNode("T",
                           MakeNode("D", NULL, NULL),
                           MakeNode("W", NULL, NULL))));
    Test("Duplicate key",
         MakeNode("M", MakeNode("F", NULL, MakeNode("M", NULL, NULL)),
                  NULL));
    return (0);
}

/*
 * Function: HasBinarySearchProperty
 * Usage: if (HasBinarySearchProperty(tree)) . . .
 * -----------------------------------------------
 * This function returns TRUE if the keys of the tree are arranged
 * as a binary search tree requires.  Because keys in a binary
 * search tree are unique, a tree that contains the same key twice
 * does not qualify.  The empty tree does.
 */

bool HasBinarySearchProperty(treeT tree)
{
    string lastKey;

    lastKey = NULL;
    return (CheckOrder(tree, &lastKey));
}

/*
 * Function: CheckOrder
 * Usage: ok = CheckOrder(t, &lastKey);
 * ------------------------------------
 * This function performs an inorder walk of t and returns TRUE
 * if every key is greater than the key visited just before it.
 * The variable to which lastKeyPtr points holds the most recently
 * visited key (NULL before the first one) and is shared by all
 * the recursive calls.  Each node is examined once, and the walk
 * stops at the first key that is out of order.
 */

static bool CheckOrder(treeT t, string *lastKeyPtr)
{
    if (t == NULL) return (TRUE);
    if (!CheckOrder(t->left, lastKeyPtr)) return (FALSE);
    if (*lastKeyPtr != NULL && StringCompare(*lastKeyPtr, t->key) >= 0) {
        return (FALSE);
    }
    *lastKeyPtr = t->key;
    return (CheckOrder(t->right, lastKeyPtr));
}

/*
 * Function: MakeNode
 * Usage: t = MakeNode(key, left, right);
 * --------------------------------------
 * This function allocates a node with the given key and
 * subtrees, without checking the order of the keys.
 */

static treeT MakeNode(string key, treeT left, treeT right)
{
    treeT t;

    t = New(treeT);
    t->key = key;
    t->left = left;
    t->right = right;
    return (t);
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

/*
 * Function: Test
 * Usage: Test(title, tree);
 * -------------------------
 * This function displays the tree and the value returned for it
 * by HasBinarySearchProperty.
 */

static void Test(string title, treeT tree)
{
    printf("%s:\n", title);
    DisplayStructure(tree, 1);
    printf("  HasBinarySearchProperty = %s\n\n",
           HasBinarySearchProperty(tree) ? "TRUE" : "FALSE");
}
