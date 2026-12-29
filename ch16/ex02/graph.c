/*
 * File: graph.c (dynamic array version)
 * -------------------------------------
 * Chapter 16, exercise 2.  This file implements the preliminary
 * graph.h interface using dynamic arrays for both structures: a
 * graph holds an array of its nodes, and a node holds an array of
 * the nodes to which it is connected.  Each array doubles in size
 * when it becomes full.
 */

#include <stdio.h>
#include "genlib.h"
#include "graph.h"

/*
 * Constants
 * ---------
 * InitialNodeCapacity -- Initial size of the node array of a graph
 * InitialArcCapacity  -- Initial size of the arc array of a node
 */

#define InitialNodeCapacity 8
#define InitialArcCapacity 4

/*
 * Type: graphCDT
 * --------------
 * The array nodes has room for capacity entries, of which the
 * first nNodes are in use.
 */

struct graphCDT {
    nodeADT *nodes;
    int nNodes, capacity;
};

/*
 * Type: nodeCDT
 * -------------
 * The array arcs contains the nArcs nodes that can be reached from
 * this node by following a single arc.
 */

struct nodeCDT {
    graphADT graph;
    nodeADT *arcs;
    int nArcs, capacity;
};

/* Private function prototypes */

static nodeADT *ExpandNodeArray(nodeADT *array, int n, int newCapacity);

/* Exported entries */

graphADT NewGraph(void)
{
    graphADT graph;

    graph = New(graphADT);
    graph->capacity = InitialNodeCapacity;
    graph->nodes = NewArray(graph->capacity, nodeADT);
    graph->nNodes = 0;
    return (graph);
}

nodeADT NewNode(graphADT graph)
{
    nodeADT node;

    node = New(nodeADT);
    node->graph = graph;
    node->capacity = InitialArcCapacity;
    node->arcs = NewArray(node->capacity, nodeADT);
    node->nArcs = 0;
    if (graph->nNodes == graph->capacity) {
        graph->capacity *= 2;
        graph->nodes = ExpandNodeArray(graph->nodes, graph->nNodes,
                                       graph->capacity);
    }
    graph->nodes[graph->nNodes++] = node;
    return (node);
}

void Connect(nodeADT n1, nodeADT n2)
{
    if (n1->graph != n2->graph) {
        Error("Connect: the two nodes belong to different graphs");
    }
    if (IsConnected(n1, n2)) return;
    if (n1->nArcs == n1->capacity) {
        n1->capacity *= 2;
        n1->arcs = ExpandNodeArray(n1->arcs, n1->nArcs, n1->capacity);
    }
    n1->arcs[n1->nArcs++] = n2;
}

bool IsConnected(nodeADT n1, nodeADT n2)
{
    int i;

    if (n1->graph != n2->graph) {
        Error("IsConnected: the two nodes belong to different graphs");
    }
    for (i = 0; i < n1->nArcs; i++) {
        if (n1->arcs[i] == n2) return (TRUE);
    }
    return (FALSE);
}

/* Private functions */

/*
 * Function: ExpandNodeArray
 * Usage: array = ExpandNodeArray(array, n, newCapacity);
 * ------------------------------------------------------
 * Allocates an array of newCapacity node pointers, copies the first
 * n entries of the old array into it, frees the old array, and
 * returns the new one.
 */

static nodeADT *ExpandNodeArray(nodeADT *array, int n, int newCapacity)
{
    nodeADT *newArray;
    int i;

    newArray = NewArray(newCapacity, nodeADT);
    for (i = 0; i < n; i++) {
        newArray[i] = array[i];
    }
    FreeBlock(array);
    return (newArray);
}
