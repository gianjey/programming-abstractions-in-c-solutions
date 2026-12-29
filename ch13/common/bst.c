/*
 * File: bst.c
 * -----------
 * Chapter 13: support file for exercises 10 and 14.
 *
 * This file implements the bst.h interface without any
 * balancing.  It was written for this repository and is not the
 * code of Figure 13-10; the one idea it shares with the book is
 * the one the interface imposes, namely that the package keeps
 * its own data in the same block of memory as the client's
 * structure, after it.  Exercises 11, 12 and 13 replace this
 * file with versions that keep the tree balanced.
 *
 * The two children of a node are stored in an array indexed by
 * the side of the node (Before or After), so that code which
 * would otherwise come in mirror-image pairs is written once.
 * Searching, inserting and deleting are loops rather than
 * recursive functions and share a single helper, Seek.
 */

#include <stdio.h>
#include <stddef.h>
#include "genlib.h"
#include "cmpfn.h"
#include "bst.h"
#include "bstcheck.h"

/*
 * Constants: Before, After
 * ------------------------
 * These constants name the two sides of a node and are the
 * indices of its children: child[Before] is the root of the
 * subtree whose keys precede the key of the node, child[After]
 * that of the subtree whose keys follow it.  If cmp is the
 * nonzero result of comparing a key with a node, the expression
 * (cmp > 0) is the side on which that key belongs.
 */

enum { Before, After };

/*
 * Type: linksT
 * ------------
 * This is the part of a node that belongs to the package.  It
 * lies in the same block as the client's structure, at the
 * distance from the start of the block that is recorded in the
 * linksAt field of the tree.
 */

typedef struct {
    void *child[2];
} linksT;

/*
 * Type: bstCDT
 * ------------
 * The record for a tree holds the address of the topmost node
 * (NULL as long as the tree is empty), the two measurements
 * needed to allocate a node and to find the links inside it,
 * and the two functions received from the client.
 */

struct bstCDT {
    void *top;
    size_t linksAt;
    size_t nodeBytes;
    cmpFnT compare;
    nodeInitFnT initNode;
};

/*
 * Type: probeT
 * ------------
 * The offset of a member that follows a single character in a
 * structure is the alignment that the member requires.  This
 * type exists only to measure that value for linksT.
 */

typedef struct {
    char pad;
    linksT links;
} probeT;

/* Private function prototypes */

static linksT *LinksOf(bstADT bst, void *np);
static void **Seek(bstADT bst, void *kp);
static void Detach(bstADT bst, void **slot);
static void Walk(bstADT bst, void *np, int turn, nodeFnT fn,
                 void *clientData);
static void ReleaseNode(void *np, void *clientData);

/* Exported entries */

/*
 * Implementation notes: NewBST
 * ----------------------------
 * The links are placed at the first offset past the client's
 * structure that is a multiple of their alignment, so that they
 * are correctly aligned whatever the client's structure holds.
 */

bstADT NewBST(int size, cmpFnT cmpFn, nodeInitFnT nodeInitFn)
{
    bstADT bst;
    size_t unit, units;

    unit = offsetof(probeT, links);
    units = ((size_t) size + unit - 1) / unit;
    bst = New(bstADT);
    bst->compare = cmpFn;
    bst->initNode = nodeInitFn;
    bst->linksAt = units * unit;
    bst->nodeBytes = bst->linksAt + sizeof (linksT);
    bst->top = NULL;
    return (bst);
}

/*
 * Implementation notes: FreeBST
 * -----------------------------
 * The nodes are visited so that each one comes after both of
 * its subtrees (turn 2 of Walk) and is therefore no longer
 * needed when it is handed to the client's function or, if the
 * client supplied none, to ReleaseNode.
 */

void FreeBST(bstADT bst, nodeFnT freeNodeFn)
{
    if (freeNodeFn == NULL) freeNodeFn = ReleaseNode;
    Walk(bst, bst->top, 2, freeNodeFn, NULL);
    FreeBlock(bst);
}

void *FindBSTNode(bstADT bst, void *kp)
{
    return (*Seek(bst, kp));
}

/*
 * Implementation notes: InsertBSTNode
 * -----------------------------------
 * If the key is absent, Seek returns the address of the NULL
 * pointer at which the search left the tree, and that pointer
 * is exactly the one that must refer to the new node.  The node
 * starts without children and is then given to the client's
 * function, which stores the key in it.
 */

void *InsertBSTNode(bstADT bst, void *kp, void *clientData)
{
    void **slot, *np;
    linksT *lp;

    slot = Seek(bst, kp);
    if (*slot != NULL) return (*slot);
    np = GetBlock(bst->nodeBytes);
    lp = LinksOf(bst, np);
    lp->child[Before] = lp->child[After] = NULL;
    bst->initNode(np, kp, clientData);
    *slot = np;
    return (np);
}

void *DeleteBSTNode(bstADT bst, void *kp)
{
    void **slot, *np;

    slot = Seek(bst, kp);
    np = *slot;
    if (np != NULL) Detach(bst, slot);
    return (np);
}

/*
 * Implementation notes: MapBST
 * ----------------------------
 * Walk makes three turns at every node: turn 0 before the
 * subtrees, turn 1 between them and turn 2 after them.  A
 * traversal order is simply the choice of the turn in which
 * the client's function is called.
 */

void MapBST(nodeFnT fn, bstADT bst, traversalOrderT order,
            void *clientData)
{
    int turn;

    switch (order) {
      case PreOrder:  turn = 0; break;
      case InOrder:   turn = 1; break;
      case PostOrder: turn = 2; break;
      default:        turn = -1; break;
    }
    Walk(bst, bst->top, turn, fn, clientData);
}

void *BSTRoot(bstADT bst)
{
    return (bst->top);
}

void *BSTLeftChild(bstADT bst, void *np)
{
    if (np == NULL) Error("BSTLeftChild: NULL node");
    return (LinksOf(bst, np)->child[Before]);
}

void *BSTRightChild(bstADT bst, void *np)
{
    if (np == NULL) Error("BSTRightChild: NULL node");
    return (LinksOf(bst, np)->child[After]);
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
 * Function: LinksOf
 * Usage: lp = LinksOf(bst, np);
 * -----------------------------
 * This function returns the address of the package's part of
 * the node np.
 */

static linksT *LinksOf(bstADT bst, void *np)
{
    return ((linksT *) ((char *) np + bst->linksAt));
}

/*
 * Function: Seek
 * Usage: slot = Seek(bst, kp);
 * ----------------------------
 * This function searches the tree for a key and returns the
 * address of the pointer at which the search stopped.  That
 * pointer is either the top field of the tree or a child field
 * of some node.  It refers to the node that contains the key
 * or, if there is no such node, it is NULL and marks the place
 * where the key would have to be added.  Returning the address
 * of the pointer rather than its value lets the same function
 * serve searches, insertions and deletions.
 */

static void **Seek(bstADT bst, void *kp)
{
    void **slot;
    int cmp;

    slot = &bst->top;
    while (*slot != NULL) {
        cmp = bst->compare(kp, *slot);
        if (cmp == 0) break;
        slot = &LinksOf(bst, *slot)->child[cmp > 0];
    }
    return (slot);
}

/*
 * Function: Detach
 * Usage: Detach(bst, slot);
 * -------------------------
 * This function takes out of the tree the node to which *slot
 * refers.  A node that lacks a child on either side is replaced
 * by its child on the other side, which may be NULL as well.  A
 * node with two children is replaced by the node that comes
 * just before it in key order, which is the last node of its
 * Before subtree.  That node has nothing on its After side, so
 * it can first be detached in the simple way and then be given
 * both subtrees of the node that is leaving.
 */

static void Detach(bstADT bst, void **slot)
{
    linksT *gone, *heir;
    void **from, *np;
    int side;

    gone = LinksOf(bst, *slot);
    for (side = Before; side <= After; side++) {
        if (gone->child[side] == NULL) {
            *slot = gone->child[!side];
            return;
        }
    }
    from = &gone->child[Before];
    while ((heir = LinksOf(bst, *from))->child[After] != NULL) {
        from = &heir->child[After];
    }
    np = *from;
    *from = heir->child[Before];
    *heir = *gone;
    *slot = np;
}

/*
 * Function: Walk
 * Usage: Walk(bst, np, turn, fn, clientData);
 * -------------------------------------------
 * This function goes through the subtree whose root is np and
 * calls fn for each of its nodes in the turn selected by the
 * caller (see MapBST); if turn is not 0, 1 or 2, fn is never
 * called.  The children are copied before anything else is
 * done, so fn is free to release the node it receives.
 */

static void Walk(bstADT bst, void *np, int turn, nodeFnT fn,
                 void *clientData)
{
    linksT copy;
    int i;

    if (np == NULL) return;
    copy = *LinksOf(bst, np);
    for (i = 0; i <= 2; i++) {
        if (i == turn) fn(np, clientData);
        if (i < 2) Walk(bst, copy.child[i], turn, fn, clientData);
    }
}

/*
 * Function: ReleaseNode
 * ---------------------
 * This is the function FreeBST applies to the nodes when the
 * client has not supplied one.
 */

static void ReleaseNode(void *np, void *clientData)
{
    FreeBlock(np);
}
