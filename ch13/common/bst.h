/*
 * File: bst.h
 * -----------
 * Chapter 13: interface used by exercises 10 to 14.
 *
 * This file is the interface to a general binary search tree
 * package in which the client decides what a node contains.
 * The types and the function prototypes are those of the bst.h
 * interface in Figure 13-9 of the book; the comments are new.
 *
 * Several implementations of this interface appear in this
 * chapter folder:
 *
 *     common/bst.c    no balancing
 *     ex11/bst.c      AVL balancing on insertion
 *     ex12/bst.c      AVL balancing on insertion and deletion
 *     ex13/bst.c      red-black trees
 */

#ifndef _bst_h
#define _bst_h

#include "genlib.h"
#include "cmpfn.h"

/*
 * Type: bstADT
 * ------------
 * A value of this type stands for one binary search tree.  What
 * lies behind it is private to the implementation.
 */

typedef struct bstCDT *bstADT;

/*
 * Type: nodeFnT
 * -------------
 * This is the type of the callback functions applied to a node:
 * np is the address of the node and clientData is a pointer
 * supplied by the client.
 */

typedef void (*nodeFnT)(void *np, void *clientData);

/*
 * Type: nodeInitFnT
 * -----------------
 * This is the type of the function that the package calls to
 * initialize a node it has just allocated: np is the address of
 * the new node, kp the address of the key and clientData the
 * pointer given to InsertBSTNode.
 */

typedef void (*nodeInitFnT)(void *np, void *kp, void *clientData);

/*
 * Function: NewBST
 * Usage: bst = NewBST(sizeof (nodeT), cmpFn, nodeInitFn);
 * -------------------------------------------------------
 * This function creates an empty tree.  The first argument is
 * the size of the client's node.  The second is the function
 * used to order the keys; it is always called as
 *
 *     cmpFn(address of the key being sought, address of a node)
 *
 * so if the key is the first field of the node the standard
 * functions in cmpfn.h can be used directly.  The third is the
 * function that initializes new nodes (see InsertBSTNode).
 */

bstADT NewBST(int size, cmpFnT cmpFn, nodeInitFnT nodeInitFn);

/*
 * Function: FreeBST
 * Usage: FreeBST(bst, freeNodeFn);
 * --------------------------------
 * This function frees the tree.  It calls freeNodeFn(np, NULL)
 * once for every node, after the subtrees of that node have been
 * processed; the callback is expected to free whatever the client
 * stored in the node and then the node itself.  As a convenience
 * that the book's version does not offer, freeNodeFn may be NULL,
 * in which case the package simply frees each node.
 */

void FreeBST(bstADT bst, nodeFnT freeNodeFn);

/*
 * Function: FindBSTNode
 * Usage: np = FindBSTNode(bst, &key);
 * -----------------------------------
 * This function looks for a key in the tree and returns the
 * address of the node that contains it, or NULL if there is no
 * such node.  The second argument is the address of the key,
 * not the key itself, so that keys need not be pointers.
 */

void *FindBSTNode(bstADT bst, void *kp);

/*
 * Function: InsertBSTNode
 * Usage: np = InsertBSTNode(bst, &key, clientData);
 * -------------------------------------------------
 * This function returns the address of the node that contains
 * the key.  If the key is already in the tree, that is the
 * existing node.  Otherwise the function allocates a node,
 * links it into the tree and calls
 *
 *     nodeInitFn(np, kp, clientData);
 *
 * which must store the key in the node and may initialize the
 * other fields as well.
 */

void *InsertBSTNode(bstADT bst, void *kp, void *clientData);

/*
 * Function: DeleteBSTNode
 * Usage: np = DeleteBSTNode(bst, &key);
 * -------------------------------------
 * This function removes from the tree the node with the given
 * key and returns its address, so that the client can free it.
 * If the key is not in the tree, the function returns NULL.
 */

void *DeleteBSTNode(bstADT bst, void *kp);

/*
 * Function: MapBST
 * Usage: MapBST(fn, bst, order, clientData);
 * ------------------------------------------
 * This function calls fn(np, clientData) for every node of the
 * tree.  The order argument selects the traversal: InOrder,
 * PreOrder or PostOrder.
 */

typedef enum { InOrder, PreOrder, PostOrder } traversalOrderT;

void MapBST(nodeFnT fn, bstADT bst, traversalOrderT order,
            void *clientData);

/*
 * Low-level functions: BSTRoot, BSTLeftChild, BSTRightChild
 * Usage: root = BSTRoot(bst);
 *        child = BSTLeftChild(bst, np);
 *        child = BSTRightChild(bst, np);
 * ---------------------------------------------------------
 * These functions expose the shape of the tree: the root node
 * and the two children of a node, each of which is NULL if it
 * does not exist.  They are intended mainly for debugging.
 */

void *BSTRoot(bstADT bst);
void *BSTLeftChild(bstADT bst, void *np);
void *BSTRightChild(bstADT bst, void *np);

#endif
