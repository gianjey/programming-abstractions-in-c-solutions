/*
 * File: bsttest.c
 * ---------------
 * Chapter 13: test program for exercises 11, 12 and 13.
 *
 * This program checks an implementation of the bst.h interface.
 * It can be linked with any of the bst.c files of this chapter.
 * The keys are integers, and a simple array of flags records
 * which keys ought to be in the tree at any time.
 *
 * The program runs four phases:
 *
 *   1. it inserts the keys in increasing order, which is the
 *      worst case for a tree that is not balanced;
 *   2. it deletes every other key and then all the remaining
 *      keys except the largest few;
 *   3. it performs a long random sequence of insertions,
 *      deletions and searches;
 *   4. it deletes two thirds of the remaining keys and frees
 *      the tree with the nodes that are left.
 *
 * After each operation the result is compared with what the
 * flags predict, and at regular intervals the whole tree is
 * verified: the inorder walk must give exactly the expected
 * keys in increasing order, preorder and postorder walks must
 * visit the same number of nodes, and the private balancing data
 * must be consistent (BSTBalanceDataIsValid).  At each of these
 * points the program also measures the height of the tree, so
 * that at the end it can report whether the tree was always
 * balanced in the AVL sense and whether its height always
 * stayed within 2 log2(N + 1), the limit for red-black trees.
 *
 * The random numbers come from rand with a fixed seed, so every
 * run performs the same operations.
 */

#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "genlib.h"
#include "cmpfn.h"
#include "bst.h"
#include "bstcheck.h"

/*
 * Constants
 * ---------
 * NSequential    -- number of keys inserted in increasing order
 * KeyRange       -- random keys lie between 0 and KeyRange - 1
 * NRandomOps     -- number of random operations
 * CheckInterval  -- operations between two complete checks
 */

#define NSequential 5000
#define KeyRange 1000
#define NRandomOps 300000
#define CheckInterval 97

/*
 * Type: testNodeT
 * ---------------
 * This is the client's node.  The key comes first so that the
 * standard function IntCmpFn can compare a key with a node.  The
 * second field is set from the key by the initialization
 * function and is used to detect damaged nodes.
 */

typedef struct {
    int key;
    int check;
} testNodeT;

/*
 * Type: walkStateT
 * ----------------
 * This record is the client data for the mapping functions.  It
 * counts the nodes and remembers the last key, so that the
 * inorder callback can verify the order.
 */

typedef struct {
    int count;
    int lastKey;
    bool ordered;
    bool intact;
    bool expected;
} walkStateT;

/* Private data */

static bool present[NSequential > KeyRange ? NSequential : KeyRange];
static int nPresent = 0;
static int nFreed = 0;
static int nErrors = 0;
static int nChecks = 0;
static int maxHeight = 0;
static bool alwaysAVL = TRUE;
static bool alwaysLogHeight = TRUE;

/* Private function prototypes */

static void InitNode(void *np, void *kp, void *clientData);
static void FreeNode(void *np, void *clientData);
static void InOrderFn(void *np, void *clientData);
static void CountFn(void *np, void *clientData);
static void TestInsert(bstADT bst, int key);
static void TestDelete(bstADT bst, int key);
static void TestFind(bstADT bst, int key);
static void CheckTree(bstADT bst);
static int MeasureHeight(bstADT bst, void *np, bool *balancedPtr);
static void Fail(string msg, int key);
static void Report(bstADT bst, string phase);

/* Main program */

int main(void)
{
    bstADT bst;
    int i, key;

    bst = NewBST(sizeof (testNodeT), IntCmpFn, InitNode);
    CheckTree(bst);
    for (i = 0; i < NSequential; i++) {
        TestInsert(bst, i);
        if (i < 50 || i % CheckInterval == 0) CheckTree(bst);
    }
    CheckTree(bst);
    Report(bst, "After inserting the keys in increasing order");

    for (i = 0; i < NSequential; i += 2) {
        TestDelete(bst, i);
        if (i % CheckInterval == 0) CheckTree(bst);
    }
    for (i = 1; i < NSequential - 10; i += 2) {
        TestDelete(bst, i);
        if (i % CheckInterval == 0) CheckTree(bst);
    }
    CheckTree(bst);
    Report(bst, "After deleting all but the largest keys");

    srand(1);
    for (i = 0; i < NRandomOps; i++) {
        key = rand() % KeyRange;
        switch (rand() % 5) {
          case 0: case 1: TestInsert(bst, key); break;
          case 2: case 3: TestDelete(bst, key); break;
          case 4: TestFind(bst, key); break;
        }
        if (i < 2000 || i % CheckInterval == 0) CheckTree(bst);
    }
    CheckTree(bst);
    Report(bst, "After the random operations");

    for (key = 0; key < NSequential; key++) {
        if (key % 3 == 0) TestDelete(bst, key);
    }
    CheckTree(bst);
    for (key = NSequential - 1; key >= 0; key--) {
        if (key % 3 == 1) TestDelete(bst, key);
        if (key % CheckInterval == 0) CheckTree(bst);
    }
    CheckTree(bst);
    Report(bst, "After deleting two thirds of the keys");
    i = nPresent;
    nFreed = 0;
    FreeBST(bst, FreeNode);
    if (nFreed != i) Fail("FreeBST freed the wrong number of nodes", nFreed);

    printf("\nComplete checks of the tree: %d\n", nChecks);
    printf("Greatest height observed: %d\n", maxHeight);
    printf("Balanced at every node (AVL condition) at every check: %s\n",
           alwaysAVL ? "yes" : "no");
    printf("Height at most 2 log2(N + 1) at every check: %s\n",
           alwaysLogHeight ? "yes" : "no");
    printf("Errors: %d\n", nErrors);
    return ((nErrors == 0) ? 0 : 1);
}

/*
 * Functions: InitNode, FreeNode
 * -----------------------------
 * These are the callbacks that initialize a new node and free a
 * node when the tree is freed.
 */

static void InitNode(void *np, void *kp, void *clientData)
{
    testNodeT *node;

    node = np;
    node->key = *((int *) kp);
    node->check = ~node->key;
}

static void FreeNode(void *np, void *clientData)
{
    nFreed++;
    FreeBlock(np);
}

/*
 * Functions: InOrderFn, CountFn
 * -----------------------------
 * These are the callbacks for MapBST.  InOrderFn verifies that
 * the keys arrive in increasing order, that the node has not
 * been corrupted and that the key is one of those expected;
 * CountFn only counts the nodes.
 */

static void InOrderFn(void *np, void *clientData)
{
    testNodeT *node;
    walkStateT *sp;

    node = np;
    sp = clientData;
    if (sp->count > 0 && node->key <= sp->lastKey) sp->ordered = FALSE;
    if (node->check != ~node->key) sp->intact = FALSE;
    if (!present[node->key]) sp->expected = FALSE;
    sp->lastKey = node->key;
    sp->count++;
}

static void CountFn(void *np, void *clientData)
{
    (*((int *) clientData))++;
}

/*
 * Functions: TestInsert, TestDelete, TestFind
 * Usage: TestInsert(bst, key);
 * -------------------------------------------
 * Each of these functions performs one operation on the tree and
 * checks its result against the array of flags, which the first
 * two functions then update.
 */

static void TestInsert(bstADT bst, int key)
{
    testNodeT *old, *node;

    old = FindBSTNode(bst, &key);
    node = InsertBSTNode(bst, &key, NULL);
    if (node == NULL || node->key != key) {
        Fail("InsertBSTNode returned the wrong node for", key);
    } else if (present[key] && node != old) {
        Fail("InsertBSTNode created a second node for", key);
    } else if (!present[key] && old != NULL) {
        Fail("FindBSTNode found the absent key", key);
    }
    if (!present[key]) {
        present[key] = TRUE;
        nPresent++;
    }
}

static void TestDelete(bstADT bst, int key)
{
    testNodeT *node;

    node = DeleteBSTNode(bst, &key);
    if (present[key]) {
        if (node == NULL || node->key != key) {
            Fail("DeleteBSTNode did not return the node for", key);
        }
        present[key] = FALSE;
        nPresent--;
    } else if (node != NULL) {
        Fail("DeleteBSTNode returned a node for the absent key", key);
    }
    if (node != NULL) FreeBlock(node);
    if (FindBSTNode(bst, &key) != NULL) {
        Fail("Key still in the tree after its deletion:", key);
    }
}

static void TestFind(bstADT bst, int key)
{
    testNodeT *node;

    node = FindBSTNode(bst, &key);
    if (present[key]) {
        if (node == NULL || node->key != key) {
            Fail("FindBSTNode did not find", key);
        }
    } else if (node != NULL) {
        Fail("FindBSTNode found the absent key", key);
    }
}

/*
 * Function: CheckTree
 * Usage: CheckTree(bst);
 * ----------------------
 * This function verifies the whole tree as described at the top
 * of the file and updates the statistics on its height.
 */

static void CheckTree(bstADT bst)
{
    walkStateT state;
    int n, height;
    bool balanced;

    nChecks++;
    state.count = 0;
    state.lastKey = 0;
    state.ordered = state.intact = state.expected = TRUE;
    MapBST(InOrderFn, bst, InOrder, &state);
    if (!state.ordered) Fail("Keys out of order; nodes:", state.count);
    if (!state.intact) Fail("Damaged node; nodes:", state.count);
    if (!state.expected) Fail("Unexpected key; nodes:", state.count);
    if (state.count != nPresent) Fail("Wrong number of nodes:", state.count);
    n = 0;
    MapBST(CountFn, bst, PreOrder, &n);
    if (n != nPresent) Fail("Wrong count in preorder:", n);
    n = 0;
    MapBST(CountFn, bst, PostOrder, &n);
    if (n != nPresent) Fail("Wrong count in postorder:", n);
    if (!BSTBalanceDataIsValid(bst)) {
        Fail("Inconsistent balancing data; nodes:", nPresent);
    }
    balanced = TRUE;
    height = MeasureHeight(bst, BSTRoot(bst), &balanced);
    if (height > maxHeight) maxHeight = height;
    if (!balanced) alwaysAVL = FALSE;
    if (height > 2 * log(nPresent + 1.0) / log(2.0) + 1e-9) {
        alwaysLogHeight = FALSE;
    }
}

/*
 * Function: MeasureHeight
 * Usage: h = MeasureHeight(bst, np, &balanced);
 * ---------------------------------------------
 * This function returns the height of the subtree rooted at np,
 * using only the functions exported by bst.h.  It sets *balancedPtr
 * to FALSE if it meets a node whose subtrees differ in height by
 * more than one.
 */

static int MeasureHeight(bstADT bst, void *np, bool *balancedPtr)
{
    int leftHeight, rightHeight;

    if (np == NULL) return (0);
    leftHeight = MeasureHeight(bst, BSTLeftChild(bst, np), balancedPtr);
    rightHeight = MeasureHeight(bst, BSTRightChild(bst, np), balancedPtr);
    if (leftHeight - rightHeight > 1 || rightHeight - leftHeight > 1) {
        *balancedPtr = FALSE;
    }
    return (1 + ((leftHeight > rightHeight) ? leftHeight : rightHeight));
}

/*
 * Function: Fail
 * Usage: Fail(msg, key);
 * ----------------------
 * This function reports an error.  Only the first few messages
 * are printed, but all the errors are counted.
 */

static void Fail(string msg, int key)
{
    if (nErrors < 20) printf("ERROR: %s %d\n", msg, key);
    nErrors++;
}

/*
 * Function: Report
 * Usage: Report(bst, phase);
 * --------------------------
 * This function prints the size and the height of the tree at
 * the end of a phase of the test.
 */

static void Report(bstADT bst, string phase)
{
    bool balanced;
    int height;

    balanced = TRUE;
    height = MeasureHeight(bst, BSTRoot(bst), &balanced);
    printf("%s: %d nodes, height %d, %s, %d errors so far\n", phase,
           nPresent, height, balanced ? "balanced" : "not balanced",
           nErrors);
}
