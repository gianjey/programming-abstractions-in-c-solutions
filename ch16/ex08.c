/*
 * File: ex08.c
 * ------------
 * Chapter 16, exercise 8.  This file implements the function
 * HopCount(n1, n2), which returns the number of arcs on the shortest
 * path from n1 to n2: 0 if the two nodes are the same and -1 if no
 * path exists.  The function uses breadth-first search, which
 * reaches the nodes in order of their distance from the start; the
 * nodes waiting to be examined are kept in a queue.
 *
 * The test program reads a graph and then repeatedly asks for two
 * nodes and displays the hop count from the first to the second.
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

static int HopCount(nodeADT n1, nodeADT n2);
static graphADT OpenGraph(void);
static nodeADT AskForNode(graphADT graph, string prompt);

/* Main program */

int main(void)
{
    graphADT graph;
    nodeADT n1, n2;
    int hops;

    graph = OpenGraph();
    printf("Enter pairs of nodes (blank line to stop).\n");
    while ((n1 = AskForNode(graph, "From: ")) != NULL
           && (n2 = AskForNode(graph, "To: ")) != NULL) {
        hops = HopCount(n1, n2);
        if (hops == -1) {
            printf("There is no path from %s to %s (HopCount = -1).\n",
                   (string) GetNodeData(n1), (string) GetNodeData(n2));
        } else {
            printf("HopCount from %s to %s = %d\n",
                   (string) GetNodeData(n1), (string) GetNodeData(n2), hops);
        }
    }
    return (0);
}

/*
 * Function: HopCount
 * Usage: hops = HopCount(n1, n2);
 * -------------------------------
 * Returns the number of arcs on the shortest path from n1 to n2, or
 * -1 if n2 cannot be reached from n1.  The function is a
 * breadth-first search driven by a queue of nodes waiting to be
 * examined.  A node is marked when it enters the queue, so it enters
 * only once, and the nodes leave the queue in order of distance
 * from n1.  No distance is stored with the nodes: the function just
 * counts how many nodes of the current distance are still in the
 * queue (inLevel) and how many of the next distance have been added
 * behind them (inNextLevel).  When the last node of a level has been
 * examined, the nodes left in the queue are exactly those of the
 * next level, and hops goes up by one.
 */

static int HopCount(nodeADT n1, nodeADT n2)
{
    queueADT waiting;
    nodeADT node, neighbor;
    int hops, inLevel, inNextLevel;
    bool reached;

    if (GetGraph(n1) != GetGraph(n2)) {
        Error("HopCount: the two nodes belong to different graphs");
    }
    foreach (node in Nodes(GetGraph(n1))) {
        ClearVisitedFlag(node);
    }
    waiting = NewQueue();
    SetVisitedFlag(n1);
    Enqueue(waiting, n1);
    hops = 0;
    inLevel = 1;
    inNextLevel = 0;
    reached = FALSE;
    while (!reached && !QueueIsEmpty(waiting)) {
        node = Dequeue(waiting);
        if (node == n2) {
            reached = TRUE;
        } else {
            foreach (neighbor in ConnectedNodes(node)) {
                if (!HasBeenVisited(neighbor)) {
                    SetVisitedFlag(neighbor);
                    Enqueue(waiting, neighbor);
                    inNextLevel++;
                }
            }
            if (--inLevel == 0) {
                hops++;
                inLevel = inNextLevel;
                inNextLevel = 0;
            }
        }
    }
    FreeQueue(waiting);
    return (reached ? hops : -1);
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
