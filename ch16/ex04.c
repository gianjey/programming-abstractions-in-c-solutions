/*
 * File: ex04.c
 * ------------
 * Chapter 16, exercise 4.  Depth-first search without recursion.
 * DepthFirstSearch keeps the nodes still to be explored on an
 * explicit stack: it pushes the starting node and then, until the
 * stack is empty, pops a node, visits it, and pushes its neighbors.
 * A node is pushed once for every arc that leads to it, so the same
 * node can be on the stack several times; the function avoids
 * visiting it twice by testing the visited flag when the node is
 * popped and discarding it if it has already been visited.
 *
 * The program reads a graph, asks for a starting node, and displays
 * the order in which the nodes are visited, together with the order
 * produced by the recursive function for comparison.  Both are
 * depth-first orders.  They differ only because a stack returns the
 * neighbors of a node in the reverse of the order in which they were
 * pushed, so the iterative version explores the last neighbor first.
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
#include "stack.h"

/* Private function prototypes */

static void DepthFirstSearch(nodeADT start);
static void RecursiveDepthFirstSearch(nodeADT start);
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
        printf("Depth-first search with a stack:\n");
        ClearAllVisitedFlags(graph);
        DepthFirstSearch(start);
        printf("Recursive depth-first search:\n");
        ClearAllVisitedFlags(graph);
        RecursiveDepthFirstSearch(start);
    }
    return (0);
}

/*
 * Function: DepthFirstSearch
 * Usage: DepthFirstSearch(start);
 * -------------------------------
 * Visits every node that can be reached from start, in depth-first
 * order, using an explicit stack of unexplored nodes in place of
 * recursion.  The visited flags must be clear on entry, and Visit
 * must set the flag of the node it processes.
 */

static void DepthFirstSearch(nodeADT start)
{
    stackADT stack;
    nodeADT node, target;

    stack = NewStack();
    Push(stack, start);
    while (!StackIsEmpty(stack)) {
        node = Pop(stack);
        if (!HasBeenVisited(node)) {
            Visit(node);
            foreach (target in ConnectedNodes(node)) {
                Push(stack, target);
            }
        }
    }
    FreeStack(stack);
}

/*
 * Function: RecursiveDepthFirstSearch
 * Usage: RecursiveDepthFirstSearch(start);
 * ----------------------------------------
 * A recursive depth-first search, included only so that its output
 * can be compared with that of DepthFirstSearch.  The function must
 * be called on a node that has not been visited: it visits that
 * node and then explores, in turn, each neighbor that is still
 * unvisited when its turn comes.
 */

static void RecursiveDepthFirstSearch(nodeADT start)
{
    nodeADT neighbor;

    Visit(start);
    foreach (neighbor in ConnectedNodes(start)) {
        if (!HasBeenVisited(neighbor)) RecursiveDepthFirstSearch(neighbor);
    }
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
