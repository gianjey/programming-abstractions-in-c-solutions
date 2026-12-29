/*
 * File: bst.c
 * -----------
 * This file implements the bst.h interface.  The code was
 * written for this repository; only the interface is the one of
 * the book.  The tree is a height-balanced (AVL) tree, so that
 * the operations stay logarithmic even when the keys arrive in
 * sorted order, which is exactly what happens when the set
 * package copies one set into another.
 *
 * A node is one block of memory.  The client's data comes
 * first, so that the address of the node is also the address of
 * its key; the bookkeeping of the package (linkT) is placed
 * after it, at a distance that is the same for all the nodes of
 * a tree.
 */

#include <stdio.h>
#include <stddef.h>
#include "genlib.h"
#include "cmpfn.h"
#include "bst.h"

/*
 * Constants: Smaller, Larger
 * --------------------------
 * These are the indices of the two subtrees of a node: the one
 * with the keys that come before the key of the node and the
 * one with the keys that come after it.  Because they are
 * numbers, "the other side" of side is simply 1 - side, and one
 * function can serve for both mirror-image cases of an
 * operation.
 */

#define Smaller 0
#define Larger 1

/*
 * Type: linkT
 * -----------
 * This is the part of a node that belongs to the package: the
 * two subtrees and the number of levels of the subtree rooted
 * at the node (1 for a leaf).
 */

typedef struct {
    void *kid[2];
    int levels;
} linkT;

/*
 * Type: bstCDT
 * ------------
 * This is the concrete type of a tree.  The field linkOffset is
 * the distance in bytes from the beginning of a node to its
 * linkT; it is the size of the client's data rounded up to a
 * multiple of the pointer size, which keeps the linkT aligned.
 */

struct bstCDT {
    void *top;
    size_t linkOffset;
    cmpFnT order;
    nodeInitFnT fill;
};

/* Private function prototypes */

static linkT *Links(bstADT bst, void *np);
static void *Plant(bstADT bst, void **slot, void *kp, void *clientData);
static void *Uproot(bstADT bst, void **slot, void *kp);
static void *TakeFirst(bstADT bst, void **slot);
static void Visit(bstADT bst, void *np, nodeFnT fn, int turn,
                  void *clientData);
static void Discard(bstADT bst, void *np, nodeFnT freeNodeFn);
static int Levels(bstADT bst, void *np);
static void Measure(bstADT bst, void *np);
static void Level(bstADT bst, void **slot);
static void Raise(bstADT bst, void **slot, int side);

/* Exported entries */

bstADT NewBST(int userSize, cmpFnT cmpFn, nodeInitFnT nodeInitFn)
{
    bstADT bst;
    size_t unit, units;

    unit = sizeof (void *);
    units = ((size_t) userSize + unit - 1) / unit;
    bst = New(bstADT);
    bst->top = NULL;
    bst->linkOffset = units * unit;
    bst->order = cmpFn;
    bst->fill = nodeInitFn;
    return (bst);
}

void FreeBST(bstADT bst, nodeFnT freeNodeFn)
{
    Discard(bst, bst->top, freeNodeFn);
    FreeBlock(bst);
}

void *FindBSTNode(bstADT bst, void *kp)
{
    void *np;
    int cmp;

    for (np = bst->top; np != NULL; np = Links(bst, np)->kid[cmp > 0]) {
        cmp = bst->order(kp, np);
        if (cmp == 0) break;
    }
    return (np);
}

void *InsertBSTNode(bstADT bst, void *kp, void *clientData)
{
    return (Plant(bst, &bst->top, kp, clientData));
}

void *DeleteBSTNode(bstADT bst, void *kp)
{
    return (Uproot(bst, &bst->top, kp));
}

/*
 * Implementation notes: MapBST
 * ----------------------------
 * The three orders differ only in the moment at which a node is
 * handed to the client: before its two subtrees, between them
 * or after them.  MapBST turns the order into that moment (0, 1
 * or 2) and Visit does the rest.
 */

void MapBST(nodeFnT fn, bstADT bst, traversalOrderT order,
            void *clientData)
{
    int turn;

    turn = 1;
    switch (order) {
      case PreOrder:  turn = 0; break;
      case InOrder:   turn = 1; break;
      case PostOrder: turn = 2; break;
    }
    Visit(bst, bst->top, fn, turn, clientData);
}

void *BSTRoot(bstADT bst)
{
    return (bst->top);
}

void *BSTLeftChild(bstADT bst, void *np)
{
    if (np == NULL) Error("BSTLeftChild: NULL is not a node");
    return (Links(bst, np)->kid[Smaller]);
}

void *BSTRightChild(bstADT bst, void *np)
{
    if (np == NULL) Error("BSTRightChild: NULL is not a node");
    return (Links(bst, np)->kid[Larger]);
}

/* Private functions */

/*
 * Function: Links
 * Usage: lp = Links(bst, np);
 * ---------------------------
 * This function returns the address of the package's part of
 * the node np.
 */

static linkT *Links(bstADT bst, void *np)
{
    return ((linkT *) ((char *) np + bst->linkOffset));
}

/*
 * Function: Plant
 * Usage: np = Plant(bst, &subtree, kp, clientData);
 * -------------------------------------------------
 * This function does the work of InsertBSTNode on the subtree
 * whose root pointer is stored in *slot.  When it runs off the
 * bottom of the tree, the key is new: a leaf is allocated,
 * hooked into the slot and given to the client's function to be
 * filled in.  Every subtree on the way back up is levelled
 * again, because the new leaf may have made it lopsided.
 */

static void *Plant(bstADT bst, void **slot, void *kp, void *clientData)
{
    void *np, *found;
    linkT *lp;
    int cmp;

    np = *slot;
    if (np == NULL) {
        np = GetBlock(bst->linkOffset + sizeof (linkT));
        lp = Links(bst, np);
        lp->kid[Smaller] = lp->kid[Larger] = NULL;
        lp->levels = 1;
        *slot = np;
        if (bst->fill != NULL) bst->fill(np, kp, clientData);
        return (np);
    }
    cmp = bst->order(kp, np);
    if (cmp == 0) return (np);
    found = Plant(bst, &Links(bst, np)->kid[cmp > 0], kp, clientData);
    Level(bst, slot);
    return (found);
}

/*
 * Function: Uproot
 * Usage: np = Uproot(bst, &subtree, kp);
 * --------------------------------------
 * This function does the work of DeleteBSTNode on the subtree
 * whose root pointer is stored in *slot: it takes the node with
 * the given key out of the tree and returns it, or returns NULL
 * if there is no such node.  A node with at most one subtree is
 * replaced by that subtree.  A node with two is replaced by the
 * node that follows it in key order, which is the first node of
 * its Larger subtree and takes over both subtrees.  Nodes are
 * relinked and never copied, since their contents belong to the
 * client.
 */

static void *Uproot(bstADT bst, void **slot, void *kp)
{
    void *np, *victim, *heir;
    linkT *lp;
    int cmp;

    np = *slot;
    if (np == NULL) return (NULL);
    lp = Links(bst, np);
    cmp = bst->order(kp, np);
    if (cmp != 0) {
        victim = Uproot(bst, &lp->kid[cmp > 0], kp);
        if (victim != NULL) Level(bst, slot);
        return (victim);
    }
    if (lp->kid[Smaller] == NULL || lp->kid[Larger] == NULL) {
        *slot = lp->kid[lp->kid[Smaller] == NULL ? Larger : Smaller];
    } else {
        heir = TakeFirst(bst, &lp->kid[Larger]);
        *Links(bst, heir) = *lp;
        *slot = heir;
    }
    lp->kid[Smaller] = lp->kid[Larger] = NULL;
    Level(bst, slot);
    return (np);
}

/*
 * Function: TakeFirst
 * Usage: np = TakeFirst(bst, &subtree);
 * -------------------------------------
 * This function unhooks and returns the node with the first key
 * of a subtree that is not empty.
 */

static void *TakeFirst(bstADT bst, void **slot)
{
    void *np, *first;
    linkT *lp;

    np = *slot;
    lp = Links(bst, np);
    if (lp->kid[Smaller] == NULL) {
        *slot = lp->kid[Larger];
        return (np);
    }
    first = TakeFirst(bst, &lp->kid[Smaller]);
    Level(bst, slot);
    return (first);
}

/*
 * Function: Visit
 * Usage: Visit(bst, np, fn, turn, clientData);
 * --------------------------------------------
 * This function applies fn to the nodes of the subtree np.  The
 * work on a node has three steps; fn is called at step number
 * turn, and the first two steps are each followed by the walk
 * of one subtree.
 */

static void Visit(bstADT bst, void *np, nodeFnT fn, int turn,
                  void *clientData)
{
    void *kid[2];
    int step;

    if (np == NULL) return;
    kid[Smaller] = Links(bst, np)->kid[Smaller];
    kid[Larger] = Links(bst, np)->kid[Larger];
    for (step = 0; step <= 2; step++) {
        if (step == turn) fn(np, clientData);
        if (step < 2) Visit(bst, kid[step], fn, turn, clientData);
    }
}

/*
 * Function: Discard
 * Usage: Discard(bst, np, freeNodeFn);
 * ------------------------------------
 * This function releases the nodes of a subtree, children
 * before parents.  The client's function, if there is one, is
 * expected to free the node it receives.
 */

static void Discard(bstADT bst, void *np, nodeFnT freeNodeFn)
{
    int side;

    if (np == NULL) return;
    for (side = Smaller; side <= Larger; side++) {
        Discard(bst, Links(bst, np)->kid[side], freeNodeFn);
    }
    if (freeNodeFn != NULL) {
        freeNodeFn(np, NULL);
    } else {
        FreeBlock(np);
    }
}

/*
 * Functions: Levels, Measure
 * --------------------------
 * Levels returns the number of levels of a subtree, which is 0
 * for an empty one.  Measure brings the count stored in a node
 * up to date, assuming that the counts of its children are
 * right.
 */

static int Levels(bstADT bst, void *np)
{
    if (np == NULL) return (0);
    return (Links(bst, np)->levels);
}

static void Measure(bstADT bst, void *np)
{
    linkT *lp;
    int below, other;

    lp = Links(bst, np);
    below = Levels(bst, lp->kid[Smaller]);
    other = Levels(bst, lp->kid[Larger]);
    if (other > below) below = other;
    lp->levels = below + 1;
}

/*
 * Function: Level
 * Usage: Level(bst, &subtree);
 * ----------------------------
 * This function restores the balance of a subtree whose two
 * children are balanced themselves but may now differ by two
 * levels.  If they do, the taller child is raised to the root.
 * Raising it is not enough when its own taller side is the one
 * that faces the middle of the tree; in that case the
 * grandchild on that side is raised first.
 */

static void Level(bstADT bst, void **slot)
{
    linkT *lp, *cp;
    int tall, excess;

    if (*slot == NULL) return;
    Measure(bst, *slot);
    lp = Links(bst, *slot);
    excess = Levels(bst, lp->kid[Larger]) - Levels(bst, lp->kid[Smaller]);
    if (excess >= -1 && excess <= 1) return;
    tall = (excess > 0) ? Larger : Smaller;
    cp = Links(bst, lp->kid[tall]);
    if (Levels(bst, cp->kid[1 - tall]) > Levels(bst, cp->kid[tall])) {
        Raise(bst, &lp->kid[tall], 1 - tall);
    }
    Raise(bst, slot, tall);
}

/*
 * Function: Raise
 * Usage: Raise(bst, &subtree, side);
 * ----------------------------------
 * This function performs a rotation: the child on the given
 * side of the root of the subtree becomes the new root, the old
 * root becomes its child on the opposite side, and the subtree
 * that lay between the two changes parent.  The order of the
 * keys is not affected.
 */

static void Raise(bstADT bst, void **slot, int side)
{
    void *old, *riser;

    old = *slot;
    riser = Links(bst, old)->kid[side];
    Links(bst, old)->kid[side] = Links(bst, riser)->kid[1 - side];
    Links(bst, riser)->kid[1 - side] = old;
    Measure(bst, old);
    Measure(bst, riser);
    *slot = riser;
}
