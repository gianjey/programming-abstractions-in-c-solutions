/*
 * File: bstcheck.h
 * ----------------
 * Chapter 13: support file for exercises 11 to 13.
 *
 * This file declares a debugging function that every bst.c in
 * this chapter defines in addition to the entries of bst.h.  It
 * is not part of the book's interface and exists only so that
 * the test program (bsttest.c) can verify the private balancing
 * information stored in the nodes, which a client cannot see.
 */

#ifndef _bstcheck_h
#define _bstcheck_h

#include "genlib.h"
#include "bst.h"

/*
 * Function: BSTBalanceDataIsValid
 * Usage: if (!BSTBalanceDataIsValid(bst)) . . .
 * ---------------------------------------------
 * This function returns TRUE if the balancing information kept
 * by the implementation is consistent with the shape of the
 * tree.  Its meaning depends on the implementation:
 *
 *   - without balancing, there is nothing to check and the
 *     result is always TRUE;
 *   - with the AVL algorithm, the balance factor stored in each
 *     node must be -1, 0 or +1 and must equal the height of the
 *     right subtree minus the height of the left subtree;
 *   - with red-black trees, the three rules that define a
 *     red-black tree must hold.
 */

bool BSTBalanceDataIsValid(bstADT bst);

#endif
