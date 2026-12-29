/*
 * File: bst.c
 * -----------
 * Chapter 13, programming exercise 13.
 *
 * This file implements the bst.h interface using red-black trees
 * to keep the tree balanced.  Every node has a color, and the
 * tree always satisfies three rules:
 *
 *   1. the root is black;
 *   2. the parent of a red node is black;
 *   3. every path from the root to the bottom of the tree
 *      contains the same number of black nodes.
 *
 * As a result no path can be more than twice as long as any
 * other, and the operations run in logarithmic time.
 *
 * The file starts from the unbalanced version in
 * ../common/bst.c and, like it, was written for this repository.
 * Insertion applies the operations that the exercise describes
 * and illustrates in Figure 13-14.  Deletion, which the exercise
 * does not discuss, is rebalanced too, so that the three rules
 * hold after any sequence of operations.  The children of a node
 * are indexed by side, so there is one function where a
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
 * Type: linksT
 * ------------
 * This is the part of a node that belongs to the package.  It
 * lies in the same block as the client's structure, at the
 * distance from the start of the block that is recorded in the
 * linksAt field of the tree.  Besides the children it holds the
 * color of the node, as a flag that is TRUE for a red node and
 * FALSE for a black one.
 */

typedef struct {
    void *child[2];
    bool red;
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
static void InsertRB(bstADT bst, void **slot, void *kp,
                     void *clientData, void **result);
static bool DeleteRB(bstADT bst, void **slot, void *kp, void **result);
static bool Unlink(bstADT bst, void **slot);
static bool TakeLast(bstADT bst, void **slot, void **result);
static bool Bypass(bstADT bst, void **slot);
static bool IsRed(bstADT bst, void *np);
static bool RedPairAt(bstADT bst, void *np);
static void SeparateReds(bstADT bst, void **slot, int side);
static bool Replenish(bstADT bst, void **slot, int side);
static void Raise(bstADT bst, void **slot, int side);
static int BlackHeightIfValid(bstADT bst, void *np);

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
 * Implementation notes: InsertBSTNode, InsertRB
 * ---------------------------------------------
 * A new node is red.  That leaves the number of black nodes on
 * every path as it was, but the parent of the new node may be
 * red as well, which the second rule forbids.  InsertRB inserts
 * the key into the subtree to which the pointer at the address
 * slot refers and stores the address of its node in *result.
 * On the way back, each node on the search path looks at the
 * child through which the insertion went: if that child is red
 * and has a red child of its own, SeparateReds removes the
 * fault.  One of the remedies (the change of colors) makes the
 * node itself red, so the test has to be repeated at every
 * level above.  The root may end up red; InsertBSTNode then
 * simply paints it black, which gives every path one more black
 * node at the same time.
 */

void *InsertBSTNode(bstADT bst, void *kp, void *clientData)
{
    void *np;

    InsertRB(bst, &bst->top, kp, clientData, &np);
    LinksOf(bst, bst->top)->red = FALSE;
    return (np);
}

static void InsertRB(bstADT bst, void **slot, void *kp,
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
        lp->red = TRUE;
        bst->initNode(np, kp, clientData);
        *slot = np;
    } else if ((cmp = bst->compare(kp, np)) != 0) {
        side = (cmp > 0);
        lp = LinksOf(bst, np);
        InsertRB(bst, &lp->child[side], kp, clientData, result);
        if (RedPairAt(bst, lp->child[side])) SeparateReds(bst, slot, side);
        return;
    }
    *result = np;
}

/*
 * Implementation notes: DeleteBSTNode, DeleteRB
 * ---------------------------------------------
 * The exercise describes only insertion, but a deletion that
 * ignored the colors would destroy the red-black structure, so
 * this implementation rebalances after deletions as well.
 *
 * Taking out a red node does no harm.  Taking out a black one
 * leaves the paths that went through it one black node short.
 * DeleteRB removes the key from the subtree to which the
 * pointer at the address slot refers, stores the address of the
 * node it has taken out (NULL if the key is not there) in
 * *result and returns TRUE if every path through that subtree
 * now lacks one black node.  In that case the node above calls
 * Replenish, which either makes up for the loss or hands it on
 * to the next level.  A loss that reaches the root needs no
 * cure, because it then affects all the paths alike.
 */

void *DeleteBSTNode(bstADT bst, void *kp)
{
    void *np;

    (void) DeleteRB(bst, &bst->top, kp, &np);
    if (bst->top != NULL) LinksOf(bst, bst->top)->red = FALSE;
    return (np);
}

static bool DeleteRB(bstADT bst, void **slot, void *kp, void **result)
{
    int cmp, side;

    *result = *slot;
    if (*slot == NULL) return (FALSE);
    cmp = bst->compare(kp, *slot);
    if (cmp == 0) return (Unlink(bst, slot));
    side = (cmp > 0);
    return (DeleteRB(bst, &LinksOf(bst, *slot)->child[side], kp, result)
            && Replenish(bst, slot, side));
}

/*
 * Function: Unlink
 * Usage: short = Unlink(bst, slot);
 * ---------------------------------
 * This function takes out of the tree the node to which *slot
 * refers and returns TRUE if the paths through *slot are left
 * one black node short.  A node that lacks a child on either
 * side is handled by Bypass.  A node with two children is
 * replaced by the node that comes just before it in key order,
 * the last node of its Before subtree, which TakeLast extracts.
 * The substitute inherits the children and the color of the
 * node that is leaving, so the colors change only around the
 * place the substitute came from.
 */

static bool Unlink(bstADT bst, void **slot)
{
    linksT *gone;
    void *heir;
    bool lacking;

    gone = LinksOf(bst, *slot);
    if (gone->child[Before] == NULL || gone->child[After] == NULL) {
        return (Bypass(bst, slot));
    }
    lacking = TakeLast(bst, &gone->child[Before], &heir);
    *LinksOf(bst, heir) = *gone;
    *slot = heir;
    return (lacking && Replenish(bst, slot, Before));
}

/*
 * Function: TakeLast
 * Usage: short = TakeLast(bst, slot, &np);
 * ----------------------------------------
 * This function extracts the node with the greatest key from
 * the subtree to which *slot refers, which must not be empty,
 * stores its address in *result and returns TRUE if the paths
 * through *slot are left one black node short.
 */

static bool TakeLast(bstADT bst, void **slot, void **result)
{
    void **next;

    next = &LinksOf(bst, *slot)->child[After];
    if (*next != NULL) {
        return (TakeLast(bst, next, result)
                && Replenish(bst, slot, After));
    }
    *result = *slot;
    return (Bypass(bst, slot));
}

/*
 * Function: Bypass
 * Usage: short = Bypass(bst, slot);
 * ---------------------------------
 * This function takes out the node to which *slot refers, which
 * must have at most one child, by making *slot refer to that
 * child (or to nothing).  If the node was red, no path loses a
 * black node.  If it was black and the child is red, the child
 * is painted black and stands in for it.  Otherwise the paths
 * through *slot have one black node too few, and the function
 * returns TRUE.
 */

static bool Bypass(bstADT bst, void **slot)
{
    linksT *gone;

    gone = LinksOf(bst, *slot);
    *slot = gone->child[gone->child[Before] == NULL];
    if (gone->red) return (FALSE);
    if (!IsRed(bst, *slot)) return (TRUE);
    LinksOf(bst, *slot)->red = FALSE;
    return (FALSE);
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
 * The tree is valid if the root is black and BlackHeightIfValid
 * finds neither a red node with a red child nor two paths with
 * different numbers of black nodes.
 */

bool BSTBalanceDataIsValid(bstADT bst)
{
    if (IsRed(bst, bst->top)) return (FALSE);
    return (BlackHeightIfValid(bst, bst->top) >= 0);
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
 * Function: IsRed
 * Usage: if (IsRed(bst, np)) . . .
 * --------------------------------
 * This function returns TRUE if np is a red node.  A missing
 * node (NULL) counts as black.
 */

static bool IsRed(bstADT bst, void *np)
{
    return (np != NULL && LinksOf(bst, np)->red);
}

/*
 * Function: RedPairAt
 * Usage: if (RedPairAt(bst, np)) . . .
 * ------------------------------------
 * This function returns TRUE if np is a red node and at least
 * one of its children is red too, which is the fault that an
 * insertion can introduce.
 */

static bool RedPairAt(bstADT bst, void *np)
{
    linksT *lp;

    if (!IsRed(bst, np)) return (FALSE);
    lp = LinksOf(bst, np);
    return (IsRed(bst, lp->child[Before]) || IsRed(bst, lp->child[After]));
}

/*
 * Function: SeparateReds
 * Usage: SeparateReds(bst, slot, side);
 * -------------------------------------
 * This function applies the balancing operations of Figure
 * 13-14.  In the names of the figure, the node at *slot is N1,
 * which is black; N2 is its child on the given side, which is
 * red and has a red child N3; N4 is the other child of N1.
 *
 *   - If N4 is red, only colors change: N2 and N4 become black
 *     and N1 red.  Every path keeps its number of black nodes,
 *     but N1 may now be the red child of a red parent, which is
 *     for the levels above to find out.
 *   - If N4 is black or missing and N3 is the outer child of N2
 *     (on the same side of N2 as N2 is of N1), raising N2 above
 *     N1 is enough.
 *   - If N4 is black or missing and N3 is the inner child of N2,
 *     N3 is first raised above N2 and then above N1.
 *
 * Whichever node is raised above N1 becomes black, and N1, now
 * one of its children, becomes red.
 */

static void SeparateReds(bstADT bst, void **slot, int side)
{
    linksT *n1, *n2;
    int i;

    n1 = LinksOf(bst, *slot);
    n2 = LinksOf(bst, n1->child[side]);
    if (IsRed(bst, n1->child[!side])) {
        for (i = Before; i <= After; i++) {
            LinksOf(bst, n1->child[i])->red = FALSE;
        }
    } else {
        if (!IsRed(bst, n2->child[side])) {
            Raise(bst, &n1->child[side], !side);
        }
        Raise(bst, slot, side);
        LinksOf(bst, *slot)->red = FALSE;
    }
    n1->red = TRUE;
}

/*
 * Function: Replenish
 * Usage: short = Replenish(bst, slot, side);
 * ------------------------------------------
 * This function is called after a deletion when the paths
 * through the subtree on the given side of the node at *slot
 * have one black node fewer than the paths through its other
 * subtree.  It returns TRUE if, when it has finished, all the
 * paths through *slot are one black node short, so that the
 * correction must go on at the level above.
 *
 * Call the node P and its child on the other side S; S exists,
 * because its paths hold at least one black node.  "Near" and
 * "far" describe the children of S as seen from the side that
 * is short.
 *
 *   1. S is red.  S is raised above P and the two exchange
 *      colors.  P is now red, the node that has become its new
 *      opposite child is black, and the shortage is still on
 *      the same side of P; so the function is applied again to
 *      P, where one of the cases below settles the matter.
 *   2. S is black and has no red child.  S is painted red,
 *      which takes a black node away from the paths on its side
 *      as well.  If P is red, painting P black gives it back to
 *      both sides; if P is black, the shortage moves up.
 *   3. S is black and only its near child is red.  That child
 *      is raised above S and exchanges colors with it, which
 *      turns the situation into case 4.
 *   4. S is black and its far child is red.  S is raised above
 *      P and takes the color of P, while P and the far child
 *      become black.  The short side gains the black node it
 *      lacked, and the other side keeps its number.
 */

static bool Replenish(bstADT bst, void **slot, int side)
{
    linksT *p, *s;

    p = LinksOf(bst, *slot);
    s = LinksOf(bst, p->child[!side]);
    if (s->red) {
        Raise(bst, slot, !side);
        s->red = FALSE;
        p->red = TRUE;
        (void) Replenish(bst, &s->child[side], side);
        return (FALSE);
    }
    if (!IsRed(bst, s->child[side]) && !IsRed(bst, s->child[!side])) {
        s->red = TRUE;
        if (!p->red) return (TRUE);
        p->red = FALSE;
        return (FALSE);
    }
    if (!IsRed(bst, s->child[!side])) {
        Raise(bst, &p->child[!side], side);
        s->red = TRUE;
        s = LinksOf(bst, p->child[!side]);
    }
    s->red = p->red;
    p->red = FALSE;
    LinksOf(bst, s->child[!side])->red = FALSE;
    Raise(bst, slot, !side);
    return (FALSE);
}

/*
 * Function: Raise
 * Usage: Raise(bst, slot, side);
 * ------------------------------
 * This function performs a rotation: the child that the node at
 * *slot has on the given side moves up and takes its place.  The
 * node itself becomes the child of the newcomer on the opposite
 * side and adopts, in exchange, the subtree the newcomer had
 * there, whose keys lie between those of the two nodes.  The
 * colors are left as they are.
 */

static void Raise(bstADT bst, void **slot, int side)
{
    linksT *down, *up;
    void *lowered, *raised;

    lowered = *slot;
    down = LinksOf(bst, lowered);
    raised = down->child[side];
    up = LinksOf(bst, raised);
    down->child[side] = up->child[!side];
    up->child[!side] = lowered;
    *slot = raised;
}

/*
 * Function: BlackHeightIfValid
 * Usage: count = BlackHeightIfValid(bst, np);
 * -------------------------------------------
 * This function checks the subtree np and returns the number of
 * black nodes on each path from np down to the bottom of the
 * tree.  The result is -1 if a red node has a red child or if
 * the two subtrees of some node disagree about that number.
 * The paths are followed down to the NULL pointers, which is at
 * least as strict as stopping at the leaves.
 */

static int BlackHeightIfValid(bstADT bst, void *np)
{
    linksT *lp;
    int count[2], side;

    if (np == NULL) return (0);
    if (RedPairAt(bst, np)) return (-1);
    lp = LinksOf(bst, np);
    for (side = Before; side <= After; side++) {
        count[side] = BlackHeightIfValid(bst, lp->child[side]);
        if (count[side] < 0) return (-1);
    }
    if (count[Before] != count[After]) return (-1);
    return (count[Before] + !lp->red);
}
