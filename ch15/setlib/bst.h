/*
 * File: bst.h
 * -----------
 * This interface exports a general binary search tree facility.
 * It follows the bst.h interface presented in Chapter 13 of the
 * book, which is the layer on which the set package of Chapter
 * 15 is built.  The client decides what a node contains; the
 * only requirement is that the key is the first thing stored in
 * the node, so that a pointer to a node is also a pointer to
 * its key.
 */

#ifndef _bst_h
#define _bst_h

#include "genlib.h"
#include "cmpfn.h"

/*
 * Type: bstADT
 * ------------
 * This is the abstract type of a binary search tree.
 */

typedef struct bstCDT *bstADT;

/*
 * Types: nodeFnT, nodeInitFnT
 * ---------------------------
 * A nodeFnT is a function that is applied to a node; a
 * nodeInitFnT is the function that fills in a node that has
 * just been created for the key stored at address kp.
 */

typedef void (*nodeFnT)(void *np, void *clientData);
typedef void (*nodeInitFnT)(void *np, void *kp, void *clientData);

/*
 * Type: traversalOrderT
 * ---------------------
 * This type lists the orders in which MapBST can visit a tree.
 */

typedef enum { InOrder, PreOrder, PostOrder } traversalOrderT;

/*
 * Function: NewBST
 * Usage: bst = NewBST(sizeof (nodeT), cmpFn, nodeInitFn);
 * -------------------------------------------------------
 * This function creates an empty tree.  The first argument is
 * the size of the client's node, the second is the function
 * that compares two keys and the third is the function called
 * to initialize a new node.
 */

bstADT NewBST(int userSize, cmpFnT cmpFn, nodeInitFnT nodeInitFn);

/*
 * Function: FreeBST
 * Usage: FreeBST(bst, freeNodeFn);
 * --------------------------------
 * This function frees the tree.  It calls freeNodeFn on every
 * node; that function is responsible for freeing the node
 * itself with FreeBlock.  If freeNodeFn is NULL, the nodes are
 * simply freed.
 */

void FreeBST(bstADT bst, nodeFnT freeNodeFn);

/*
 * Function: FindBSTNode
 * Usage: np = FindBSTNode(bst, &key);
 * -----------------------------------
 * This function returns the node whose key matches the one at
 * address kp, or NULL if there is none.
 */

void *FindBSTNode(bstADT bst, void *kp);

/*
 * Function: InsertBSTNode
 * Usage: np = InsertBSTNode(bst, &key, clientData);
 * -------------------------------------------------
 * This function looks for the key.  If it is there, the
 * function returns the existing node.  Otherwise it creates a
 * node, calls the node initialization function on it (passing
 * the client data along) and returns the new node.
 */

void *InsertBSTNode(bstADT bst, void *kp, void *clientData);

/*
 * Function: DeleteBSTNode
 * Usage: np = DeleteBSTNode(bst, &key);
 * -------------------------------------
 * This function unlinks the node with the given key from the
 * tree and returns it, so that the client can free it.  The
 * result is NULL if the key is not in the tree.
 */

void *DeleteBSTNode(bstADT bst, void *kp);

/*
 * Function: MapBST
 * Usage: MapBST(fn, bst, order, clientData);
 * ------------------------------------------
 * This function calls fn(np, clientData) on every node of the
 * tree, in the order given.
 */

void MapBST(nodeFnT fn, bstADT bst, traversalOrderT order,
            void *clientData);

/*
 * Functions: BSTRoot, BSTLeftChild, BSTRightChild
 * Usage: root = BSTRoot(bst);
 *        child = BSTLeftChild(bst, np);
 *        child = BSTRightChild(bst, np);
 * -----------------------------------------------
 * These functions let the client walk the tree by itself.
 */

void *BSTRoot(bstADT bst);
void *BSTLeftChild(bstADT bst, void *np);
void *BSTRightChild(bstADT bst, void *np);

#endif
