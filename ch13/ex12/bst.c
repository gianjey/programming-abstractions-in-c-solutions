/*
 * File: bst.c
 * -----------
 * Chapter 13, programming exercise 12.
 *
 * This file implements the bst.h interface and uses the AVL
 * algorithm to keep the tree balanced both when nodes are
 * inserted and when they are deleted.  Insertion is the same as
 * in exercise 11 (../ex11/bst.c); the new part is DeleteBSTNode,
 * which rebalances the tree on the way back from the deleted
 * node to the root and therefore runs in logarithmic time.
 * The code was written for this repository.  The children of a
 * node are indexed by side, so there is one function where a
 * left-hand and a right-hand version would otherwise be needed.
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
 * Macro: Toward
 * -------------
 * A balance factor is the height of the After subtree minus the
 * height of the Before subtree.  Toward(side) is the value it
 * has when the given side is the taller one by one level: -1 for
 * Before and +1 for After.  It is also the amount by which the
 * factor changes when that side gains a level.
 */

#define Toward(side) (2 * (side) - 1)

/*
 * Type: linksT
 * ------------
 * This is the part of a node that belongs to the package.  It
 * lies in the same block as the client's structure, at the
 * distance from the start of the block that is recorded in the
 * linksAt field of the tree.  Besides the children it holds the
 * balance factor of the node, which is -1, 0 or +1 whenever the
 * package is not in the middle of an operation.
 */

typedef struct {
    void *child[2];
    int balance;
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
static void Walk(bstADT bst, void *np, int turn, nodeFnT fn,
                 void *clientData);
static void ReleaseNode(void *np, void *clientData);
static bool InsertAVL(bstADT bst, void **slot, void *kp,
                      void *clientData, void **result);
static void Rebalance(bstADT bst, void **slot, int heavy);
static void Raise(bstADT bst, void **slot, int side);
static int HeightIfValid(bstADT bst, void *np);
static bool DeleteAVL(bstADT bst, void **slot, void *kp, void **result);
static bool Unlink(bstADT bst, void **slot);
static bool TakeLast(bstADT bst, void **slot, void **result);
static bool Shrunk(bstADT bst, void **slot, int side);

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
 * Implementation notes: InsertBSTNode, InsertAVL
 * ----------------------------------------------
 * InsertAVL works on the subtree to which the pointer at the
 * address slot refers.  It stores in *result the address of the
 * node that holds the key, creating that node if necessary, and
 * returns TRUE if the subtree is one level taller than it was.
 *
 * A new node is a subtree of height 1 where there was none, so
 * it always counts as growth.  At a node above it, nothing
 * changes unless the subtree on the side of the insertion has
 * grown.  When it has, the balance factor moves one step toward
 * that side, and its new value tells the three possible cases
 * apart:
 *
 *   - 0: the other side used to be the taller one.  The two
 *     sides are now level and the node is as tall as before.
 *   - one step toward the side of the insertion: the node used
 *     to be level.  It now leans, and it is one level taller.
 *   - two steps: the node was already leaning that way and is
 *     out of balance.  Rebalance rearranges it, which also takes
 *     back the level it had gained.
 */

void *InsertBSTNode(bstADT bst, void *kp, void *clientData)
{
    void *np;

    (void) InsertAVL(bst, &bst->top, kp, clientData, &np);
    return (np);
}

static bool InsertAVL(bstADT bst, void **slot, void *kp,
                      void *clientData, void **result)
{
    linksT *lp;
    void *np;
    int cmp, side;

    np = *slot;
    if (np == NULL) {
        np = GetBlock(bst->nodeBytes);
        lp = LinksOf(bst, np);
        lp->child[Before] = lp->child[After] = NULL;
        lp->balance = 0;
        bst->initNode(np, kp, clientData);
        *slot = *result = np;
        return (TRUE);
    }
    cmp = bst->compare(kp, np);
    if (cmp == 0) {
        *result = np;
        return (FALSE);
    }
    side = (cmp > 0);
    lp = LinksOf(bst, np);
    if (!InsertAVL(bst, &lp->child[side], kp, clientData, result)) {
        return (FALSE);
    }
    lp->balance += Toward(side);
    if (lp->balance == 0) return (FALSE);
    if (lp->balance == Toward(side)) return (TRUE);
    Rebalance(bst, slot, side);
    return (FALSE);
}

/*
 * Implementation notes: DeleteBSTNode, DeleteAVL
 * ----------------------------------------------
 * DeleteAVL is the counterpart of InsertAVL.  It removes the
 * key from the subtree to which the pointer at the address slot
 * refers, stores the address of the node it has taken out (NULL
 * if the key is not there) in *result and returns TRUE if the
 * subtree is one level shorter than it was.  Every node on the
 * way back whose subtree has lost a level calls Shrunk, which
 * corrects the balance factor, repairs the node if necessary
 * and works out whether the node itself is now shorter.
 */

void *DeleteBSTNode(bstADT bst, void *kp)
{
    void *np;

    (void) DeleteAVL(bst, &bst->top, kp, &np);
    return (np);
}

static bool DeleteAVL(bstADT bst, void **slot, void *kp, void **result)
{
    int cmp, side;

    *result = *slot;
    if (*slot == NULL) return (FALSE);
    cmp = bst->compare(kp, *slot);
    if (cmp == 0) return (Unlink(bst, slot));
    side = (cmp > 0);
    return (DeleteAVL(bst, &LinksOf(bst, *slot)->child[side], kp, result)
            && Shrunk(bst, slot, side));
}

/*
 * Function: Unlink
 * Usage: shorter = Unlink(bst, slot);
 * -----------------------------------
 * This function takes out of the tree the node to which *slot
 * refers and returns TRUE if the subtree that hung from *slot
 * is one level shorter as a result.
 *
 * A node that lacks a child on either side is replaced by its
 * child on the other side; since such a node is at most one
 * level above the bottom, the subtree always gets shorter.  A
 * node with two children is replaced by the node that comes
 * just before it in key order, the last node of its Before
 * subtree, which TakeLast extracts.  The substitute inherits the
 * children and the balance factor of the node that is leaving,
 * so the shape of the tree changes only inside the Before
 * subtree, and if that subtree has lost a level the substitute
 * is in the position of any node whose Before side has shrunk.
 */

static bool Unlink(bstADT bst, void **slot)
{
    linksT *gone;
    void *heir;
    bool shorter;
    int side;

    gone = LinksOf(bst, *slot);
    for (side = Before; side <= After; side++) {
        if (gone->child[side] == NULL) {
            *slot = gone->child[!side];
            return (TRUE);
        }
    }
    shorter = TakeLast(bst, &gone->child[Before], &heir);
    *LinksOf(bst, heir) = *gone;
    *slot = heir;
    return (shorter && Shrunk(bst, slot, Before));
}

/*
 * Function: TakeLast
 * Usage: shorter = TakeLast(bst, slot, &np);
 * ------------------------------------------
 * This function extracts the node with the greatest key from
 * the subtree to which *slot refers, which must not be empty,
 * and stores its address in *result.  That node has nothing on
 * its After side, so its Before child takes its place.  The
 * nodes above it, up to the root of the subtree, are rebalanced
 * like those above any other deletion, and the result is TRUE
 * if the subtree is one level shorter.
 */

static bool TakeLast(bstADT bst, void **slot, void **result)
{
    linksT *lp;

    lp = LinksOf(bst, *slot);
    if (lp->child[After] != NULL) {
        return (TakeLast(bst, &lp->child[After], result)
                && Shrunk(bst, slot, After));
    }
    *result = *slot;
    *slot = lp->child[Before];
    return (TRUE);
}

/*
 * Function: Shrunk
 * Usage: shorter = Shrunk(bst, slot, side);
 * -----------------------------------------
 * This function is called when the subtree on the given side of
 * the node at *slot has become one level shorter.  It returns
 * TRUE if that makes the node itself one level shorter, so that
 * the correction has to go on above it.  The balance factor
 * moves one step away from the side that shrank, and its new
 * value identifies the case:
 *
 *   - 0: the side that shrank was the taller one.  The node is
 *     level now, and it is shorter, because its height was the
 *     height of that side.
 *   - one step away: the node was level.  It leans now, but its
 *     height is that of the other side and has not changed.
 *   - two steps away: the node was already leaning to the other
 *     side and must be rebalanced.  Here deletion differs from
 *     insertion, because the child on the heavy side may have
 *     any of the three balance factors.  If that child is level,
 *     the rotation leaves it, in its new place at the top,
 *     leaning toward the side that shrank, and the height is
 *     what it was.  In the other two cases the rotation (single
 *     or double) produces a level node that is one level shorter
 *     than the subtree it replaces.  The balance factor of the
 *     node that ends up at *slot therefore gives the answer.
 */

static bool Shrunk(bstADT bst, void **slot, int side)
{
    linksT *lp;

    lp = LinksOf(bst, *slot);
    lp->balance -= Toward(side);
    if (lp->balance == Toward(!side)) return (FALSE);
    if (lp->balance != 0) {
        Rebalance(bst, slot, !side);
        lp = LinksOf(bst, *slot);
    }
    return (lp->balance == 0);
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
 * The tree is valid if every balance factor is -1, 0 or +1 and
 * agrees with the heights of the subtrees, which HeightIfValid
 * computes from scratch.
 */

bool BSTBalanceDataIsValid(bstADT bst)
{
    return (HeightIfValid(bst, bst->top) >= 0);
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
 * or, if there is no such node, it is NULL.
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

/*
 * Function: Rebalance
 * Usage: Rebalance(bst, slot, heavy);
 * -----------------------------------
 * This function repairs the node to which *slot refers when its
 * subtree on the heavy side has become two levels taller than
 * the other one.  The cure is to raise the child on the heavy
 * side into the place of the node.  That works only if the
 * extra height is on the outer side of that child.  If the child
 * leans inward instead, toward the middle of the tree, its own
 * inner child is raised above it first, which moves the extra
 * height to the outside; the two steps together are what is
 * known as a double rotation.  Raise keeps the balance factors
 * correct at every step, so nothing is left to adjust here.
 */

static void Rebalance(bstADT bst, void **slot, int heavy)
{
    void **childSlot;

    childSlot = &LinksOf(bst, *slot)->child[heavy];
    if (LinksOf(bst, *childSlot)->balance == Toward(!heavy)) {
        Raise(bst, childSlot, !heavy);
    }
    Raise(bst, slot, heavy);
}

/*
 * Function: Raise
 * Usage: Raise(bst, slot, side);
 * ------------------------------
 * This function performs a rotation: the child that the node at
 * *slot has on the given side moves up and takes its place.  The
 * node itself becomes the child of the newcomer on the opposite
 * side and adopts, in exchange, the subtree the newcomer had
 * there, whose keys lie between those of the two nodes.
 *
 * Both balance factors are recomputed from their old values.
 * Measure them so that a positive number means "taller on the
 * given side", and call them a for the node and b for its child.
 * The node loses the child and whatever the child had on the
 * outer side, and keeps the child's inner subtree, so its factor
 * becomes a' = a - 1 - max(b, 0).  The child gains the node on
 * its inner side, and its factor becomes b - 1 + min(a', 0).
 * The formulas make no assumption about a and b, which is why
 * one function serves for single and double rotations.
 */

static void Raise(bstADT bst, void **slot, int side)
{
    linksT *down, *up;
    void *lowered, *raised;
    int a, b;

    lowered = *slot;
    down = LinksOf(bst, lowered);
    raised = down->child[side];
    up = LinksOf(bst, raised);
    a = Toward(side) * down->balance;
    b = Toward(side) * up->balance;
    a -= 1 + ((b > 0) ? b : 0);
    b -= 1 - ((a < 0) ? a : 0);
    down->balance = Toward(side) * a;
    up->balance = Toward(side) * b;
    down->child[side] = up->child[!side];
    up->child[!side] = lowered;
    *slot = raised;
}

/*
 * Function: HeightIfValid
 * Usage: height = HeightIfValid(bst, np);
 * ---------------------------------------
 * This function returns the height of the subtree np if every
 * balance factor in it is in the range -1 to +1 and is equal to
 * the actual difference between the heights of the subtrees of
 * its node.  If some factor is wrong, the result is -1.
 */

static int HeightIfValid(bstADT bst, void *np)
{
    linksT *lp;
    int h[2];

    if (np == NULL) return (0);
    lp = LinksOf(bst, np);
    h[Before] = HeightIfValid(bst, lp->child[Before]);
    if (h[Before] < 0) return (-1);
    h[After] = HeightIfValid(bst, lp->child[After]);
    if (h[After] < 0) return (-1);
    if (lp->balance != h[After] - h[Before]) return (-1);
    if (lp->balance < -1 || lp->balance > 1) return (-1);
    return (1 + h[lp->balance > 0]);
}
