/*
 * File: graph.h
 * -------------
 * Support module for the Chapter 16 solutions.  This is the complete
 * graph interface of the chapter (the one the book presents as
 * Figure 16-6): a graph is a set of nodes connected by a set of
 * directed arcs, and the functions that give access to its
 * components return sets, so that clients iterate with foreach.
 *
 * Three implementations of this interface exist in this chapter
 * folder: lib/graph.c (layered on the set package),
 * ex13/graph.c (adjacency lists, exercise 13) and ex14/graph.c
 * (adjacency lists plus iterators for graphs and nodes, exercise 14).
 * In all three, the sets returned by the interface are ordered by
 * creation: nodes and arcs come out in the order in which NewNode,
 * NewArc and Connect created them, which makes the output of the
 * client programs reproducible.
 */

#ifndef _graph_h
#define _graph_h

#include "genlib.h"
#include "set.h"

/*
 * Types: graphADT, nodeADT, arcADT
 * --------------------------------
 * The abstract types for graphs, nodes and arcs.
 */

typedef struct graphCDT *graphADT;
typedef struct nodeCDT *nodeADT;
typedef struct arcCDT *arcADT;

/*
 * Functions: NewGraph, FreeGraph
 * Usage: graph = NewGraph();
 *        FreeGraph(graph);
 * ------------------------------
 * NewGraph returns a graph with no nodes.  FreeGraph frees the
 * graph with its nodes and arcs (but not the client data blocks).
 */

graphADT NewGraph(void);
void FreeGraph(graphADT graph);

/*
 * Function: NewNode
 * Usage: node = NewNode(graph);
 * -----------------------------
 * Creates a node and adds it to the graph.
 */

nodeADT NewNode(graphADT graph);

/*
 * Functions: NewArc, Connect
 * Usage: arc = NewArc(n1, n2);
 *        Connect(n1, n2);
 * ----------------------------
 * Both functions create an arc from n1 to n2; NewArc also returns
 * it.  Parallel arcs are allowed.  The nodes must be in one graph.
 */

arcADT NewArc(nodeADT n1, nodeADT n2);
void Connect(nodeADT n1, nodeADT n2);

/*
 * Function: IsConnected
 * Usage: if (IsConnected(n1, n2)) . . .
 * -------------------------------------
 * Returns TRUE if there is an arc from n1 to n2.
 */

bool IsConnected(nodeADT n1, nodeADT n2);

/*
 * Functions: Nodes, ConnectedNodes
 * Usage: foreach (node in Nodes(graph)) . . .
 *        foreach (node in ConnectedNodes(start)) . . .
 * ------------------------------------------------------
 * Nodes returns the set of all nodes of the graph; ConnectedNodes
 * returns the set of nodes at the end of the arcs leaving a node.
 * Clients must not modify the sets.
 */

setADT Nodes(graphADT graph);
setADT ConnectedNodes(nodeADT node);

/*
 * Functions: Arcs, ArcsFrom, ArcsTo
 * Usage: foreach (arc in Arcs(graph)) . . .
 * -----------------------------------------
 * These functions return the set of all arcs of the graph, the set
 * of arcs that start at a node, and the set of arcs that end there.
 */

setADT Arcs(graphADT graph);
setADT ArcsFrom(nodeADT node);
setADT ArcsTo(nodeADT node);

/*
 * Functions: StartOfArc, EndOfArc
 * -------------------------------
 * StartOfArc returns the node an arc leaves; EndOfArc returns the
 * node it leads to.
 */

nodeADT StartOfArc(arcADT arc);
nodeADT EndOfArc(arcADT arc);

/*
 * Function: GetGraph
 * ------------------
 * Returns the graph to which a node belongs.
 */

graphADT GetGraph(nodeADT node);

/*
 * Functions: SetVisitedFlag, ClearVisitedFlag, HasBeenVisited
 * -----------------------------------------------------------
 * These functions manipulate a flag kept in each node, which
 * traversals use to remember the nodes already visited.
 */

void SetVisitedFlag(nodeADT node);
void ClearVisitedFlag(nodeADT node);
bool HasBeenVisited(nodeADT node);

/*
 * Functions: SetGraphData, GetGraphData, SetNodeData, GetNodeData,
 *            SetArcData, GetArcData
 * ----------------------------------------------------------------
 * These functions store and retrieve a client data pointer
 * associated with a graph, a node or an arc.
 */

void SetGraphData(graphADT graph, void *data);
void *GetGraphData(graphADT graph);
void SetNodeData(nodeADT node, void *data);
void *GetNodeData(nodeADT node);
void SetArcData(arcADT arc, void *data);
void *GetArcData(arcADT arc);

#endif
