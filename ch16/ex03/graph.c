/*
 * File: graph.c (expandable adjacency matrix version)
 * ---------------------------------------------------
 * Chapter 16, exercise 3.  This file implements the preliminary
 * graph.h interface with an adjacency matrix that has no fixed
 * limit on the number of nodes.  As the exercise asks, the matrix
 * is a dynamic array whose elements are themselves dynamic arrays:
 * an array of rows, each row an array of Boolean values.
 *
 * The matrix is kept square.  Its side is the number of nodes for
 * which there is room, not the number of nodes that exist, so that
 * most calls to NewNode find a free row and column waiting.  When
 * there is none, the side is doubled: every existing row is extended
 * in place and new rows are added below.  The entries that do not
 * yet correspond to a pair of existing nodes are always FALSE, so a
 * new node starts with no connections without any further work.
 */

#include <stdio.h>
#include "genlib.h"
#include "graph.h"

/*
 * Constant: FirstSide
 * -------------------
 * The side of the matrix of a new graph.  It is kept small so that
 * even modest tests exercise the expansion code.
 */

#define FirstSide 4

/*
 * Type: graphCDT
 * --------------
 * members -- Array of side pointers to the nodes, of which the
 *            first population are in use; the nodes are allocated
 *            one by one, because a nodeADT given to the client must
 *            stay valid when the arrays are replaced
 * linked  -- The matrix: linked[r][c] is TRUE when an arc goes from
 *            the node in position r to the node in position c
 */

struct graphCDT {
    nodeADT *members;
    bool **linked;
    int population, side;
};

/*
 * Type: nodeCDT
 * -------------
 * A node knows its graph and its position, which selects its row
 * and its column of the matrix.
 */

struct nodeCDT {
    graphADT home;
    int position;
};

/* Private function prototypes */

static void Enlarge(graphADT graph, int newSide);
static bool *WidenedRow(bool *row, int oldSide, int newSide);
static bool *Entry(nodeADT n1, nodeADT n2, string caller);

/* Exported entries */

graphADT NewGraph(void)
{
    graphADT graph;

    graph = New(graphADT);
    graph->members = NULL;
    graph->linked = NULL;
    graph->population = graph->side = 0;
    Enlarge(graph, FirstSide);
    return (graph);
}

nodeADT NewNode(graphADT graph)
{
    nodeADT node;

    if (graph->population == graph->side) {
        Enlarge(graph, 2 * graph->side);
    }
    node = New(nodeADT);
    node->home = graph;
    node->position = graph->population;
    graph->members[graph->population] = node;
    graph->population++;
    return (node);
}

void Connect(nodeADT n1, nodeADT n2)
{
    *Entry(n1, n2, "Connect") = TRUE;
}

bool IsConnected(nodeADT n1, nodeADT n2)
{
    return (*Entry(n1, n2, "IsConnected"));
}

/* Private functions */

/*
 * Function: Enlarge
 * Usage: Enlarge(graph, newSide);
 * -------------------------------
 * Gives the graph room for newSide nodes.  The function replaces
 * the array of nodes and the array of rows by longer ones, widens
 * the rows that exist, and creates the missing rows.  It also serves
 * to build the first matrix, when the old side is 0.
 */

static void Enlarge(graphADT graph, int newSide)
{
    nodeADT *members;
    bool **rows;
    int r;

    members = NewArray(newSide, nodeADT);
    rows = NewArray(newSide, bool *);
    for (r = 0; r < graph->population; r++) {
        members[r] = graph->members[r];
    }
    for (r = 0; r < newSide; r++) {
        rows[r] = WidenedRow((r < graph->side) ? graph->linked[r] : NULL,
                             graph->side, newSide);
    }
    if (graph->side > 0) {
        FreeBlock(graph->members);
        FreeBlock(graph->linked);
    }
    graph->members = members;
    graph->linked = rows;
    graph->side = newSide;
}

/*
 * Function: WidenedRow
 * Usage: row = WidenedRow(row, oldSide, newSide);
 * -----------------------------------------------
 * Returns a row of newSide elements that begins with the oldSide
 * elements of the given row and continues with FALSE values.  The
 * old row is freed.  If row is NULL, the result is a new row in
 * which every element is FALSE.
 */

static bool *WidenedRow(bool *row, int oldSide, int newSide)
{
    bool *wider;
    int c;

    wider = NewArray(newSide, bool);
    for (c = 0; c < newSide; c++) {
        wider[c] = (row != NULL && c < oldSide) ? row[c] : FALSE;
    }
    if (row != NULL) FreeBlock(row);
    return (wider);
}

/*
 * Function: Entry
 * Usage: ep = Entry(n1, n2, "FunctionName");
 * ------------------------------------------
 * Returns the address of the matrix element that records whether an
 * arc goes from n1 to n2, after checking on behalf of the calling
 * function that both nodes are in the same graph.
 */

static bool *Entry(nodeADT n1, nodeADT n2, string caller)
{
    if (n1->home != n2->home) {
        Error("%s: the two nodes belong to different graphs", caller);
    }
    return (&n1->home->linked[n1->position][n2->position]);
}
