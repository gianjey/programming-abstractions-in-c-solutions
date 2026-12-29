/*
 * File: graph.c (adjacency lists with iterators)
 * ----------------------------------------------
 * Chapter 16, exercise 14.  This file implements the graph.h
 * interface (lib/graph.h) and, in addition, turns graphs and nodes
 * into collection types for the polymorphic iterator package of
 * Chapter 15 (lib/iterator.h, lib/itertype.h), following the idea
 * the chapter mentions in its section on iteration and graphs:
 *
 *     foreach (node in graph)          visits every node of the graph
 *     foreach (node in startingNode)   visits every node that can be
 *                                      reached from startingNode by
 *                                      following one arc
 *
 * In both cases the elements delivered by the iterator are nodeADT
 * values, in order of creation.  NewIterator, StepIterator and
 * FreeIterator can of course be called directly as well.
 *
 * Three things are needed to make a type a collection type, and
 * each is done here for both graphCDT and nodeCDT: the concrete
 * structure begins with an iteratorHeaderT; the constructor calls
 * EnableIteration; and a function (NewGraphIterator or
 * NewNodeIterator) fills an iterator with the elements.
 *
 * The rest of the file is the adjacency list implementation of
 * exercise 13 (ex13/graph.c), unchanged: the functions that return
 * sets are still available.
 */

#include <stdio.h>
#include "genlib.h"
#include "set.h"
#include "iterator.h"
#include "itertype.h"
#include "list.h"
#include "graph.h"

/*
 * Type: graphCDT
 * --------------
 * The list nodes contains every node of the graph (most recent
 * first, since ListCons adds at the front).  The two counters
 * supply the serial numbers.  The header, which must come first,
 * makes the graph a collection type.
 */

struct graphCDT {
    iteratorHeaderT header;
    listADT nodes;
    void *data;
    int nextNodeSerial, nextArcSerial;
};

/*
 * Type: nodeCDT
 * -------------
 * The lists arcsFrom and arcsTo contain the arcs that begin and end
 * at this node.  An arc from a node to itself is in both lists.
 * The header, which must come first, makes the node a collection
 * type.
 */

struct nodeCDT {
    iteratorHeaderT header;
    graphADT graph;
    int serial;
    listADT arcsFrom, arcsTo;
    bool visited;
    void *data;
};

/*
 * Type: arcCDT
 * ------------
 * An arc records its endpoints and the client data.
 */

struct arcCDT {
    nodeADT from, to;
    int serial;
    void *data;
};

/* Private function prototypes */

static iteratorADT NewGraphIterator(void *collection);
static iteratorADT NewNodeIterator(void *collection);
static setADT SetFromArcList(listADT list);
static int NodeCmpFn(const void *p1, const void *p2);
static int ArcCmpFn(const void *p1, const void *p2);

/* Exported entries */

graphADT NewGraph(void)
{
    graphADT graph;

    graph = New(graphADT);
    EnableIteration(graph, NewGraphIterator);
    graph->nodes = NULL;
    graph->data = NULL;
    graph->nextNodeSerial = graph->nextArcSerial = 0;
    return (graph);
}

/*
 * Implementation notes: FreeGraph
 * -------------------------------
 * Every arc appears exactly once in the arcsFrom list of some node,
 * so the arcs are freed while walking those lists; the arcsTo lists
 * only need their cells released.
 */

void FreeGraph(graphADT graph)
{
    listADT np, ap;
    nodeADT node;

    for (np = graph->nodes; np != NULL; np = ListTail(np)) {
        node = ListHead(np);
        for (ap = node->arcsFrom; ap != NULL; ap = ListTail(ap)) {
            FreeBlock(ListHead(ap));
        }
        FreeList(node->arcsFrom);
        FreeList(node->arcsTo);
    }
    for (np = graph->nodes; np != NULL; np = ListTail(np)) {
        FreeBlock(ListHead(np));
    }
    FreeList(graph->nodes);
    FreeBlock(graph);
}

nodeADT NewNode(graphADT graph)
{
    nodeADT node;

    node = New(nodeADT);
    EnableIteration(node, NewNodeIterator);
    node->graph = graph;
    node->serial = graph->nextNodeSerial++;
    node->arcsFrom = node->arcsTo = NULL;
    node->visited = FALSE;
    node->data = NULL;
    graph->nodes = ListCons(node, graph->nodes);
    return (node);
}

arcADT NewArc(nodeADT n1, nodeADT n2)
{
    arcADT arc;

    if (n1->graph != n2->graph) {
        Error("NewArc: the two nodes belong to different graphs");
    }
    arc = New(arcADT);
    arc->from = n1;
    arc->to = n2;
    arc->serial = n1->graph->nextArcSerial++;
    arc->data = NULL;
    n1->arcsFrom = ListCons(arc, n1->arcsFrom);
    n2->arcsTo = ListCons(arc, n2->arcsTo);
    return (arc);
}

void Connect(nodeADT n1, nodeADT n2)
{
    (void) NewArc(n1, n2);
}

bool IsConnected(nodeADT n1, nodeADT n2)
{
    listADT ap;
    arcADT arc;

    if (n1->graph != n2->graph) {
        Error("IsConnected: the two nodes belong to different graphs");
    }
    for (ap = n1->arcsFrom; ap != NULL; ap = ListTail(ap)) {
        arc = ListHead(ap);
        if (arc->to == n2) return (TRUE);
    }
    return (FALSE);
}

setADT Nodes(graphADT graph)
{
    setADT result;
    listADT np;

    result = NewPtrSet(NodeCmpFn);
    for (np = graph->nodes; np != NULL; np = ListTail(np)) {
        AddPtrElement(result, ListHead(np));
    }
    return (result);
}

setADT ConnectedNodes(nodeADT node)
{
    setADT result;
    listADT ap;
    arcADT arc;

    result = NewPtrSet(NodeCmpFn);
    for (ap = node->arcsFrom; ap != NULL; ap = ListTail(ap)) {
        arc = ListHead(ap);
        AddPtrElement(result, arc->to);
    }
    return (result);
}

setADT Arcs(graphADT graph)
{
    setADT result;
    listADT np, ap;
    nodeADT node;

    result = NewPtrSet(ArcCmpFn);
    for (np = graph->nodes; np != NULL; np = ListTail(np)) {
        node = ListHead(np);
        for (ap = node->arcsFrom; ap != NULL; ap = ListTail(ap)) {
            AddPtrElement(result, ListHead(ap));
        }
    }
    return (result);
}

setADT ArcsFrom(nodeADT node)
{
    return (SetFromArcList(node->arcsFrom));
}

setADT ArcsTo(nodeADT node)
{
    return (SetFromArcList(node->arcsTo));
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
 * Function: NewGraphIterator
 * Usage: iterator = NewGraphIterator(graph);
 * ------------------------------------------
 * This is the function that NewIterator calls when its argument is
 * a graph.  It returns an iterator over the nodes of the graph.
 * Passing NodeCmpFn to NewIteratorList makes the iterator deliver
 * the nodes in order of creation, whatever their order in the list.
 */

static iteratorADT NewGraphIterator(void *collection)
{
    graphADT graph = collection;
    iteratorADT iterator;
    listADT np;
    nodeADT node;

    iterator = NewIteratorList(sizeof (nodeADT), NodeCmpFn);
    for (np = graph->nodes; np != NULL; np = ListTail(np)) {
        node = ListHead(np);
        AddToIteratorList(iterator, &node);
    }
    return (iterator);
}

/*
 * Function: NewNodeIterator
 * Usage: iterator = NewNodeIterator(node);
 * ----------------------------------------
 * This is the function that NewIterator calls when its argument is
 * a node.  It returns an iterator over the nodes at the end of the
 * arcs that leave the node.  A node reached by several parallel
 * arcs must be delivered only once; the visited flags cannot be
 * used to detect the repetition because they belong to the client,
 * so the function skips an arc if an earlier arc in the list leads
 * to the same node.
 */

static iteratorADT NewNodeIterator(void *collection)
{
    nodeADT node = collection;
    iteratorADT iterator;
    listADT ap, bp;
    nodeADT target;
    bool duplicate;

    iterator = NewIteratorList(sizeof (nodeADT), NodeCmpFn);
    for (ap = node->arcsFrom; ap != NULL; ap = ListTail(ap)) {
        target = ((arcADT) ListHead(ap))->to;
        duplicate = FALSE;
        for (bp = node->arcsFrom; bp != ap; bp = ListTail(bp)) {
            if (((arcADT) ListHead(bp))->to == target) duplicate = TRUE;
        }
        if (!duplicate) AddToIteratorList(iterator, &target);
    }
    return (iterator);
}

/*
 * Function: SetFromArcList
 * Usage: set = SetFromArcList(list);
 * ----------------------------------
 * Returns a new set containing the arcs in the list.
 */

static setADT SetFromArcList(listADT list)
{
    setADT result;

    result = NewPtrSet(ArcCmpFn);
    while (list != NULL) {
        AddPtrElement(result, ListHead(list));
        list = ListTail(list);
    }
    return (result);
}

/*
 * Functions: NodeCmpFn, ArcCmpFn
 * ------------------------------
 * Comparison functions for the sets of nodes and of arcs, which
 * order the elements by serial number.  Nodes of different graphs
 * can meet in a client set, so the graph address breaks ties.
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
