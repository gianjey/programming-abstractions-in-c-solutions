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
 * holds what the package needs to maintain the tree:
 * the pointers to the two children and the balance factor bf,
 * which is the height of the right subtree minus the height of
 * the left subtree and is always -1, 0 or +1 in a balanced tree.
 * The function BSTData converts the address of a node into the
 * address of this record.
 */

typedef struct {
    treeT left, right;
    int bf;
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
static int InsertAVL(bstADT bst, treeT *tptr, void *kp,
                     void *clientData, treeT *npp);
static void FixLeftImbalance(bstADT bst, treeT *tptr);
static void FixRightImbalance(bstADT bst, treeT *tptr);
static void RotateLeft(bstADT bst, treeT *tptr);
static void RotateRight(bstADT bst, treeT *tptr);
static bool CheckAVL(bstADT bst, treeT t, int *heightPtr);
static int DeleteAVL(bstADT bst, treeT *tptr, void *kp, treeT *npp);
static int DeleteTargetNode(bstADT bst, treeT *tptr);
static int RemoveRightmost(bstADT bst, treeT *tptr, treeT *npp);
static int LeftSubtreeShrank(bstADT bst, treeT *tptr);
static int RightSubtreeShrank(bstADT bst, treeT *tptr);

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
 * Implementation notes: InsertBSTNode, InsertAVL
 * ----------------------------------------------
 * InsertAVL inserts the key into the subtree whose root pointer
 * is stored at tptr and stores the address of the node holding
 * the key in *npp.  Its result is the change in the height of
 * that subtree: 1 if the subtree has become one level taller
 * and 0 if its height is the same as before.
 *
 * When the insertion goes into the left subtree and that subtree
 * gets taller, there are three possibilities, depending on the
 * balance factor of the current node.  If the right side was the
 * taller one, the node becomes perfectly balanced and its height
 * does not change.  If the node was balanced, it now leans to
 * the left and is one level taller.  If the left side was
 * already the taller one, the node is out of balance and
 * FixLeftImbalance restores it with a rotation, after which the
 * height is what it was before the insertion.  Insertions on the
 * right are symmetrical.
 */

void *InsertBSTNode(bstADT bst, void *kp, void *clientData)
{
    treeT np;

    (void) InsertAVL(bst, &bst->root, kp, clientData, &np);
    return (np);
}

static int InsertAVL(bstADT bst, treeT *tptr, void *kp,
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
        return (1);
    }
    sign = bst->cmpFn(kp, t);
    if (sign == 0) {
        *npp = t;
        return (0);
    }
    dp = BSTData(bst, t);
    if (sign < 0) {
        if (InsertAVL(bst, &dp->left, kp, clientData, npp) == 0) {
            return (0);
        }
        switch (dp->bf) {
          case +1: dp->bf = 0; return (0);
          case 0:  dp->bf = -1; return (1);
          default: dp->bf = -2; FixLeftImbalance(bst, tptr); return (0);
        }
    } else {
        if (InsertAVL(bst, &dp->right, kp, clientData, npp) == 0) {
            return (0);
        }
        switch (dp->bf) {
          case -1: dp->bf = 0; return (0);
          case 0:  dp->bf = +1; return (1);
          default: dp->bf = +2; FixRightImbalance(bst, tptr); return (0);
        }
    }
}

/*
 * Implementation notes: DeleteBSTNode, DeleteAVL
 * ----------------------------------------------
 * DeleteAVL removes the key from the subtree whose root pointer
 * is stored at tptr and stores the address of the removed node
 * (NULL if the key is absent) in *npp.  Like InsertAVL, it
 * reports the change in height as its result: 1 if the subtree
 * is now one level shorter and 0 if its height is unchanged.
 * Whenever a subtree gets shorter, LeftSubtreeShrank or
 * RightSubtreeShrank repairs the node above it and decides
 * whether the loss of height continues towards the root.
 */

void *DeleteBSTNode(bstADT bst, void *kp)
{
    treeT np;

    (void) DeleteAVL(bst, &bst->root, kp, &np);
    return (np);
}

static int DeleteAVL(bstADT bst, treeT *tptr, void *kp, treeT *npp)
{
    treeT t;
    bstDataT *dp;
    int sign;

    t = *tptr;
    if (t == NULL) {
        *npp = NULL;
        return (0);
    }
    sign = bst->cmpFn(kp, t);
    if (sign == 0) {
        *npp = t;
        return (DeleteTargetNode(bst, tptr));
    }
    dp = BSTData(bst, t);
    if (sign < 0) {
        if (DeleteAVL(bst, &dp->left, kp, npp) == 0) return (0);
        return (LeftSubtreeShrank(bst, tptr));
    } else {
        if (DeleteAVL(bst, &dp->right, kp, npp) == 0) return (0);
        return (RightSubtreeShrank(bst, tptr));
    }
}

/*
 * Implementation notes: DeleteTargetNode
 * --------------------------------------
 * This function unlinks the node to which *tptr points and
 * returns 1 if the subtree that was rooted there is now shorter.
 * A node with at most one child is replaced by that child, which
 * always makes the subtree one level shorter.  A node with two
 * children is replaced by the rightmost node of its left
 * subtree, which RemoveRightmost detaches.  The replacement
 * takes over the children and the balance factor of the deleted
 * node, so the only change in the shape of the tree is the one
 * inside the left subtree; if that subtree became shorter, the
 * situation is the same as after any deletion on the left.
 */

static int DeleteTargetNode(bstADT bst, treeT *tptr)
{
    treeT target, replacement;
    bstDataT *tdp, *rdp;
    int delta;

    target = *tptr;
    tdp = BSTData(bst, target);
    if (tdp->left == NULL) {
        *tptr = tdp->right;
        return (1);
    }
    if (tdp->right == NULL) {
        *tptr = tdp->left;
        return (1);
    }
    delta = RemoveRightmost(bst, &tdp->left, &replacement);
    rdp = BSTData(bst, replacement);
    rdp->left = tdp->left;
    rdp->right = tdp->right;
    rdp->bf = tdp->bf;
    *tptr = replacement;
    if (delta == 0) return (0);
    return (LeftSubtreeShrank(bst, tptr));
}

/*
 * Function: RemoveRightmost
 * Usage: delta = RemoveRightmost(bst, tptr, &node);
 * -------------------------------------------------
 * This function detaches the rightmost node (the one with the
 * largest key) from the subtree whose root pointer is stored at
 * tptr and stores its address in *npp.  That node has no right
 * child, so its left child takes its place.  The balance is
 * restored on the way back up, and the result is 1 if the
 * subtree is now shorter and 0 otherwise.
 */

static int RemoveRightmost(bstADT bst, treeT *tptr, treeT *npp)
{
    treeT t;
    bstDataT *dp;

    t = *tptr;
    dp = BSTData(bst, t);
    if (dp->right == NULL) {
        *npp = t;
        *tptr = dp->left;
        return (1);
    }
    if (RemoveRightmost(bst, &dp->right, npp) == 0) return (0);
    return (RightSubtreeShrank(bst, tptr));
}

/*
 * Functions: LeftSubtreeShrank, RightSubtreeShrank
 * Usage: delta = LeftSubtreeShrank(bst, tptr);
 *        delta = RightSubtreeShrank(bst, tptr);
 * ------------------------------------------------
 * These functions are called when the left (or right) subtree of
 * the node to which *tptr points has become one level shorter.
 * They update the balance factor, rebalance the node if needed
 * and return 1 if the subtree rooted at *tptr is now shorter and
 * 0 if it has kept its height.  For the left side the cases are:
 *
 *   - The node leaned to the left.  It is now balanced, and
 *     because its taller side lost a level it is shorter.
 *   - The node was balanced.  It now leans to the right, but its
 *     height, which the right side determines, is unchanged.
 *   - The node leaned to the right.  It is now out of balance
 *     and must be rotated.  This is where deletion differs from
 *     insertion, because the right child can have any of the
 *     three balance factors.  If the child is balanced, a single
 *     rotation leaves the new root leaning to the left and the
 *     height unchanged, so the repair stops here.  Otherwise the
 *     single or double rotation produces a balanced root and a
 *     subtree that is one level shorter, and the nodes further
 *     up may need to be repaired as well.
 *
 * In the rotation case the two outcomes can be told apart by the
 * balance factor of the new root, which is 0 exactly when the
 * subtree is shorter.
 */

static int LeftSubtreeShrank(bstADT bst, treeT *tptr)
{
    bstDataT *dp;

    dp = BSTData(bst, *tptr);
    switch (dp->bf) {
      case -1: dp->bf = 0; return (1);
      case 0:  dp->bf = +1; return (0);
      default:
        dp->bf = +2;
        FixRightImbalance(bst, tptr);
        return ((BSTData(bst, *tptr)->bf == 0) ? 1 : 0);
    }
}

static int RightSubtreeShrank(bstADT bst, treeT *tptr)
{
    bstDataT *dp;

    dp = BSTData(bst, *tptr);
    switch (dp->bf) {
      case +1: dp->bf = 0; return (1);
      case 0:  dp->bf = -1; return (0);
      default:
        dp->bf = -2;
        FixLeftImbalance(bst, tptr);
        return ((BSTData(bst, *tptr)->bf == 0) ? 1 : 0);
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
 * The tree is valid if every balance factor is -1, 0 or +1 and
 * agrees with the heights of the subtrees, which CheckAVL
 * computes from scratch.
 */

bool BSTBalanceDataIsValid(bstADT bst)
{
    int height;

    return (CheckAVL(bst, bst->root, &height));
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
 * other client data.  The balance factor of
 * the new node is 0.
 */

static treeT NewNode(bstADT bst, void *kp, void *clientData)
{
    treeT t;
    bstDataT *dp;

    t = GetBlock(bst->totalSize);
    dp = BSTData(bst, t);
    dp->left = dp->right = NULL;
    dp->bf = 0;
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
 * Functions: FixLeftImbalance, FixRightImbalance
 * Usage: FixLeftImbalance(bst, tptr);
 *        FixRightImbalance(bst, tptr);
 * ----------------------------------------------
 * These functions are called when the balance factor of the node
 * to which *tptr points has reached -2 (left) or +2 (right).  In
 * the left case, if the left child leans the opposite way, to
 * the right, a double rotation is needed: the child is first
 * rotated to the left so that both nodes lean the same way.  A
 * single right rotation of the node itself then restores the
 * balance.  The rotation functions keep the balance factors up
 * to date, so nothing else needs to be adjusted here.
 */

static void FixLeftImbalance(bstADT bst, treeT *tptr)
{
    bstDataT *dp;

    dp = BSTData(bst, *tptr);
    if (BSTData(bst, dp->left)->bf > 0) {
        RotateLeft(bst, &dp->left);
    }
    RotateRight(bst, tptr);
}

static void FixRightImbalance(bstADT bst, treeT *tptr)
{
    bstDataT *dp;

    dp = BSTData(bst, *tptr);
    if (BSTData(bst, dp->right)->bf < 0) {
        RotateRight(bst, &dp->right);
    }
    RotateLeft(bst, tptr);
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
 * parent; a right rotation is the mirror image.
 *
 * The balance factors of the two nodes are recomputed from their
 * old values.  For a left rotation, write a and b for the old
 * factors of the root and of its right child.  The old root
 * loses the child and the child's right subtree, so its factor
 * becomes a - 1 - max(b, 0).  Calling that value a', the child
 * gains the old root on its left, and its factor becomes
 * b - 1 + min(a', 0).  These formulas hold for any values of a
 * and b, which lets the same functions serve for single and
 * double rotations.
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
    pdp->bf = pdp->bf - 1 - ((cdp->bf > 0) ? cdp->bf : 0);
    cdp->bf = cdp->bf - 1 + ((pdp->bf < 0) ? pdp->bf : 0);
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
    pdp->bf = pdp->bf + 1 - ((cdp->bf < 0) ? cdp->bf : 0);
    cdp->bf = cdp->bf + 1 + ((pdp->bf > 0) ? pdp->bf : 0);
}

/*
 * Function: CheckAVL
 * Usage: ok = CheckAVL(bst, t, &height);
 * --------------------------------------
 * This function verifies the balance factors in the tree t and
 * stores its height in *heightPtr.  It returns FALSE if some
 * factor is outside the range -1 to +1 or differs from the
 * actual difference between the heights of the subtrees.
 */

static bool CheckAVL(bstADT bst, treeT t, int *heightPtr)
{
    bstDataT *dp;
    int leftHeight, rightHeight;

    if (t == NULL) {
        *heightPtr = 0;
        return (TRUE);
    }
    dp = BSTData(bst, t);
    if (!CheckAVL(bst, dp->left, &leftHeight)) return (FALSE);
    if (!CheckAVL(bst, dp->right, &rightHeight)) return (FALSE);
    *heightPtr = 1 + ((leftHeight > rightHeight) ? leftHeight
                                                 : rightHeight);
    if (dp->bf < -1 || dp->bf > +1) return (FALSE);
    return (dp->bf == rightHeight - leftHeight);
}
