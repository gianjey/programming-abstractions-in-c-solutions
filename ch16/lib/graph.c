/*
 * File: graph.c
 * -------------
 * Implementation of the graph.h interface for the Chapter 16
 * solutions, written for this repository.  As in the chapter, the
 * package is layered on the set package and aims at simplicity, not
 * speed: the arcs of one node are found by looking at every arc of
 * the graph.  (Exercise 13 replaces it with adjacency lists.)
 *
 * The representation is the following.  Nodes and arcs are numbered
 * in order of creation, and every graph threads its nodes on one
 * chain and its arcs on another, both in that order.  The functions
 * that answer questions about a node walk the chain of arcs.  The
 * graph also keeps two sets, one with all its nodes and one with all
 * its arcs, because that is what Nodes and Arcs must hand to the
 * client.  All the sets given to the client are ordered by number,
 * so their elements appear in order of creation and the output of
 * the client programs is the same on every run.
 */

#include <stdio.h>
#include "genlib.h"
#include "set.h"
#include "graph.h"

/*
 * Type: graphCDT
 * --------------
 * everyNode, everyArc -- The sets returned by Nodes and Arcs
 * oldestNode, newestNode -- Ends of the chain of nodes
 * oldestArc, newestArc -- Ends of the chain of arcs
 * nodeCount, arcCount -- How many of each exist, which is also the
 *                        number given to the next one
 * clientData -- The pointer stored by SetGraphData
 */

struct graphCDT {
    setADT everyNode, everyArc;
    nodeADT oldestNode, newestNode;
    arcADT oldestArc, newestArc;
    int nodeCount, arcCount;
    void *clientData;
};

/*
 * Type: nodeCDT
 * -------------
 * A node knows the graph that owns it, its number, and the node
 * created after it.  The connections are not stored in the node.
 */

struct nodeCDT {
    graphADT owner;
    int number;
    nodeADT laterNode;
    bool marked;
    void *clientData;
};

/*
 * Type: arcCDT
 * ------------
 * An arc leads from the node source to the node target.
 */

struct arcCDT {
    nodeADT source, target;
    int number;
    arcADT laterArc;
    void *clientData;
};

/*
 * Type: arcEndT
 * -------------
 * Names one of the two ends of an arc.
 */

typedef enum { SourceEnd, TargetEnd } arcEndT;

/* Private function prototypes */

static void RequireOneGraph(nodeADT n1, nodeADT n2, string caller);
static setADT ArcsWithEnd(nodeADT node, arcEndT end);
static int CompareNodes(const void *p1, const void *p2);
static int CompareArcs(const void *p1, const void *p2);
static int CompareCreation(int number1, graphADT owner1,
                           int number2, graphADT owner2);

/* Exported entries: graphs */

graphADT NewGraph(void)
{
    graphADT graph;

    graph = New(graphADT);
    graph->everyNode = NewPtrSet(CompareNodes);
    graph->everyArc = NewPtrSet(CompareArcs);
    graph->oldestNode = graph->newestNode = NULL;
    graph->oldestArc = graph->newestArc = NULL;
    graph->nodeCount = graph->arcCount = 0;
    graph->clientData = NULL;
    return (graph);
}

void FreeGraph(graphADT graph)
{
    nodeADT node;
    arcADT arc;

    FreeSet(graph->everyArc);
    FreeSet(graph->everyNode);
    while ((arc = graph->oldestArc) != NULL) {
        graph->oldestArc = arc->laterArc;
        FreeBlock(arc);
    }
    while ((node = graph->oldestNode) != NULL) {
        graph->oldestNode = node->laterNode;
        FreeBlock(node);
    }
    FreeBlock(graph);
}

setADT Nodes(graphADT graph)
{
    return (graph->everyNode);
}

setADT Arcs(graphADT graph)
{
    return (graph->everyArc);
}

void SetGraphData(graphADT graph, void *data)
{
    graph->clientData = data;
}

void *GetGraphData(graphADT graph)
{
    return (graph->clientData);
}

/* Exported entries: nodes */

nodeADT NewNode(graphADT graph)
{
    nodeADT node;

    node = New(nodeADT);
    node->owner = graph;
    node->number = graph->nodeCount++;
    node->laterNode = NULL;
    node->marked = FALSE;
    node->clientData = NULL;
    if (graph->newestNode == NULL) {
        graph->oldestNode = node;
    } else {
        graph->newestNode->laterNode = node;
    }
    graph->newestNode = node;
    AddPtrElement(graph->everyNode, node);
    return (node);
}

graphADT GetGraph(nodeADT node)
{
    return (node->owner);
}

/*
 * Implementation notes: IsConnected, ConnectedNodes
 * -------------------------------------------------
 * Both functions walk the chain of arcs of the graph.  The set
 * built by ConnectedNodes contains a node once even when several
 * parallel arcs lead to it, because a set has no duplicates.
 */

bool IsConnected(nodeADT n1, nodeADT n2)
{
    arcADT arc;

    RequireOneGraph(n1, n2, "IsConnected");
    arc = n1->owner->oldestArc;
    while (arc != NULL && !(arc->source == n1 && arc->target == n2)) {
        arc = arc->laterArc;
    }
    return (arc != NULL);
}

setADT ConnectedNodes(nodeADT node)
{
    setADT neighbors;
    arcADT arc;

    neighbors = NewPtrSet(CompareNodes);
    for (arc = node->owner->oldestArc; arc != NULL; arc = arc->laterArc) {
        if (arc->source == node) AddPtrElement(neighbors, arc->target);
    }
    return (neighbors);
}

setADT ArcsFrom(nodeADT node)
{
    return (ArcsWithEnd(node, SourceEnd));
}

setADT ArcsTo(nodeADT node)
{
    return (ArcsWithEnd(node, TargetEnd));
}

void SetVisitedFlag(nodeADT node)
{
    node->marked = TRUE;
}

void ClearVisitedFlag(nodeADT node)
{
    node->marked = FALSE;
}

bool HasBeenVisited(nodeADT node)
{
    return (node->marked);
}

void SetNodeData(nodeADT node, void *data)
{
    node->clientData = data;
}

void *GetNodeData(nodeADT node)
{
    return (node->clientData);
}

/* Exported entries: arcs */

arcADT NewArc(nodeADT n1, nodeADT n2)
{
    graphADT graph;
    arcADT arc;

    RequireOneGraph(n1, n2, "NewArc");
    graph = n1->owner;
    arc = New(arcADT);
    arc->source = n1;
    arc->target = n2;
    arc->number = graph->arcCount++;
    arc->laterArc = NULL;
    arc->clientData = NULL;
    if (graph->newestArc == NULL) {
        graph->oldestArc = arc;
    } else {
        graph->newestArc->laterArc = arc;
    }
    graph->newestArc = arc;
    AddPtrElement(graph->everyArc, arc);
    return (arc);
}

void Connect(nodeADT n1, nodeADT n2)
{
    (void) NewArc(n1, n2);
}

nodeADT StartOfArc(arcADT arc)
{
    return (arc->source);
}

nodeADT EndOfArc(arcADT arc)
{
    return (arc->target);
}

void SetArcData(arcADT arc, void *data)
{
    arc->clientData = data;
}

void *GetArcData(arcADT arc)
{
    return (arc->clientData);
}

/* Private functions */

/*
 * Function: RequireOneGraph
 * Usage: RequireOneGraph(n1, n2, "FunctionName");
 * -----------------------------------------------
 * Stops the program with an error message if the two nodes do not
 * belong to the same graph.
 */

static void RequireOneGraph(nodeADT n1, nodeADT n2, string caller)
{
    if (n1->owner != n2->owner) {
        Error("%s: the two nodes belong to different graphs", caller);
    }
}

/*
 * Function: ArcsWithEnd
 * Usage: set = ArcsWithEnd(node, end);
 * ------------------------------------
 * Returns a new set with the arcs of the graph that have the node
 * at the given end: the arcs that leave it (SourceEnd) or the arcs
 * that arrive at it (TargetEnd).
 */

static setADT ArcsWithEnd(nodeADT node, arcEndT end)
{
    setADT chosen;
    arcADT arc;
    nodeADT endpoint;

    chosen = NewPtrSet(CompareArcs);
    for (arc = node->owner->oldestArc; arc != NULL; arc = arc->laterArc) {
        endpoint = (end == SourceEnd) ? arc->source : arc->target;
        if (endpoint == node) AddPtrElement(chosen, arc);
    }
    return (chosen);
}

/*
 * Functions: CompareNodes, CompareArcs, CompareCreation
 * -----------------------------------------------------
 * The comparison functions of the sets of nodes and of arcs.  They
 * order the elements by number.  A client may put nodes of several
 * graphs into one set, and those can have equal numbers; the address
 * of the graph then decides, so that two different elements never
 * compare as equal.
 */

static int CompareNodes(const void *p1, const void *p2)
{
    nodeADT first = *((nodeADT *) p1);
    nodeADT second = *((nodeADT *) p2);

    return (CompareCreation(first->number, first->owner,
                            second->number, second->owner));
}

static int CompareArcs(const void *p1, const void *p2)
{
    arcADT first = *((arcADT *) p1);
    arcADT second = *((arcADT *) p2);

    return (CompareCreation(first->number, first->source->owner,
                            second->number, second->source->owner));
}

static int CompareCreation(int number1, graphADT owner1,
                           int number2, graphADT owner2)
{
    if (number1 < number2) return (-1);
    if (number1 > number2) return (+1);
    if ((char *) owner1 < (char *) owner2) return (-1);
    if ((char *) owner1 > (char *) owner2) return (+1);
    return (0);
}
