/*
 * File: bst.c
 * -----------
 * Chapter 13, programming exercise 11.
 *
 * This file implements the bst.h interface and uses the AVL
 * algorithm to keep the tree balanced as nodes are inserted.
 * It starts from the unbalanced version in ../common/bst.c,
 * adds a balance factor to the package's part of each node and
 * replaces the insertion function with InsertAVL, which applies
 * the algorithm the book presents in Figure 13-7: an insertion
 * reports whether the subtree it worked on has grown, every
 * node on the way back corrects its balance factor, and a node
 * that gets out of balance is repaired by a single or a double
 * rotation.  The code itself was written for this repository.
 * As in ../common/bst.c the children of a node are indexed by
 * side, so there is one function where a left-hand and a
 * right-hand version would otherwise be needed.
 *
 * The exercise covers insertion only.  Deletion works and leaves
 * the tree balanced, but does so by brute force (see the notes
 * for DeleteBSTNode); exercise 12 does it properly.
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
static void RebuildWithout(bstADT bst, void *leaving);
static int CountNodes(bstADT bst, void *np);
static void **ListNodes(bstADT bst, void *np, void *leaving,
                        void **next);
static void *LinkRange(bstADT bst, void **first, int n, int *heightPtr);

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
 * Implementation notes: DeleteBSTNode
 * -----------------------------------
 * Exercise 11 asks only for balanced insertion; rebalancing
 * after a deletion is the subject of exercise 12.  The balance
 * factors must nevertheless remain correct, because InsertAVL
 * depends on them.  This version therefore uses brute force: it
 * finds the node and then rebuilds the whole tree in perfectly
 * balanced form from all the other nodes, which is simple and
 * correct but takes time proportional to the number of nodes.
 * The version in ex12/bst.c does the job in logarithmic time.
 */

void *DeleteBSTNode(bstADT bst, void *kp)
{
    void *np;

    np = *Seek(bst, kp);
    if (np != NULL) RebuildWithout(bst, np);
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

/*
 * Function: RebuildWithout
 * Usage: RebuildWithout(bst, leaving);
 * ------------------------------------
 * This function removes the node leaving, which must be in the
 * tree, and rearranges the remaining nodes so that the tree is
 * balanced, setting every balance factor.  It lists the nodes
 * that stay in an array, in key order, and lets LinkRange
 * connect them again.
 */

static void RebuildWithout(bstADT bst, void *leaving)
{
    void **list;
    int n, height;

    n = CountNodes(bst, bst->top) - 1;
    list = NewArray(n + 1, void *);
    (void) ListNodes(bst, bst->top, leaving, list);
    bst->top = LinkRange(bst, list, n, &height);
    FreeBlock(list);
}

/*
 * Function: CountNodes
 * Usage: n = CountNodes(bst, np);
 * -------------------------------
 * This function returns the number of nodes in the subtree np.
 */

static int CountNodes(bstADT bst, void *np)
{
    linksT *lp;

    if (np == NULL) return (0);
    lp = LinksOf(bst, np);
    return (1 + CountNodes(bst, lp->child[Before])
              + CountNodes(bst, lp->child[After]));
}

/*
 * Function: ListNodes
 * Usage: next = ListNodes(bst, np, leaving, next);
 * ------------------------------------------------
 * This function stores the nodes of the subtree np, except the
 * node leaving, in key order in the array elements that begin at
 * next, and returns the address of the first element it has not
 * used.
 */

static void **ListNodes(bstADT bst, void *np, void *leaving,
                        void **next)
{
    linksT *lp;

    if (np == NULL) return (next);
    lp = LinksOf(bst, np);
    next = ListNodes(bst, lp->child[Before], leaving, next);
    if (np != leaving) *next++ = np;
    return (ListNodes(bst, lp->child[After], leaving, next));
}

/*
 * Function: LinkRange
 * Usage: np = LinkRange(bst, first, n, &height);
 * ----------------------------------------------
 * This function builds a balanced tree from n nodes, which are
 * the array elements beginning at first and are in key order.
 * It returns the root of the tree and stores its height in
 * *heightPtr.  The root is the node in the middle (the earlier
 * of the two middle ones if n is even); the nodes on each side
 * of it are arranged in the same way.
 */

static void *LinkRange(bstADT bst, void **first, int n, int *heightPtr)
{
    linksT *lp;
    int nBefore, h[2];

    if (n <= 0) {
        *heightPtr = 0;
        return (NULL);
    }
    nBefore = (n - 1) / 2;
    lp = LinksOf(bst, first[nBefore]);
    lp->child[Before] = LinkRange(bst, first, nBefore, &h[Before]);
    lp->child[After] = LinkRange(bst, first + nBefore + 1,
                                 n - nBefore - 1, &h[After]);
    lp->balance = h[After] - h[Before];
    *heightPtr = 1 + h[lp->balance > 0];
    return (first[nBefore]);
}
