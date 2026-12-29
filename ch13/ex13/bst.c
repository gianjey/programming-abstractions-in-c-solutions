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
 * The file has the same organization as the unbalanced version
 * in ../common/bst.c.  Insertion follows the algorithm that the
 * exercise describes and illustrates in Figure 13-14.  Deletion,
 * which the exercise does not discuss, is rebalanced too, so
 * that the three rules hold after any sequence of operations.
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
 * Type: colorT
 * ------------
 * This type lists the two colors a node can have.
 */

typedef enum { Red, Black } colorT;

/*
 * Type: bstDataT
 * --------------
 * This record follows the client's structure in every node and
 * holds what the package needs to maintain the tree:
 * the pointers to the two children and the color of the node.
 * The function BSTData converts the address of a node into the
 * address of this record.
 */

typedef struct {
    treeT left, right;
    colorT color;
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
static void InsertRB(bstADT bst, treeT *tptr, void *kp,
                     void *clientData, treeT *npp);
static bool DeleteRB(bstADT bst, treeT *tptr, void *kp, treeT *npp);
static bool DeleteTargetNode(bstADT bst, treeT *tptr);
static bool RemoveRightmost(bstADT bst, treeT *tptr, treeT *npp);
static bool SpliceOut(bstADT bst, treeT *tptr);
static bool IsRed(bstADT bst, treeT t);
static bool HasRedChild(bstADT bst, treeT t);
static void FixLeftRedPair(bstADT bst, treeT *tptr);
static void FixRightRedPair(bstADT bst, treeT *tptr);
static bool FixLeftDeficit(bstADT bst, treeT *tptr);
static bool FixRightDeficit(bstADT bst, treeT *tptr);
static void RotateLeft(bstADT bst, treeT *tptr);
static void RotateRight(bstADT bst, treeT *tptr);
static bool CheckRB(bstADT bst, treeT t, int *blackHeightPtr);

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
 * Implementation notes: InsertBSTNode, InsertRB
 * ---------------------------------------------
 * A new node is colored red, which leaves the number of black
 * nodes on every path unchanged but may put a red node under a
 * red parent.  InsertRB inserts the key into the subtree whose
 * root pointer is stored at tptr and, on the way back from the
 * recursion, looks at each node on the search path as a possible
 * grandparent: if the child through which the insertion passed
 * is red and has a red child of its own, FixLeftRedPair or
 * FixRightRedPair removes the violation.  One of the repairs
 * (the color change) turns the grandparent red, so the same
 * test is repeated at every higher level.  If the root itself
 * ends up red, InsertBSTNode simply paints it black, which adds
 * one black node to every path at once.
 */

void *InsertBSTNode(bstADT bst, void *kp, void *clientData)
{
    treeT np;

    InsertRB(bst, &bst->root, kp, clientData, &np);
    BSTData(bst, bst->root)->color = Black;
    return (np);
}

static void InsertRB(bstADT bst, treeT *tptr, void *kp,
                     void *clientData, treeT *npp)
{
    treeT t;
    bstDataT *dp;
    int sign;

    t = *tptr;
    if (t == NULL) {
        t = NewNode(bst, kp, clientData);
        *tptr = t;
        *npp = t;
        return;
    }
    sign = bst->cmpFn(kp, t);
    if (sign == 0) {
        *npp = t;
        return;
    }
    dp = BSTData(bst, t);
    if (sign < 0) {
        InsertRB(bst, &dp->left, kp, clientData, npp);
        if (HasRedChild(bst, dp->left)) FixLeftRedPair(bst, tptr);
    } else {
        InsertRB(bst, &dp->right, kp, clientData, npp);
        if (HasRedChild(bst, dp->right)) FixRightRedPair(bst, tptr);
    }
}

/*
 * Implementation notes: DeleteBSTNode, DeleteRB
 * ---------------------------------------------
 * The exercise describes only insertion, but a deletion that
 * ignored the colors would destroy the red-black structure, so
 * this implementation rebalances after deletions as well.
 *
 * Removing a red node does no harm.  Removing a black node
 * leaves the paths through that position one black node short.
 * DeleteRB removes the key from the subtree whose root pointer
 * is stored at tptr, stores the address of the removed node
 * (NULL if the key is absent) in *npp and returns TRUE if every
 * path through that subtree now has one black node too few.  In
 * that case the node above calls FixLeftDeficit or
 * FixRightDeficit, which either repairs the damage or passes
 * the deficit one level up.  A deficit that reaches the root
 * needs no repair, because it then affects all paths equally.
 */

void *DeleteBSTNode(bstADT bst, void *kp)
{
    treeT np;

    (void) DeleteRB(bst, &bst->root, kp, &np);
    if (bst->root != NULL) BSTData(bst, bst->root)->color = Black;
    return (np);
}

static bool DeleteRB(bstADT bst, treeT *tptr, void *kp, treeT *npp)
{
    treeT t;
    bstDataT *dp;
    int sign;

    t = *tptr;
    if (t == NULL) {
        *npp = NULL;
        return (FALSE);
    }
    sign = bst->cmpFn(kp, t);
    if (sign == 0) {
        *npp = t;
        return (DeleteTargetNode(bst, tptr));
    }
    dp = BSTData(bst, t);
    if (sign < 0) {
        if (!DeleteRB(bst, &dp->left, kp, npp)) return (FALSE);
        return (FixLeftDeficit(bst, tptr));
    } else {
        if (!DeleteRB(bst, &dp->right, kp, npp)) return (FALSE);
        return (FixRightDeficit(bst, tptr));
    }
}

/*
 * Implementation notes: DeleteTargetNode
 * --------------------------------------
 * This function unlinks the node to which *tptr points and
 * returns TRUE if the subtree is left one black node short.  A
 * node with at most one child is handled by SpliceOut.  A node
 * with two children is replaced by the rightmost node of its
 * left subtree, which RemoveRightmost detaches; the replacement
 * takes the children and the color of the deleted node, so the
 * colors change only where the replacement used to be.
 */

static bool DeleteTargetNode(bstADT bst, treeT *tptr)
{
    treeT target, replacement;
    bstDataT *tdp, *rdp;
    bool deficit;

    target = *tptr;
    tdp = BSTData(bst, target);
    if (tdp->left == NULL || tdp->right == NULL) {
        return (SpliceOut(bst, tptr));
    }
    deficit = RemoveRightmost(bst, &tdp->left, &replacement);
    rdp = BSTData(bst, replacement);
    rdp->left = tdp->left;
    rdp->right = tdp->right;
    rdp->color = tdp->color;
    *tptr = replacement;
    if (!deficit) return (FALSE);
    return (FixLeftDeficit(bst, tptr));
}

/*
 * Function: RemoveRightmost
 * Usage: deficit = RemoveRightmost(bst, tptr, &node);
 * ---------------------------------------------------
 * This function detaches the node with the largest key from the
 * subtree whose root pointer is stored at tptr, stores its
 * address in *npp and returns TRUE if the subtree is left one
 * black node short.
 */

static bool RemoveRightmost(bstADT bst, treeT *tptr, treeT *npp)
{
    bstDataT *dp;

    dp = BSTData(bst, *tptr);
    if (dp->right == NULL) {
        *npp = *tptr;
        return (SpliceOut(bst, tptr));
    }
    if (!RemoveRightmost(bst, &dp->right, npp)) return (FALSE);
    return (FixRightDeficit(bst, tptr));
}

/*
 * Function: SpliceOut
 * Usage: deficit = SpliceOut(bst, tptr);
 * --------------------------------------
 * This function unlinks the node to which *tptr points, which
 * must have at most one child, by putting that child (or NULL)
 * in its place.  If the node was red, no path loses a black
 * node.  If it was black and the child is red, painting the
 * child black makes up for the loss.  Otherwise the paths
 * through this position are one black node short, and the
 * function returns TRUE.
 */

static bool SpliceOut(bstADT bst, treeT *tptr)
{
    treeT child;
    bstDataT *dp;

    dp = BSTData(bst, *tptr);
    child = (dp->left != NULL) ? dp->left : dp->right;
    *tptr = child;
    if (dp->color == Red) return (FALSE);
    if (IsRed(bst, child)) {
        BSTData(bst, child)->color = Black;
        return (FALSE);
    }
    return (TRUE);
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
 * The tree is valid if the root is black and CheckRB finds
 * neither a red node with a red child nor two paths with
 * different numbers of black nodes.
 */

bool BSTBalanceDataIsValid(bstADT bst)
{
    int blackHeight;

    if (IsRed(bst, bst->root)) return (FALSE);
    return (CheckRB(bst, bst->root, &blackHeight));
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
 * other client data.  A new node is always red; if it turns out
 * to be the root, InsertBSTNode makes it black.
 */

static treeT NewNode(bstADT bst, void *kp, void *clientData)
{
    treeT t;
    bstDataT *dp;

    t = GetBlock(bst->totalSize);
    dp = BSTData(bst, t);
    dp->left = dp->right = NULL;
    dp->color = Red;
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

/*
 * Function: IsRed
 * Usage: if (IsRed(bst, t)) . . .
 * -------------------------------
 * This function returns TRUE if t is a red node.  A NULL tree
 * counts as black.
 */

static bool IsRed(bstADT bst, treeT t)
{
    return (t != NULL && BSTData(bst, t)->color == Red);
}

/*
 * Function: HasRedChild
 * Usage: if (HasRedChild(bst, t)) . . .
 * -------------------------------------
 * This function returns TRUE if t is a red node with at least
 * one red child, which is the situation the insertion algorithm
 * has to eliminate.
 */

static bool HasRedChild(bstADT bst, treeT t)
{
    bstDataT *dp;

    if (!IsRed(bst, t)) return (FALSE);
    dp = BSTData(bst, t);
    return (IsRed(bst, dp->left) || IsRed(bst, dp->right));
}

/*
 * Functions: FixLeftRedPair, FixRightRedPair
 * Usage: FixLeftRedPair(bst, tptr);
 *        FixRightRedPair(bst, tptr);
 * ------------------------------------------
 * These functions apply the three balancing operations of Figure
 * 13-14.  The node to which *tptr points (N1 in the figure) is
 * black; its child on the named side (N2) is red and has a red
 * child (N3).  What happens depends on the other child of N1
 * (N4):
 *
 *   - If N4 is red, the colors are changed: N2 and N4 become
 *     black and N1 becomes red.  The number of black nodes on
 *     each path stays the same, but N1 may now be a red child of
 *     a red parent; the caller's caller checks for that.
 *   - If N4 is black or missing and N3 is on the same side of
 *     N2 as N2 is of N1, a single rotation brings N2 to the top.
 *   - If N4 is black or missing and N3 is on the opposite side,
 *     N2 is rotated first so that N3 takes its place, and the
 *     same single rotation then brings N3 to the top.
 *
 * After either rotation the node at the top is painted black
 * and N1, which is now one of its children, red.
 */

static void FixLeftRedPair(bstADT bst, treeT *tptr)
{
    treeT n1;
    bstDataT *dp1;

    n1 = *tptr;
    dp1 = BSTData(bst, n1);
    if (IsRed(bst, dp1->right)) {
        BSTData(bst, dp1->left)->color = Black;
        BSTData(bst, dp1->right)->color = Black;
        dp1->color = Red;
    } else {
        if (!IsRed(bst, BSTData(bst, dp1->left)->left)) {
            RotateLeft(bst, &dp1->left);
        }
        RotateRight(bst, tptr);
        BSTData(bst, *tptr)->color = Black;
        dp1->color = Red;
    }
}

static void FixRightRedPair(bstADT bst, treeT *tptr)
{
    treeT n1;
    bstDataT *dp1;

    n1 = *tptr;
    dp1 = BSTData(bst, n1);
    if (IsRed(bst, dp1->left)) {
        BSTData(bst, dp1->left)->color = Black;
        BSTData(bst, dp1->right)->color = Black;
        dp1->color = Red;
    } else {
        if (!IsRed(bst, BSTData(bst, dp1->right)->right)) {
            RotateRight(bst, &dp1->right);
        }
        RotateLeft(bst, tptr);
        BSTData(bst, *tptr)->color = Black;
        dp1->color = Red;
    }
}

/*
 * Functions: FixLeftDeficit, FixRightDeficit
 * Usage: deficit = FixLeftDeficit(bst, tptr);
 *        deficit = FixRightDeficit(bst, tptr);
 * ------------------------------------------
 * These functions are called after a deletion when the paths
 * through the left (or right) subtree of the node to which *tptr
 * points contain one black node fewer than the paths through its
 * other subtree.  They return TRUE if, after the repair, the
 * whole subtree rooted at *tptr is one black node short, so that
 * the correction must continue at the next level up.
 *
 * Call the node P and its child on the other side S; S exists,
 * because its side has at least one black node more.  For a
 * deficit on the left the cases are:
 *
 *   1. S is red.  P is rotated to the left and the colors of P
 *      and S are exchanged.  P is now red, its new right child
 *      is black, and the deficit is still on the left of P, so
 *      the function calls itself for P; cases 2 to 4 then always
 *      finish the repair.
 *   2. S is black and has no red child.  S is painted red, which
 *      removes a black node from the paths on its side too.  If
 *      P is red, painting it black restores the count for both
 *      sides; if P is black, the whole subtree is short.
 *   3. S is black and only its left child is red.  S is rotated
 *      to the right and exchanges colors with that child, which
 *      leads to case 4.
 *   4. S is black and its right child is red.  P is rotated to
 *      the left; S takes the color of P, and P and the right
 *      child of S become black.  The left side gains the black
 *      node it lacked and the right side keeps its count.
 */

static bool FixLeftDeficit(bstADT bst, treeT *tptr)
{
    treeT p, s;
    bstDataT *pdp, *sdp;

    p = *tptr;
    pdp = BSTData(bst, p);
    s = pdp->right;
    sdp = BSTData(bst, s);
    if (sdp->color == Red) {
        RotateLeft(bst, tptr);
        sdp->color = Black;
        pdp->color = Red;
        (void) FixLeftDeficit(bst, &sdp->left);
        return (FALSE);
    }
    if (!IsRed(bst, sdp->left) && !IsRed(bst, sdp->right)) {
        sdp->color = Red;
        if (pdp->color == Black) return (TRUE);
        pdp->color = Black;
        return (FALSE);
    }
    if (!IsRed(bst, sdp->right)) {
        RotateRight(bst, &pdp->right);
        sdp->color = Red;
        s = pdp->right;
        sdp = BSTData(bst, s);
        sdp->color = Black;
    }
    sdp->color = pdp->color;
    pdp->color = Black;
    BSTData(bst, sdp->right)->color = Black;
    RotateLeft(bst, tptr);
    return (FALSE);
}

static bool FixRightDeficit(bstADT bst, treeT *tptr)
{
    treeT p, s;
    bstDataT *pdp, *sdp;

    p = *tptr;
    pdp = BSTData(bst, p);
    s = pdp->left;
    sdp = BSTData(bst, s);
    if (sdp->color == Red) {
        RotateRight(bst, tptr);
        sdp->color = Black;
        pdp->color = Red;
        (void) FixRightDeficit(bst, &sdp->right);
        return (FALSE);
    }
    if (!IsRed(bst, sdp->left) && !IsRed(bst, sdp->right)) {
        sdp->color = Red;
        if (pdp->color == Black) return (TRUE);
        pdp->color = Black;
        return (FALSE);
    }
    if (!IsRed(bst, sdp->left)) {
        RotateLeft(bst, &pdp->left);
        sdp->color = Red;
        s = pdp->left;
        sdp = BSTData(bst, s);
        sdp->color = Black;
    }
    sdp->color = pdp->color;
    pdp->color = Black;
    BSTData(bst, sdp->left)->color = Black;
    RotateRight(bst, tptr);
    return (FALSE);
}

/*
 * Functions: RotateLeft, RotateRight
 * Usage: RotateLeft(bst, tptr);
 *        RotateRight(bst, tptr);
 * ----------------------------------
 * These functions perform a single rotation around the node to
 * which *tptr points.  In a left rotation the right child moves
 * up to become the root of the subtree, the old root becomes its
 * left child, and the subtree that was between them changes
 * parent; a right rotation is the mirror image.  The colors are
 * not touched.
 */

static void RotateLeft(bstADT bst, treeT *tptr)
{
    treeT parent, child;
    bstDataT *pdp, *cdp;

    parent = *tptr;
    pdp = BSTData(bst, parent);
    child = pdp->right;
    cdp = BSTData(bst, child);
    pdp->right = cdp->left;
    cdp->left = parent;
    *tptr = child;
}

static void RotateRight(bstADT bst, treeT *tptr)
{
    treeT parent, child;
    bstDataT *pdp, *cdp;

    parent = *tptr;
    pdp = BSTData(bst, parent);
    child = pdp->left;
    cdp = BSTData(bst, child);
    pdp->left = cdp->right;
    cdp->right = parent;
    *tptr = child;
}

/*
 * Function: CheckRB
 * Usage: ok = CheckRB(bst, t, &blackHeight);
 * ------------------------------------------
 * This function verifies the subtree t and stores in
 * *blackHeightPtr the number of black nodes on the paths from t
 * down to the bottom of the tree.  It returns FALSE if a red
 * node has a red child or if the two subtrees of some node
 * disagree about the number of black nodes.  The count is taken
 * down to the NULL pointers, which is at least as strict as
 * counting down to the leaves.
 */

static bool CheckRB(bstADT bst, treeT t, int *blackHeightPtr)
{
    bstDataT *dp;
    int leftCount, rightCount;

    if (t == NULL) {
        *blackHeightPtr = 0;
        return (TRUE);
    }
    dp = BSTData(bst, t);
    if (dp->color == Red
          && (IsRed(bst, dp->left) || IsRed(bst, dp->right))) {
        return (FALSE);
    }
    if (!CheckRB(bst, dp->left, &leftCount)) return (FALSE);
    if (!CheckRB(bst, dp->right, &rightCount)) return (FALSE);
    if (leftCount != rightCount) return (FALSE);
    *blackHeightPtr = leftCount + ((dp->color == Black) ? 1 : 0);
    return (TRUE);
}
