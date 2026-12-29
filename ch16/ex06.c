/*
 * File: ex06.c
 * ------------
 * Chapter 16, exercise 6.  This file implements the two traversal
 * strategies as mapping functions:
 *
 *     void MapDFS(nodeFnT fn, nodeADT start, void *clientData);
 *     void MapBFS(nodeFnT fn, nodeADT start, void *clientData);
 *
 * Each calls fn(node, clientData) once for every node reachable
 * from start, in depth-first or breadth-first order.  The functions
 * keep their own set of visited nodes and never touch the visited
 * flags stored in the nodes, so the callback has no bookkeeping to
 * do and one mapping operation can run inside another.
 *
 * The test program reads a graph and a starting node, lists the
 * nodes in both orders, and then nests the two operations: for each
 * node reached by MapDFS it runs a complete MapBFS from that node to
 * count the nodes reachable from it.
 */

#include <stdio.h>
#include "genlib.h"
#include "strlib.h"
#include "simpio.h"
#include "symtab.h"
#include "set.h"
#include "foreach.h"
#include "graph.h"
#include "graphio.h"
#include "cmpfn.h"
#include "queue.h"

/*
 * Type: nodeFnT
 * -------------
 * The class of callback functions accepted by MapDFS and MapBFS.
 */

typedef void (*nodeFnT)(nodeADT node, void *clientData);

/* Private function prototypes */

static void MapDFS(nodeFnT fn, nodeADT start, void *clientData);
static void MapBFS(nodeFnT fn, nodeADT start, void *clientData);
static void RecMapDFS(nodeFnT fn, nodeADT node, void *clientData,
                      setADT visited);
static void PrintNode(nodeADT node, void *clientData);
static void CountNode(nodeADT node, void *clientData);
static void PrintReachCount(nodeADT node, void *clientData);
static graphADT OpenGraph(void);
static nodeADT AskForNode(graphADT graph, string prompt);

/* Main program */

int main(void)
{
    graphADT graph;
    nodeADT start;
    int position;

    graph = OpenGraph();
    while ((start = AskForNode(graph, "Starting node: ")) != NULL) {
        printf("MapDFS:\n");
        position = 0;
        MapDFS(PrintNode, start, &position);
        printf("MapBFS:\n");
        position = 0;
        MapBFS(PrintNode, start, &position);
        printf("MapBFS nested inside MapDFS:\n");
        MapDFS(PrintReachCount, start, NULL);
    }
    return (0);
}

/*
 * Function: MapDFS
 * Usage: MapDFS(fn, start, clientData);
 * -------------------------------------
 * Calls fn(node, clientData) for every node reachable from start,
 * in depth-first order.  The function is a wrapper that creates the
 * set of visited nodes; RecMapDFS does the recursive work.
 */

static void MapDFS(nodeFnT fn, nodeADT start, void *clientData)
{
    setADT visited;

    visited = NewPtrSet(PtrCmpFn);
    RecMapDFS(fn, start, clientData, visited);
    FreeSet(visited);
}

/*
 * Function: RecMapDFS
 * Usage: RecMapDFS(fn, node, clientData, visited);
 * ------------------------------------------------
 * Processes the node, which must not be in the visited set, and
 * then explores recursively each of the nodes to which it is
 * connected that has not been reached in the meantime.  The node
 * enters the set before fn is called.
 */

static void RecMapDFS(nodeFnT fn, nodeADT node, void *clientData,
                      setADT visited)
{
    nodeADT target;

    AddPtrElement(visited, node);
    fn(node, clientData);
    foreach (target in ConnectedNodes(node)) {
        if (!IsPtrElement(visited, target)) {
            RecMapDFS(fn, target, clientData, visited);
        }
    }
}

/*
 * Function: MapBFS
 * Usage: MapBFS(fn, start, clientData);
 * -------------------------------------
 * Calls fn(node, clientData) for every node reachable from start,
 * in breadth-first order: nodes are processed in order of the
 * number of arcs on the shortest path that leads to them.  The
 * nodes waiting to be processed are kept in a queue; a node enters
 * the visited set when it is put in the queue, so it is never
 * queued twice.
 */

static void MapBFS(nodeFnT fn, nodeADT start, void *clientData)
{
    setADT visited;
    queueADT queue;
    nodeADT node, target;

    visited = NewPtrSet(PtrCmpFn);
    queue = NewQueue();
    AddPtrElement(visited, start);
    Enqueue(queue, start);
    while (!QueueIsEmpty(queue)) {
        node = Dequeue(queue);
        fn(node, clientData);
        foreach (target in ConnectedNodes(node)) {
            if (!IsPtrElement(visited, target)) {
                AddPtrElement(visited, target);
                Enqueue(queue, target);
            }
        }
    }
    FreeQueue(queue);
    FreeSet(visited);
}

/*
 * Function: PrintNode
 * -------------------
 * Callback that displays the name of the node preceded by its
 * position in the traversal; clientData points to the counter.
 */

static void PrintNode(nodeADT node, void *clientData)
{
    int *ip = clientData;

    printf("  %2d. %s\n", ++(*ip), (string) GetNodeData(node));
}

/*
 * Function: CountNode
 * -------------------
 * Callback that adds one to the integer addressed by clientData.
 */

static void CountNode(nodeADT node, void *clientData)
{
    (*((int *) clientData))++;
}

/*
 * Function: PrintReachCount
 * -------------------------
 * Callback that starts a second mapping operation from the node in
 * order to count the nodes that can be reached from it.
 */

static void PrintReachCount(nodeADT node, void *clientData)
{
    int count;

    count = 0;
    MapBFS(CountNode, node, &count);
    printf("  %s reaches %d node%s (itself included)\n",
           (string) GetNodeData(node), count, (count == 1) ? "" : "s");
}

/*
 * Function: OpenGraph
 * Usage: graph = OpenGraph();
 * ---------------------------
 * Asks the user for the name of a graph file in the format of the
 * graphio.h interface, repeating the request until the file can be
 * opened, and returns the graph it describes.
 */

static graphADT OpenGraph(void)
{
    FILE *infile;
    graphADT graph;
    string name;

    while (TRUE) {
        printf("Graph file: ");
        name = GetLine();
        if (name == NULL) Error("No graph file was specified");
        infile = fopen(name, "r");
        if (infile != NULL) break;
        printf("Cannot open the file %s.  Try again.\n", name);
    }
    graph = ReadGraph(infile);
    fclose(infile);
    return (graph);
}

/*
 * Function: AskForNode
 * Usage: node = AskForNode(graph, prompt);
 * ----------------------------------------
 * Displays the prompt and reads the name of a node, repeating the
 * request if no node has that name.  The function returns NULL if
 * the user enters an empty line or the input ends.
 */

static nodeADT AskForNode(graphADT graph, string prompt)
{
    nodeADT node;
    string name;

    while (TRUE) {
        printf("%s", prompt);
        name = GetLine();
        if (name == NULL || StringLength(name) == 0) return (NULL);
        node = Lookup(GetGraphData(graph), name);
        if (node != UNDEFINED) return (node);
        printf("There is no node named %s.\n", name);
    }
}
