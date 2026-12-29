/*
 * File: graph.c
 * -------------
 * Implementation of the graph.h interface layered on the set
 * package, following the design the chapter describes: a graph is a
 * set of nodes and a set of arcs.  The package is simple rather than
 * fast: every question about the arcs of one node is answered by
 * scanning all the arcs of the graph.  (Exercise 13 replaces it with
 * adjacency lists.)
 *
 * One detail differs from the chapter: each node and each arc
 * carries a serial number, and the sets are ordered by that number
 * instead of by address.  The elements of every set returned to the
 * client therefore appear in order of creation.
 */

#include <stdio.h>
#include "genlib.h"
#include "set.h"
#include "foreach.h"
#include "graph.h"

/*
 * Type: graphCDT
 * --------------
 * The two sets, the client data, and the counters that supply the
 * serial numbers.
 */

struct graphCDT {
    setADT nodes, arcs;
    void *data;
    int nextNodeSerial, nextArcSerial;
};

/*
 * Type: nodeCDT
 * -------------
 * A node knows its graph and holds the visited flag and the client
 * data.  The connections are not stored here.
 */

struct nodeCDT {
    graphADT graph;
    int serial;
    bool visited;
    void *data;
};

/*
 * Type: arcCDT
 * ------------
 * An arc records its two endpoints and the client data.
 */

struct arcCDT {
    nodeADT from, to;
    int serial;
    void *data;
};

/* Private function prototypes */

static int NodeCmpFn(const void *p1, const void *p2);
static int ArcCmpFn(const void *p1, const void *p2);

/* Exported entries */

graphADT NewGraph(void)
{
    graphADT graph;

    graph = New(graphADT);
    graph->nodes = NewPtrSet(NodeCmpFn);
    graph->arcs = NewPtrSet(ArcCmpFn);
    graph->data = NULL;
    graph->nextNodeSerial = graph->nextArcSerial = 0;
    return (graph);
}

void FreeGraph(graphADT graph)
{
    nodeADT node;
    arcADT arc;

    foreach (arc in graph->arcs) FreeBlock(arc);
    foreach (node in graph->nodes) FreeBlock(node);
    FreeSet(graph->arcs);
    FreeSet(graph->nodes);
    FreeBlock(graph);
}

nodeADT NewNode(graphADT graph)
{
    nodeADT node;

    node = New(nodeADT);
    node->graph = graph;
    node->serial = graph->nextNodeSerial++;
    node->visited = FALSE;
    node->data = NULL;
    AddPtrElement(graph->nodes, node);
    return (node);
}

arcADT NewArc(nodeADT n1, nodeADT n2)
{
    arcADT arc;

    if (n1->graph != n2->graph) {
        Error("NewArc: Nodes are in different graphs");
    }
    arc = New(arcADT);
    arc->from = n1;
    arc->to = n2;
    arc->serial = n1->graph->nextArcSerial++;
    arc->data = NULL;
    AddPtrElement(n1->graph->arcs, arc);
    return (arc);
}

void Connect(nodeADT n1, nodeADT n2)
{
    (void) NewArc(n1, n2);
}

bool IsConnected(nodeADT n1, nodeADT n2)
{
    arcADT arc;
    bool result;

    if (n1->graph != n2->graph) {
        Error("IsConnected: Nodes are in different graphs");
    }
    result = FALSE;
    foreach (arc in n1->graph->arcs) {
        if (arc->from == n1 && arc->to == n2) result = TRUE;
    }
    return (result);
}

setADT Nodes(graphADT graph)
{
    return (graph->nodes);
}

setADT ConnectedNodes(nodeADT node)
{
    setADT result;
    arcADT arc;

    result = NewPtrSet(NodeCmpFn);
    foreach (arc in node->graph->arcs) {
        if (arc->from == node) AddPtrElement(result, arc->to);
    }
    return (result);
}

setADT Arcs(graphADT graph)
{
    return (graph->arcs);
}

setADT ArcsFrom(nodeADT node)
{
    setADT result;
    arcADT arc;

    result = NewPtrSet(ArcCmpFn);
    foreach (arc in node->graph->arcs) {
        if (arc->from == node) AddPtrElement(result, arc);
    }
    return (result);
}

setADT ArcsTo(nodeADT node)
{
    setADT result;
    arcADT arc;

    result = NewPtrSet(ArcCmpFn);
    foreach (arc in node->graph->arcs) {
        if (arc->to == node) AddPtrElement(result, arc);
    }
    return (result);
}

nodeADT StartOfArc(arcADT arc)
{
    return (arc->from);
}

nodeADT EndOfArc(arcADT arc)
{
    return (arc->to);
}

graphADT GetGraph(nodeADT node)
{
    return (node->graph);
}

void SetVisitedFlag(nodeADT node)
{
    node->visited = TRUE;
}

void ClearVisitedFlag(nodeADT node)
{
    node->visited = FALSE;
}

bool HasBeenVisited(nodeADT node)
{
    return (node->visited);
}

void SetGraphData(graphADT graph, void *data)
{
    graph->data = data;
}

void *GetGraphData(graphADT graph)
{
    return (graph->data);
}

void SetNodeData(nodeADT node, void *data)
{
    node->data = data;
}

void *GetNodeData(nodeADT node)
{
    return (node->data);
}

void SetArcData(arcADT arc, void *data)
{
    arc->data = data;
}

void *GetArcData(arcADT arc)
{
    return (arc->data);
}

/* Private functions */

/*
 * Functions: NodeCmpFn, ArcCmpFn
 * ------------------------------
 * Comparison functions for the sets of nodes and of arcs.  Nodes of
 * different graphs can meet in a client set, so the graph address
 * breaks ties between equal serial numbers.
 */

static int NodeCmpFn(const void *p1, const void *p2)
{
    nodeADT n1, n2;

    n1 = *((nodeADT *) p1);
    n2 = *((nodeADT *) p2);
    if (n1->serial != n2->serial) return ((n1->serial < n2->serial) ? -1 : 1);
    return (((char *) n1->graph > (char *) n2->graph)
            - ((char *) n1->graph < (char *) n2->graph));
}

static int ArcCmpFn(const void *p1, const void *p2)
{
    arcADT a1, a2;

    a1 = *((arcADT *) p1);
    a2 = *((arcADT *) p2);
    if (a1->serial != a2->serial) return ((a1->serial < a2->serial) ? -1 : 1);
    return (((char *) a1->from->graph > (char *) a2->from->graph)
            - ((char *) a1->from->graph < (char *) a2->from->graph));
}
