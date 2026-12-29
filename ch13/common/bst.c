/*
 * File: bst.c
 * -----------
 * Chapter 13: support file for exercises 10 and 14.
 *
 * This file implements the bst.h interface without any
 * balancing.  It is not a copy of Figure 13-10 but uses the same
 * strategy: every node is a single block of memory in which the
 * client's structure comes first and is followed by the record
 * that holds the pointers to the children.  Exercises 11, 12
 * and 13 replace this file with versions that keep the tree
 * balanced.
 */

#include <stdio.h>
#include <stddef.h>
#include "genlib.h"
#include "cmpfn.h"
#include "bst.h"
#include "bstcheck.h"

/*
 * Type: treeT
 * -----------
 * Inside this file a tree is a pointer to its root node, which
 * is NULL for the empty tree.  A node is a block of memory that
 * begins with the client's structure, so the same pointer is
 * what the client receives as the address of the node.
 */

typedef void *treeT;

/*
 * Type: bstCDT
 * ------------
 * This is the concrete record behind a bstADT.  It holds the
 * root, the functions supplied by the client and three sizes:
 * the size of the client's part of a node, the offset at which
 * the package's own data starts, and the size of a whole node.
 */

struct bstCDT {
    treeT root;
    int userSize, dataOffset, totalSize;
    cmpFnT cmpFn;
    nodeInitFnT nodeInitFn;
};

/*
 * Type: bstDataT
 * --------------
 * This record follows the client's structure in every node and
 * holds what the package needs to maintain the tree, namely the
 * pointers to the two children.  The function BSTData converts
 * the address of a node into the address of this record.
 */

typedef struct {
    treeT left, right;
} bstDataT;

/*
 * Type: alignT
 * Constant: DataAlignment
 * -----------------------
 * The offset of the bstDataT record is the client's size rounded
 * up to a multiple of DataAlignment, so that the record is
 * correctly aligned whatever the client's structure contains.
 */

typedef struct {
    char ch;
    bstDataT data;
} alignT;

#define DataAlignment ((int) offsetof(alignT, data))

/* Private function prototypes */

static bstDataT *BSTData(bstADT bst, treeT t);
static treeT NewNode(bstADT bst, void *kp, void *clientData);
static void RecFreeTree(bstADT bst, treeT t, nodeFnT freeNodeFn);
static void RecMapBST(nodeFnT fn, bstADT bst, treeT t,
                      traversalOrderT order, void *clientData);
static void *RecInsertNode(bstADT bst, treeT *tptr, void *kp,
                           void *clientData);
static void *RecDeleteNode(bstADT bst, treeT *tptr, void *kp);
static void DeleteTargetNode(bstADT bst, treeT *tptr);

/* Exported entries */

bstADT NewBST(int size, cmpFnT cmpFn, nodeInitFnT nodeInitFn)
{
    bstADT bst;

    bst = New(bstADT);
    bst->root = NULL;
    bst->userSize = size;
    bst->dataOffset = (size + DataAlignment - 1) / DataAlignment
                        * DataAlignment;
    bst->totalSize = bst->dataOffset + sizeof (bstDataT);
    bst->cmpFn = cmpFn;
    bst->nodeInitFn = nodeInitFn;
    return (bst);
}

void FreeBST(bstADT bst, nodeFnT freeNodeFn)
{
    RecFreeTree(bst, bst->root, freeNodeFn);
    FreeBlock(bst);
}

/*
 * Implementation notes: FindBSTNode
 * ---------------------------------
 * The search starts at the root and moves to the left or to the
 * right child according to the result of the comparison, until
 * it finds the key or runs off the bottom of the tree.
 */

void *FindBSTNode(bstADT bst, void *kp)
{
    treeT t;
    int sign;

    t = bst->root;
    while (t != NULL) {
        sign = bst->cmpFn(kp, t);
        if (sign == 0) return (t);
        t = (sign < 0) ? BSTData(bst, t)->left : BSTData(bst, t)->right;
    }
    return (NULL);
}

/*
 * Implementation notes: InsertBSTNode, RecInsertNode
 * --------------------------------------------------
 * RecInsertNode takes the address of the pointer that leads to
 * the current subtree.  When the search reaches a NULL pointer,
 * the key is not in the tree, and that pointer is the one that
 * must be changed to refer to the new node.
 */

void *InsertBSTNode(bstADT bst, void *kp, void *clientData)
{
    return (RecInsertNode(bst, &bst->root, kp, clientData));
}

static void *RecInsertNode(bstADT bst, treeT *tptr, void *kp,
                           void *clientData)
{
    treeT t;
    bstDataT *dp;
    int sign;

    t = *tptr;
    if (t == NULL) {
        t = NewNode(bst, kp, clientData);
        *tptr = t;
        return (t);
    }
    sign = bst->cmpFn(kp, t);
    if (sign == 0) return (t);
    dp = BSTData(bst, t);
    if (sign < 0) {
        return (RecInsertNode(bst, &dp->left, kp, clientData));
    } else {
        return (RecInsertNode(bst, &dp->right, kp, clientData));
    }
}

/*
 * Implementation notes: DeleteBSTNode, RecDeleteNode
 * --------------------------------------------------
 * RecDeleteNode finds the node in the same way as the insertion
 * function, keeping the address of the pointer that leads to it,
 * and then calls DeleteTargetNode to unlink it.
 */

void *DeleteBSTNode(bstADT bst, void *kp)
{
    return (RecDeleteNode(bst, &bst->root, kp));
}

static void *RecDeleteNode(bstADT bst, treeT *tptr, void *kp)
{
    treeT t;
    bstDataT *dp;
    int sign;

    t = *tptr;
    if (t == NULL) return (NULL);
    sign = bst->cmpFn(kp, t);
    if (sign == 0) {
        DeleteTargetNode(bst, tptr);
        return (t);
    }
    dp = BSTData(bst, t);
    if (sign < 0) {
        return (RecDeleteNode(bst, &dp->left, kp));
    } else {
        return (RecDeleteNode(bst, &dp->right, kp));
    }
}

/*
 * Implementation notes: DeleteTargetNode
 * --------------------------------------
 * This function unlinks the node to which *tptr points.  If the
 * node has at most one child, that child (possibly NULL) takes
 * its place.  If it has two, its place is taken by the rightmost
 * node of its left subtree, which holds the key that immediately
 * precedes the deleted one; that node has no right child, so it
 * is first replaced by its own left child.
 */

static void DeleteTargetNode(bstADT bst, treeT *tptr)
{
    treeT target, *rptr;
    bstDataT *tdp, *rdp;

    target = *tptr;
    tdp = BSTData(bst, target);
    if (tdp->left == NULL) {
        *tptr = tdp->right;
    } else if (tdp->right == NULL) {
        *tptr = tdp->left;
    } else {
        rptr = &tdp->left;
        rdp = BSTData(bst, *rptr);
        while (rdp->right != NULL) {
            rptr = &rdp->right;
            rdp = BSTData(bst, *rptr);
        }
        *tptr = *rptr;
        *rptr = rdp->left;
        rdp->left = tdp->left;
        rdp->right = tdp->right;
    }
}

void MapBST(nodeFnT fn, bstADT bst, traversalOrderT order,
            void *clientData)
{
    RecMapBST(fn, bst, bst->root, order, clientData);
}

void *BSTRoot(bstADT bst)
{
    return (bst->root);
}

void *BSTLeftChild(bstADT bst, void *np)
{
    if (np == NULL) Error("BSTLeftChild: NULL node");
    return (BSTData(bst, np)->left);
}

void *BSTRightChild(bstADT bst, void *np)
{
    if (np == NULL) Error("BSTRightChild: NULL node");
    return (BSTData(bst, np)->right);
}

/*
 * Implementation notes: BSTBalanceDataIsValid
 * -------------------------------------------
 * This implementation keeps no balancing information, so there
 * is nothing that could be inconsistent.
 */

bool BSTBalanceDataIsValid(bstADT bst)
{
    return (TRUE);
}

/* Private functions */

/*
 * Function: BSTData
 * Usage: dp = BSTData(bst, t);
 * ----------------------------
 * This function returns the address of the package's own record
 * inside the node t.
 */

static bstDataT *BSTData(bstADT bst, treeT t)
{
    return ((bstDataT *) ((char *) t + bst->dataOffset));
}

/*
 * Function: NewNode
 * Usage: t = NewNode(bst, kp, clientData);
 * ----------------------------------------
 * This function allocates a node with no children and calls the
 * client's initialization function to fill in the key and any
 * other client data.
 */

static treeT NewNode(bstADT bst, void *kp, void *clientData)
{
    treeT t;
    bstDataT *dp;

    t = GetBlock(bst->totalSize);
    dp = BSTData(bst, t);
    dp->left = dp->right = NULL;
    bst->nodeInitFn(t, kp, clientData);
    return (t);
}

/*
 * Function: RecFreeTree
 * Usage: RecFreeTree(bst, t, freeNodeFn);
 * ---------------------------------------
 * This function frees the nodes of the tree t in postorder, so
 * that a node is released only after both of its subtrees.
 */

static void RecFreeTree(bstADT bst, treeT t, nodeFnT freeNodeFn)
{
    bstDataT *dp;

    if (t == NULL) return;
    dp = BSTData(bst, t);
    RecFreeTree(bst, dp->left, freeNodeFn);
    RecFreeTree(bst, dp->right, freeNodeFn);
    if (freeNodeFn == NULL) {
        FreeBlock(t);
    } else {
        freeNodeFn(t, NULL);
    }
}

/*
 * Function: RecMapBST
 * Usage: RecMapBST(fn, bst, t, order, clientData);
 * ------------------------------------------------
 * This function applies fn to every node of the tree t.  The
 * position of the call for the node itself, relative to the
 * recursive calls for the two subtrees, depends on the order.
 * The children are read before fn is called, so fn may safely
 * free the node in a postorder traversal.
 */

static void RecMapBST(nodeFnT fn, bstADT bst, treeT t,
                      traversalOrderT order, void *clientData)
{
    treeT left, right;

    if (t == NULL) return;
    left = BSTData(bst, t)->left;
    right = BSTData(bst, t)->right;
    if (order == PreOrder) fn(t, clientData);
    RecMapBST(fn, bst, left, order, clientData);
    if (order == InOrder) fn(t, clientData);
    RecMapBST(fn, bst, right, order, clientData);
    if (order == PostOrder) fn(t, clientData);
}
