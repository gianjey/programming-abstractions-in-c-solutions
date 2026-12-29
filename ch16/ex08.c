/*
 * File: ex08.c
 * ------------
 * Chapter 16, exercise 8.  This file implements the function
 * HopCount(n1, n2), which returns the number of arcs on the shortest
 * path from n1 to n2: 0 if the two nodes are the same and -1 if no
 * path exists.  The function uses breadth-first search, which
 * reaches the nodes in order of their distance from the start.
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
#include "cmpfn.h"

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
 * -1 if n2 cannot be reached from n1.  The search advances one hop
 * at a time: the set frontier contains exactly the nodes that are
 * hops arcs away from n1, and each cycle of the loop replaces it
 * with the set of unvisited nodes one arc further out.  The search
 * ends when n2 turns up in the frontier or the frontier is empty.
 */

static int HopCount(nodeADT n1, nodeADT n2)
{
    setADT frontier, oldFrontier;
    nodeADT node, target;
    int hops;

    if (GetGraph(n1) != GetGraph(n2)) {
        Error("HopCount: Nodes are in different graphs");
    }
    foreach (node in Nodes(GetGraph(n1))) {
        ClearVisitedFlag(node);
    }
    frontier = NewPtrSet(PtrCmpFn);
    AddPtrElement(frontier, n1);
    SetVisitedFlag(n1);
    hops = 0;
    while (!IsPtrElement(frontier, n2) && NElements(frontier) > 0) {
        oldFrontier = frontier;
        frontier = NewPtrSet(PtrCmpFn);
        foreach (node in oldFrontier) {
            foreach (target in ConnectedNodes(node)) {
                if (!HasBeenVisited(target)) {
                    SetVisitedFlag(target);
                    AddPtrElement(frontier, target);
                }
            }
        }
        FreeSet(oldFrontier);
        hops++;
    }
    if (NElements(frontier) == 0) hops = -1;
    FreeSet(frontier);
    return (hops);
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
