/*
 * File: ex10.c
 * ------------
 * Chapter 13, programming exercise 10.
 *
 * This program is a test program for the bst package that draws
 * the structure of the tree with the graphics library.  It reads
 * string keys from the user, inserts them into a binary search
 * tree and then draws one box for each node.  The lower half of
 * a box is divided into two cells that stand for the pointers to
 * the left and right children: a diagonal stroke marks a NULL
 * pointer, and a line runs from the middle of the cell to the
 * top of the child otherwise.
 *
 * The graphics.h interface has no function for drawing text, so
 * the upper half of each box, where the key belongs, is left
 * empty, as the exercise allows.  To make up for it, the program
 * prints on the console the key of every node together with the
 * position of its box.
 *
 * Nodes are placed in columns according to their position in an
 * inorder walk (the leftmost box holds the smallest key) and in
 * rows according to their depth, so boxes never overlap.  The
 * size of the boxes shrinks as needed to fit the tree into the
 * graphics window.
 *
 * The program uses only the functions exported by bst.h and can
 * be linked with any implementation of that interface.  Linked
 * with the unbalanced ../common/bst.c it shows the tree exactly
 * as the keys build it; linked with one of the balancing
 * versions it shows the effect of the rotations.  With the
 * library in ../cslib the drawing is written to the PostScript
 * file graphics.ps.
 */

#include <stdio.h>
#include "genlib.h"
#include "simpio.h"
#include "strlib.h"
#include "graphics.h"
#include "cmpfn.h"
#include "bst.h"

/*
 * Constants
 * ---------
 * Margin          -- space left free at the edges of the window
 * MaxColumnWidth  -- greatest width of the column given to a node
 * MaxLevelHeight  -- greatest distance between two levels
 * BoxFraction     -- fraction of the column width used by a box
 * BoxAspect       -- height of a box divided by its width
 * All lengths are in inches.
 */

#define Margin 0.5
#define MaxColumnWidth 1.5
#define MaxLevelHeight 1.25
#define BoxFraction 0.8
#define BoxAspect 0.5

/*
 * Type: keyNodeT
 * --------------
 * The client's node contains nothing but the key.
 */

typedef struct {
    string key;
} keyNodeT;

/*
 * Type: layoutT
 * -------------
 * This record collects the dimensions of the drawing: the width
 * of a column, the vertical distance between levels and the
 * size of a box.  The field nextColumn is the index of the
 * column for the next node of the inorder walk.
 */

typedef struct {
    double columnWidth, levelHeight;
    double boxWidth, boxHeight;
    int nextColumn;
} layoutT;

/* Private function prototypes */

static void InitKeyNode(void *np, void *kp, void *clientData);
static void CountNode(void *np, void *clientData);
static int TreeHeight(bstADT bst, void *np);
static void DrawTree(bstADT bst);
static double DrawSubtree(bstADT bst, void *np, int depth, layoutT *lp);
static double LevelTop(int depth, layoutT *lp);
static void DrawNodeBox(double x, double top, layoutT *lp);
static void DrawPointer(double cellX, double top, bool hasChild,
                        double childX, double childTop, layoutT *lp);

/* Main program */

int main(void)
{
    bstADT bst;
    string key;

    printf("This program draws a binary search tree.\n");
    printf("Enter the keys one per line, ending with a blank line.\n");
    bst = NewBST(sizeof (keyNodeT), StringCmpFn, InitKeyNode);
    while (TRUE) {
        printf("Key: ");
        key = GetLine();
        if (key == NULL || StringLength(key) == 0) break;
        (void) InsertBSTNode(bst, &key, NULL);
    }
    if (BSTRoot(bst) == NULL) {
        printf("The tree is empty; nothing to draw.\n");
    } else {
        InitGraphics();
        DrawTree(bst);
    }
    return (0);
}

/*
 * Function: InitKeyNode
 * ---------------------
 * This is the node initialization function passed to NewBST.
 */

static void InitKeyNode(void *np, void *kp, void *clientData)
{
    ((keyNodeT *) np)->key = CopyString(*((string *) kp));
}

/*
 * Function: CountNode
 * -------------------
 * This callback for MapBST adds one to the integer to which
 * clientData points.
 */

static void CountNode(void *np, void *clientData)
{
    (*((int *) clientData))++;
}

/*
 * Function: TreeHeight
 * Usage: h = TreeHeight(bst, BSTRoot(bst));
 * -----------------------------------------
 * This function returns the height of the subtree rooted at np.
 */

static int TreeHeight(bstADT bst, void *np)
{
    int leftHeight, rightHeight;

    if (np == NULL) return (0);
    leftHeight = TreeHeight(bst, BSTLeftChild(bst, np));
    rightHeight = TreeHeight(bst, BSTRightChild(bst, np));
    return (1 + ((leftHeight > rightHeight) ? leftHeight : rightHeight));
}

/*
 * Function: DrawTree
 * Usage: DrawTree(bst);
 * ---------------------
 * This function chooses the dimensions of the drawing from the
 * number of nodes and the height of the tree, and then draws the
 * tree, which must not be empty.
 */

static void DrawTree(bstADT bst)
{
    layoutT layout;
    int nNodes, height;

    nNodes = 0;
    MapBST(CountNode, bst, InOrder, &nNodes);
    height = TreeHeight(bst, BSTRoot(bst));
    layout.columnWidth = (GetWindowWidth() - 2 * Margin) / nNodes;
    if (layout.columnWidth > MaxColumnWidth) {
        layout.columnWidth = MaxColumnWidth;
    }
    layout.boxWidth = BoxFraction * layout.columnWidth;
    layout.boxHeight = BoxAspect * layout.boxWidth;
    layout.levelHeight = MaxLevelHeight;
    if (height > 1) {
        layout.levelHeight = (GetWindowHeight() - 2 * Margin
                                - layout.boxHeight) / (height - 1);
        if (layout.levelHeight > MaxLevelHeight) {
            layout.levelHeight = MaxLevelHeight;
        }
    }
    layout.nextColumn = 0;
    printf("%d nodes, height %d.  Positions of the boxes (the columns\n",
           nNodes, height);
    printf("are numbered from the left, the levels from the top):\n");
    (void) DrawSubtree(bst, BSTRoot(bst), 0, &layout);
    printf("The drawing has been produced by the graphics library.\n");
}

/*
 * Function: DrawSubtree
 * Usage: x = DrawSubtree(bst, np, depth, &layout);
 * ------------------------------------------------
 * This function draws the subtree rooted at the node np, which
 * lies depth levels below the root, and returns the x coordinate
 * of the center of the box for np.  The walk is an inorder one:
 * drawing the left subtree first uses up the columns to the left
 * of the node, the node takes the next column, and the right
 * subtree takes the columns that follow.  Once the positions of
 * both children are known, the function draws the box and the
 * two pointer cells.
 */

static double DrawSubtree(bstADT bst, void *np, int depth, layoutT *lp)
{
    void *left, *right;
    double x, leftX, rightX, top;
    int column;

    left = BSTLeftChild(bst, np);
    right = BSTRightChild(bst, np);
    leftX = rightX = 0;
    if (left != NULL) leftX = DrawSubtree(bst, left, depth + 1, lp);
    column = lp->nextColumn++;
    x = Margin + (column + 0.5) * lp->columnWidth;
    top = LevelTop(depth, lp);
    printf("  %-16s column %2d, level %2d\n", ((keyNodeT *) np)->key,
           column + 1, depth + 1);
    if (right != NULL) rightX = DrawSubtree(bst, right, depth + 1, lp);
    DrawNodeBox(x, top, lp);
    DrawPointer(x - lp->boxWidth / 4, top, left != NULL,
                leftX, LevelTop(depth + 1, lp), lp);
    DrawPointer(x + lp->boxWidth / 4, top, right != NULL,
                rightX, LevelTop(depth + 1, lp), lp);
    return (x);
}

/*
 * Function: LevelTop
 * Usage: y = LevelTop(depth, &layout);
 * ------------------------------------
 * This function returns the y coordinate of the top edge of the
 * boxes at the given depth.
 */

static double LevelTop(int depth, layoutT *lp)
{
    return (GetWindowHeight() - Margin - depth * lp->levelHeight);
}

/*
 * Function: DrawNodeBox
 * Usage: DrawNodeBox(x, top, &layout);
 * ------------------------------------
 * This function draws the outline of a node whose top edge is
 * centered at (x, top): a rectangle, the horizontal line that
 * separates the key from the pointers and the vertical line
 * that separates the two pointer cells.
 */

static void DrawNodeBox(double x, double top, layoutT *lp)
{
    MovePen(x - lp->boxWidth / 2, top);
    DrawLine(lp->boxWidth, 0);
    DrawLine(0, -lp->boxHeight);
    DrawLine(-lp->boxWidth, 0);
    DrawLine(0, lp->boxHeight);
    MovePen(x - lp->boxWidth / 2, top - lp->boxHeight / 2);
    DrawLine(lp->boxWidth, 0);
    MovePen(x, top - lp->boxHeight / 2);
    DrawLine(0, -lp->boxHeight / 2);
}

/*
 * Function: DrawPointer
 * Usage: DrawPointer(cellX, top, hasChild, childX, childTop, &layout);
 * --------------------------------------------------------------------
 * This function fills in one of the two pointer cells of a box
 * whose top edge is at height top.  The cell is centered
 * horizontally at cellX.  If there is no child, the function
 * draws a diagonal across the cell; otherwise it draws a line
 * from the center of the cell to the middle of the top edge of
 * the child's box, which is at (childX, childTop).
 */

static void DrawPointer(double cellX, double top, bool hasChild,
                        double childX, double childTop, layoutT *lp)
{
    double cellY;

    cellY = top - 0.75 * lp->boxHeight;
    if (hasChild) {
        MovePen(cellX, cellY);
        DrawLine(childX - cellX, childTop - cellY);
    } else {
        MovePen(cellX - lp->boxWidth / 4, top - lp->boxHeight);
        DrawLine(lp->boxWidth / 2, lp->boxHeight / 2);
    }
}
