/*
 * File: ex05.c
 * ------------
 * Chapter 16, exercise 5.  This program is the one of exercise 4
 * with a single change: the stack that holds the unexplored nodes
 * has been replaced by a queue (Push became Enqueue, Pop became
 * Dequeue).  Because a queue returns the nodes in the order in which
 * they were entered, the nodes are now visited in breadth-first
 * order: first the starting node, then all the nodes one arc away,
 * then those two arcs away, and so on.  The explanation is in the
 * file ex05.md.
 *
 * The program reads a graph, asks for a starting node, and displays
 * the order in which the nodes are visited.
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
#include "queue.h"

/* Private function prototypes */

static void QueueSearch(nodeADT start);
static void Visit(nodeADT node);
static void ClearAllVisitedFlags(graphADT graph);
static graphADT OpenGraph(void);
static nodeADT AskForNode(graphADT graph, string prompt);

/* Main program */

int main(void)
{
    graphADT graph;
    nodeADT start;

    graph = OpenGraph();
    while ((start = AskForNode(graph, "Starting node: ")) != NULL) {
        printf("Search with a queue:\n");
        ClearAllVisitedFlags(graph);
        QueueSearch(start);
    }
    return (0);
}

/*
 * Function: QueueSearch
 * Usage: QueueSearch(start);
 * --------------------------
 * This is the function DepthFirstSearch of exercise 4 with the
 * stack replaced by a queue; nothing else has changed.  It visits
 * every node that can be reached from start in breadth-first order.
 * The visited flags must be clear on entry, and Visit must set the
 * flag of the node it processes.
 */

static void QueueSearch(nodeADT start)
{
    queueADT queue;
    nodeADT node, target;

    queue = NewQueue();
    Enqueue(queue, start);
    while (!QueueIsEmpty(queue)) {
        node = Dequeue(queue);
        if (!HasBeenVisited(node)) {
            Visit(node);
            foreach (target in ConnectedNodes(node)) {
                Enqueue(queue, target);
            }
        }
    }
    FreeQueue(queue);
}

/*
 * Function: Visit
 * Usage: Visit(node);
 * -------------------
 * Displays the name of the node and marks it as visited.
 */

static void Visit(nodeADT node)
{
    printf("  %s\n", (string) GetNodeData(node));
    SetVisitedFlag(node);
}

/*
 * Function: ClearAllVisitedFlags
 * Usage: ClearAllVisitedFlags(graph);
 * -----------------------------------
 * Clears the visited flag of every node in the graph.
 */

static void ClearAllVisitedFlags(graphADT graph)
{
    nodeADT node;

    foreach (node in Nodes(graph)) {
        ClearVisitedFlag(node);
    }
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
