/*
 * File: ex07.c
 * ------------
 * Chapter 16, exercise 7.  This file implements the function
 * PathExists(n1, n2), which returns TRUE if the graph contains a
 * path from n1 to n2.  The function traverses the graph depth-first
 * starting at n1 and stops as soon as the traversal reaches n2.
 * Since the traversal begins by visiting n1 itself, PathExists(n, n)
 * is TRUE: the empty path leads from any node to itself.
 *
 * The test program reads a graph and then repeatedly asks for two
 * nodes and reports whether a path leads from the first to the
 * second.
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

/* Private function prototypes */

static bool PathExists(nodeADT n1, nodeADT n2);
static bool RecPathExists(nodeADT n1, nodeADT n2);
static graphADT OpenGraph(void);
static nodeADT AskForNode(graphADT graph, string prompt);

/* Main program */

int main(void)
{
    graphADT graph;
    nodeADT n1, n2;

    graph = OpenGraph();
    printf("Enter pairs of nodes (blank line to stop).\n");
    while ((n1 = AskForNode(graph, "From: ")) != NULL
           && (n2 = AskForNode(graph, "To: ")) != NULL) {
        printf("There is %s path from %s to %s.\n",
               PathExists(n1, n2) ? "a" : "no",
               (string) GetNodeData(n1), (string) GetNodeData(n2));
    }
    return (0);
}

/*
 * Function: PathExists
 * Usage: if (PathExists(n1, n2)) . . .
 * ------------------------------------
 * Returns TRUE if there is a path from n1 to n2, which must be
 * nodes of the same graph.  The function clears the visited flags
 * of the graph and lets RecPathExists perform the search.
 */

static bool PathExists(nodeADT n1, nodeADT n2)
{
    nodeADT node;

    if (GetGraph(n1) != GetGraph(n2)) {
        Error("PathExists: the two nodes belong to different graphs");
    }
    foreach (node in Nodes(GetGraph(n1))) {
        ClearVisitedFlag(node);
    }
    return (RecPathExists(n1, n2));
}

/*
 * Function: RecPathExists
 * Usage: found = RecPathExists(n1, n2);
 * -------------------------------------
 * Depth-first search for n2 starting at n1.  Reaching n2 ends the
 * search with success.  A node that has already been visited leads
 * nowhere new.  Otherwise the function marks n1 and tries, one at a
 * time, the nodes to which n1 is connected.
 */

static bool RecPathExists(nodeADT n1, nodeADT n2)
{
    nodeADT node;
    bool found;

    if (n1 == n2) return (TRUE);
    if (HasBeenVisited(n1)) return (FALSE);
    SetVisitedFlag(n1);
    found = FALSE;
    foreach (node in ConnectedNodes(n1)) {
        if (!found && RecPathExists(node, n2)) found = TRUE;
    }
    return (found);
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
