/*
 * File: bst.c
 * -----------
 * This file implements the bst.h interface.  The tree is kept
 * balanced with the AVL strategy described in Chapter 13, so
 * that the operations run in logarithmic time even when the
 * keys arrive in sorted order, which is what happens when the
 * set package copies one set into another.
 */

#include <stdio.h>
#include "genlib.h"
#include "cmpfn.h"
#include "bst.h"

/*
 * Type: bstDataT
 * --------------
 * This record holds the fields the package needs in every node.
 * It is stored after the client's part of the node, at the
 * offset recorded in the tree.
 */

typedef struct {
    void *left, *right;
    int height;
} bstDataT;

/*
 * Type: bstCDT
 * ------------
 * This is the concrete type of a tree.  The field userSize is
 * the size of the client's part of a node, rounded up so that
 * the bstDataT that follows it is correctly aligned.
 */

struct bstCDT {
    void *root;
    int userSize, totalSize;
    cmpFnT cmpFn;
    nodeInitFnT nodeInitFn;
};

/* Private function prototypes */

static bstDataT *BSTData(bstADT bst, void *np);
static void *RecInsert(bstADT bst, void **tp, void *kp, void *clientData);
static void *RecDelete(bstADT bst, void **tp, void *kp);
static void *DetachSmallest(bstADT bst, void **tp);
static void RecMap(nodeFnT fn, bstADT bst, void *np,
                   traversalOrderT order, void *clientData);
static void RecFree(bstADT bst, void *np, nodeFnT freeNodeFn);
static int Height(bstADT bst, void *np);
static void FixHeight(bstADT bst, void *np);
static void Rebalance(bstADT bst, void **tp);
static void RotateLeft(bstADT bst, void **tp);
static void RotateRight(bstADT bst, void **tp);

/* Exported entries */

bstADT NewBST(int userSize, cmpFnT cmpFn, nodeInitFnT nodeInitFn)
{
    bstADT bst;
    int unit;

    unit = sizeof (void *);
    bst = New(bstADT);
    bst->root = NULL;
    bst->userSize = (userSize + unit - 1) / unit * unit;
    bst->totalSize = bst->userSize + sizeof (bstDataT);
    bst->cmpFn = cmpFn;
    bst->nodeInitFn = nodeInitFn;
    return (bst);
}

void FreeBST(bstADT bst, nodeFnT freeNodeFn)
{
    RecFree(bst, bst->root, freeNodeFn);
    FreeBlock(bst);
}

void *FindBSTNode(bstADT bst, void *kp)
{
    void *np;
    int sign;

    np = bst->root;
    while (np != NULL) {
        sign = bst->cmpFn(kp, np);
        if (sign == 0) return (np);
        np = (sign < 0) ? BSTData(bst, np)->left : BSTData(bst, np)->right;
    }
    return (NULL);
}

void *InsertBSTNode(bstADT bst, void *kp, void *clientData)
{
    return (RecInsert(bst, &bst->root, kp, clientData));
}

void *DeleteBSTNode(bstADT bst, void *kp)
{
    return (RecDelete(bst, &bst->root, kp));
}

void MapBST(nodeFnT fn, bstADT bst, traversalOrderT order,
            void *clientData)
{
    RecMap(fn, bst, bst->root, order, clientData);
}

void *BSTRoot(bstADT bst)
{
    return (bst->root);
}

void *BSTLeftChild(bstADT bst, void *np)
{
    if (np == NULL) Error("BSTLeftChild: Argument is NULL");
    return (BSTData(bst, np)->left);
}

void *BSTRightChild(bstADT bst, void *np)
{
    if (np == NULL) Error("BSTRightChild: Argument is NULL");
    return (BSTData(bst, np)->right);
}

/* Private functions */

/*
 * Function: BSTData
 * Usage: dp = BSTData(bst, np);
 * -----------------------------
 * This function returns the address of the package's own
 * fields inside the node np.
 */

static bstDataT *BSTData(bstADT bst, void *np)
{
    return ((bstDataT *) ((char *) np + bst->userSize));
}

/*
 * Function: RecInsert
 * Usage: np = RecInsert(bst, &tree, kp, clientData);
 * --------------------------------------------------
 * This function inserts the key into the subtree whose root
 * pointer is stored at address tp and returns the node that
 * holds the key.  On the way back from the recursion it
 * restores the balance of every subtree it went through.
 */

static void *RecInsert(bstADT bst, void **tp, void *kp, void *clientData)
{
    void *np, *result;
    bstDataT *dp;
    int sign;

    np = *tp;
    if (np == NULL) {
        np = GetBlock(bst->totalSize);
        dp = BSTData(bst, np);
        dp->left = dp->right = NULL;
        dp->height = 1;
        *tp = np;
        if (bst->nodeInitFn != NULL) bst->nodeInitFn(np, kp, clientData);
        return (np);
    }
    sign = bst->cmpFn(kp, np);
    if (sign == 0) return (np);
    dp = BSTData(bst, np);
    if (sign < 0) {
        result = RecInsert(bst, &dp->left, kp, clientData);
    } else {
        result = RecInsert(bst, &dp->right, kp, clientData);
    }
    Rebalance(bst, tp);
    return (result);
}

/*
 * Function: RecDelete
 * Usage: np = RecDelete(bst, &tree, kp);
 * --------------------------------------
 * This function unlinks the node with the given key from the
 * subtree whose root pointer is at address tp and returns it.
 * A node with two children is replaced by the smallest node of
 * its right subtree.  The nodes themselves are relinked (their
 * contents are never copied) because the client owns what is
 * stored in them.
 */

static void *RecDelete(bstADT bst, void **tp, void *kp)
{
    void *np, *result, *successor;
    bstDataT *dp, *sp;
    int sign;

    np = *tp;
    if (np == NULL) return (NULL);
    dp = BSTData(bst, np);
    sign = bst->cmpFn(kp, np);
    if (sign < 0) {
        result = RecDelete(bst, &dp->left, kp);
    } else if (sign > 0) {
        result = RecDelete(bst, &dp->right, kp);
    } else {
        result = np;
        if (dp->left == NULL) {
            *tp = dp->right;
        } else if (dp->right == NULL) {
            *tp = dp->left;
        } else {
            successor = DetachSmallest(bst, &dp->right);
            sp = BSTData(bst, successor);
            sp->left = dp->left;
            sp->right = dp->right;
            *tp = successor;
        }
        dp->left = dp->right = NULL;
    }
    if (result != NULL) Rebalance(bst, tp);
    return (result);
}

/*
 * Function: DetachSmallest
 * Usage: np = DetachSmallest(bst, &tree);
 * ---------------------------------------
 * This function unlinks and returns the leftmost node of a
 * subtree that is not empty.
 */

static void *DetachSmallest(bstADT bst, void **tp)
{
    void *np, *result;
    bstDataT *dp;

    np = *tp;
    dp = BSTData(bst, np);
    if (dp->left == NULL) {
        *tp = dp->right;
        return (np);
    }
    result = DetachSmallest(bst, &dp->left);
    Rebalance(bst, tp);
    return (result);
}

static void RecMap(nodeFnT fn, bstADT bst, void *np,
                   traversalOrderT order, void *clientData)
{
    bstDataT *dp;

    if (np == NULL) return;
    dp = BSTData(bst, np);
    if (order == PreOrder) fn(np, clientData);
    RecMap(fn, bst, dp->left, order, clientData);
    if (order == InOrder) fn(np, clientData);
    RecMap(fn, bst, dp->right, order, clientData);
    if (order == PostOrder) fn(np, clientData);
}

static void RecFree(bstADT bst, void *np, nodeFnT freeNodeFn)
{
    bstDataT *dp;

    if (np == NULL) return;
    dp = BSTData(bst, np);
    RecFree(bst, dp->left, freeNodeFn);
    RecFree(bst, dp->right, freeNodeFn);
    if (freeNodeFn == NULL) {
        FreeBlock(np);
    } else {
        freeNodeFn(np, NULL);
    }
}

/*
 * Functions: Height, FixHeight
 * ----------------------------
 * Height returns the height of a subtree (0 if it is empty);
 * FixHeight recomputes the height of a node from its children.
 */

static int Height(bstADT bst, void *np)
{
    return ((np == NULL) ? 0 : BSTData(bst, np)->height);
}

static void FixHeight(bstADT bst, void *np)
{
    bstDataT *dp;
    int lh, rh;

    dp = BSTData(bst, np);
    lh = Height(bst, dp->left);
    rh = Height(bst, dp->right);
    dp->height = 1 + ((lh > rh) ? lh : rh);
}

/*
 * Function: Rebalance
 * Usage: Rebalance(bst, &tree);
 * -----------------------------
 * This function is called on a subtree whose two children are
 * balanced but whose heights may differ by two.  It updates the
 * height of the root and, if necessary, performs the single or
 * double rotation that restores the AVL property.
 */

static void Rebalance(bstADT bst, void **tp)
{
    void *np;
    bstDataT *dp, *cp;
    int diff;

    np = *tp;
    if (np == NULL) return;
    FixHeight(bst, np);
    dp = BSTData(bst, np);
    diff = Height(bst, dp->right) - Height(bst, dp->left);
    if (diff > 1) {
        cp = BSTData(bst, dp->right);
        if (Height(bst, cp->left) > Height(bst, cp->right)) {
            RotateRight(bst, &dp->right);
        }
        RotateLeft(bst, tp);
    } else if (diff < -1) {
        cp = BSTData(bst, dp->left);
        if (Height(bst, cp->right) > Height(bst, cp->left)) {
            RotateLeft(bst, &dp->left);
        }
        RotateRight(bst, tp);
    }
}

static void RotateLeft(bstADT bst, void **tp)
{
    void *parent, *child;

    parent = *tp;
    child = BSTData(bst, parent)->right;
    BSTData(bst, parent)->right = BSTData(bst, child)->left;
    BSTData(bst, child)->left = parent;
    FixHeight(bst, parent);
    FixHeight(bst, child);
    *tp = child;
}

static void RotateRight(bstADT bst, void **tp)
{
    void *parent, *child;

    parent = *tp;
    child = BSTData(bst, parent)->left;
    BSTData(bst, parent)->left = BSTData(bst, child)->right;
    BSTData(bst, child)->right = parent;
    FixHeight(bst, parent);
    FixHeight(bst, child);
    *tp = child;
}
