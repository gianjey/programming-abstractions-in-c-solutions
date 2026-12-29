/*
 * File: testiter.c
 * ----------------
 * Chapter 16, exercise 14.  Test program for the iterators on
 * graphs and nodes implemented in ex14/graph.c.  The program reads
 * a graph (in the format of the graphio.h interface of exercise 1)
 * and then
 *
 *   1. lists every node with its neighbors, using the two forms
 *      "foreach (node in graph)" and "foreach (target in node)";
 *   2. repeats the list of the nodes calling NewIterator,
 *      StepIterator and FreeIterator directly;
 *   3. checks that the iterators deliver exactly the elements of the
 *      sets returned by Nodes and ConnectedNodes, in the same order;
 *   4. performs a depth-first traversal from a node chosen by the
 *      user, written with "foreach (node in start)".
 */

#include <stdio.h>
#include "genlib.h"
#include "strlib.h"
#include "simpio.h"
#include "symtab.h"
#include "set.h"
#include "iterator.h"
#include "foreach.h"
#include "graph.h"
#include "graphio.h"

/* Private function prototypes */

static void ListWithForeach(graphADT graph);
static void ListWithIterator(graphADT graph);
static int CompareWithSets(graphADT graph);
static bool SameSequence(void *collection, setADT set);
static void DepthFirstSearch(nodeADT start);
static graphADT OpenGraph(void);
static nodeADT AskForNode(graphADT graph, string prompt);

/* Main program */

int main(void)
{
    graphADT graph;
    nodeADT node, start;

    graph = OpenGraph();
    printf("Nodes and their neighbors (foreach):\n");
    ListWithForeach(graph);
    printf("Nodes (NewIterator/StepIterator):\n");
    ListWithIterator(graph);
    printf("Differences between iterators and sets: %d\n",
           CompareWithSets(graph));
    while ((start = AskForNode(graph, "Starting node: ")) != NULL) {
        foreach (node in graph) {
            ClearVisitedFlag(node);
        }
        printf("Depth-first traversal:\n");
        DepthFirstSearch(start);
    }
    return (0);
}

/*
 * Function: ListWithForeach
 * Usage: ListWithForeach(graph);
 * ------------------------------
 * Displays each node followed by the nodes to which it is
 * connected, iterating over the graph and over each node.
 */

static void ListWithForeach(graphADT graph)
{
    nodeADT node, target;
    bool first;

    foreach (node in graph) {
        printf("  %s:", (string) GetNodeData(node));
        first = TRUE;
        foreach (target in node) {
            printf("%s %s", first ? "" : ",", (string) GetNodeData(target));
            first = FALSE;
        }
        printf("\n");
    }
}

/*
 * Function: ListWithIterator
 * Usage: ListWithIterator(graph);
 * -------------------------------
 * Displays the names of the nodes using an explicit iterator.
 */

static void ListWithIterator(graphADT graph)
{
    iteratorADT iterator;
    nodeADT node;

    iterator = NewIterator(graph);
    while (StepIterator(iterator, &node)) {
        printf("  %s\n", (string) GetNodeData(node));
    }
    FreeIterator(iterator);
}

/*
 * Function: CompareWithSets
 * Usage: differences = CompareWithSets(graph);
 * --------------------------------------------
 * Compares the iterator of the graph with the set Nodes(graph) and
 * the iterator of each node with the set ConnectedNodes(node).  The
 * function returns the number of cases in which they differ.
 */

static int CompareWithSets(graphADT graph)
{
    nodeADT node;
    int differences;

    differences = 0;
    if (!SameSequence(graph, Nodes(graph))) differences++;
    foreach (node in graph) {
        if (!SameSequence(node, ConnectedNodes(node))) differences++;
    }
    return (differences);
}

/*
 * Function: SameSequence
 * Usage: if (SameSequence(collection, set)) . . .
 * -----------------------------------------------
 * Returns TRUE if iterating over the collection (a graph or a node)
 * and over the set yields the same nodes in the same order.
 */

static bool SameSequence(void *collection, setADT set)
{
    iteratorADT it1, it2;
    nodeADT n1, n2;
    bool more1, more2, same;

    it1 = NewIterator(collection);
    it2 = NewIterator(set);
    same = TRUE;
    while (TRUE) {
        more1 = StepIterator(it1, &n1);
        more2 = StepIterator(it2, &n2);
        if (!more1 || !more2) break;
        if (n1 != n2) same = FALSE;
    }
    if (more1 != more2) same = FALSE;
    FreeIterator(it1);
    FreeIterator(it2);
    return (same);
}

/*
 * Function: DepthFirstSearch
 * Usage: DepthFirstSearch(start);
 * -------------------------------
 * Recursive depth-first traversal that displays each node it
 * visits.  The neighbors of a node are obtained by iterating over
 * the node itself.  The starting node must not have been visited;
 * a neighbor is explored only if no earlier part of the traversal
 * has reached it.
 */

static void DepthFirstSearch(nodeADT start)
{
    nodeADT node;

    SetVisitedFlag(start);
    printf("  %s\n", (string) GetNodeData(start));
    foreach (node in start) {
        if (!HasBeenVisited(node)) DepthFirstSearch(node);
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
