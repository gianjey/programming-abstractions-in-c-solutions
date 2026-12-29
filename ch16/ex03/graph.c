/*
 * File: graph.c (expandable adjacency matrix version)
 * ---------------------------------------------------
 * Chapter 16, exercise 3.  This file implements the preliminary
 * graph.h interface using an adjacency matrix that has no fixed
 * limit on the number of nodes.  The matrix is a dynamic array of
 * rows, each of which is itself a dynamic array of Boolean values;
 * when a new node does not fit, the capacity is doubled and every
 * row is reallocated.
 */

#include <stdio.h>
#include "genlib.h"
#include "graph.h"

/*
 * Constant: InitialCapacity
 * -------------------------
 * The number of nodes for which a new graph has room.  It is kept
 * small so that even modest tests exercise the expansion code.
 */

#define InitialCapacity 4

/*
 * Type: nodeCDT
 * -------------
 * A node records its graph and the number of its row and column in
 * the adjacency matrix.
 */

struct nodeCDT {
    graphADT graph;
    int index;
};

/*
 * Type: graphCDT
 * --------------
 * The graph has room for capacity nodes, of which nNodes exist.
 * The array nodes holds pointers to separately allocated node
 * records rather than the records themselves, because a nodeADT
 * given to the client must stay valid when the array is expanded.
 * The entry matrix[i][j] is TRUE when there is an arc from node i
 * to node j; the matrix always has capacity rows of capacity
 * elements.
 */

struct graphCDT {
    nodeADT *nodes;
    bool **matrix;
    int nNodes, capacity;
};

/* Private function prototypes */

static void ExpandGraph(graphADT graph);
static bool *NewRow(int size);

/* Exported entries */

graphADT NewGraph(void)
{
    graphADT graph;
    int i;

    graph = New(graphADT);
    graph->capacity = InitialCapacity;
    graph->nodes = NewArray(graph->capacity, nodeADT);
    graph->matrix = NewArray(graph->capacity, bool *);
    for (i = 0; i < graph->capacity; i++) {
        graph->matrix[i] = NewRow(graph->capacity);
    }
    graph->nNodes = 0;
    return (graph);
}

nodeADT NewNode(graphADT graph)
{
    nodeADT node;

    if (graph->nNodes == graph->capacity) ExpandGraph(graph);
    node = New(nodeADT);
    node->graph = graph;
    node->index = graph->nNodes;
    graph->nodes[graph->nNodes++] = node;
    return (node);
}

void Connect(nodeADT n1, nodeADT n2)
{
    if (n1->graph != n2->graph) {
        Error("Connect: Nodes are in different graphs");
    }
    n1->graph->matrix[n1->index][n2->index] = TRUE;
}

bool IsConnected(nodeADT n1, nodeADT n2)
{
    if (n1->graph != n2->graph) {
        Error("IsConnected: Nodes are in different graphs");
    }
    return (n1->graph->matrix[n1->index][n2->index]);
}

/* Private functions */

/*
 * Function: ExpandGraph
 * Usage: ExpandGraph(graph);
 * --------------------------
 * Doubles the capacity of the graph.  The function allocates a
 * larger array of nodes and a larger matrix, copies the existing
 * connections into the upper left corner of the new matrix (the
 * rest of which NewRow has set to FALSE), and frees the old storage.
 */

static void ExpandGraph(graphADT graph)
{
    nodeADT *newNodes;
    bool **newMatrix;
    int i, j, newCapacity;

    newCapacity = 2 * graph->capacity;
    newNodes = NewArray(newCapacity, nodeADT);
    for (i = 0; i < graph->nNodes; i++) {
        newNodes[i] = graph->nodes[i];
    }
    newMatrix = NewArray(newCapacity, bool *);
    for (i = 0; i < newCapacity; i++) {
        newMatrix[i] = NewRow(newCapacity);
    }
    for (i = 0; i < graph->nNodes; i++) {
        for (j = 0; j < graph->nNodes; j++) {
            newMatrix[i][j] = graph->matrix[i][j];
        }
    }
    for (i = 0; i < graph->capacity; i++) {
        FreeBlock(graph->matrix[i]);
    }
    FreeBlock(graph->matrix);
    FreeBlock(graph->nodes);
    graph->nodes = newNodes;
    graph->matrix = newMatrix;
    graph->capacity = newCapacity;
}

/*
 * Function: NewRow
 * Usage: row = NewRow(size);
 * --------------------------
 * Allocates a matrix row of the given size with every element FALSE.
 */

static bool *NewRow(int size)
{
    bool *row;
    int i;

    row = NewArray(size, bool);
    for (i = 0; i < size; i++) {
        row[i] = FALSE;
    }
    return (row);
}
