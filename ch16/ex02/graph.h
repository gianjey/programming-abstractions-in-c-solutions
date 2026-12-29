/*
 * File: graph.h (preliminary version)
 * -----------------------------------
 * Chapter 16, exercises 2 and 3.  This is the simplified graph
 * interface with which the chapter begins (the one the book presents
 * as Figure 16-2): it can create a graph, add nodes to it, connect
 * two nodes with an arc, and test whether an arc exists.
 */

#ifndef _graph_h
#define _graph_h

#include "genlib.h"

/*
 * Types: graphADT, nodeADT
 * ------------------------
 * The abstract types for graphs and nodes.
 */

typedef struct graphCDT *graphADT;
typedef struct nodeCDT *nodeADT;

/*
 * Function: NewGraph
 * Usage: graph = NewGraph();
 * --------------------------
 * Returns a new graph that contains no nodes.
 */

graphADT NewGraph(void);

/*
 * Function: NewNode
 * Usage: node = NewNode(graph);
 * -----------------------------
 * Creates a new node, adds it to the graph, and returns it.
 */

nodeADT NewNode(graphADT graph);

/*
 * Function: Connect
 * Usage: Connect(n1, n2);
 * -----------------------
 * Adds an arc that goes from n1 to n2.  The nodes must belong to
 * the same graph.  Connecting two nodes twice has no further effect.
 */

void Connect(nodeADT n1, nodeADT n2);

/*
 * Function: IsConnected
 * Usage: if (IsConnected(n1, n2)) . . .
 * -------------------------------------
 * Returns TRUE if the graph has an arc from n1 to n2.
 */

bool IsConnected(nodeADT n1, nodeADT n2);

#endif
