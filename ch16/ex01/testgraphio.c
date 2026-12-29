/*
 * File: testgraphio.c
 * -------------------
 * Chapter 16, exercise 1.  Test program for the graphio.h interface.
 * The program reads a graph from a file named by the user, lists
 * every node with the nodes it is connected to, writes the graph on
 * the screen with WriteGraph, and finally checks that what WriteGraph
 * produces can be read back by ReadGraph into an equivalent graph.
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

static void ListGraph(graphADT graph);
static bool SameGraphs(graphADT g1, graphADT g2);
static int CountArcs(nodeADT n1, nodeADT n2);

/* Main program */

int main(void)
{
    FILE *infile, *tmp;
    graphADT graph, copy;
    string name;

    printf("Graph file: ");
    name = GetLine();
    infile = fopen(name, "r");
    if (infile == NULL) Error("Cannot open %s", name);
    graph = ReadGraph(infile);
    fclose(infile);
    printf("The graph has %d nodes and %d arcs.\n",
           NElements(Nodes(graph)), NElements(Arcs(graph)));
    ListGraph(graph);
    printf("\nOutput of WriteGraph:\n");
    WriteGraph(stdout, graph);
    tmp = tmpfile();
    if (tmp == NULL) Error("Cannot create a temporary file");
    WriteGraph(tmp, graph);
    rewind(tmp);
    copy = ReadGraph(tmp);
    fclose(tmp);
    printf("\nReading back the output of WriteGraph: %s\n",
           (SameGraphs(graph, copy) && SameGraphs(copy, graph))
               ? "same graph" : "DIFFERENT GRAPH");
    return (0);
}

/*
 * Function: ListGraph
 * Usage: ListGraph(graph);
 * ------------------------
 * Displays each node of the graph followed by its neighbors.
 */

static void ListGraph(graphADT graph)
{
    nodeADT node, target;
    bool first;

    foreach (node in Nodes(graph)) {
        printf("%s:", (string) GetNodeData(node));
        first = TRUE;
        foreach (target in ConnectedNodes(node)) {
            printf("%s %s", first ? "" : ",", (string) GetNodeData(target));
            first = FALSE;
        }
        printf("\n");
    }
}

/*
 * Function: SameGraphs
 * Usage: if (SameGraphs(g1, g2)) . . .
 * ------------------------------------
 * Returns TRUE if every node of g1 has a node of the same name in g2
 * and every pair of nodes of g1 is joined by the same number of arcs
 * in g2.  Calling it in both directions tests for equivalence.
 */

static bool SameGraphs(graphADT g1, graphADT g2)
{
    symtabADT table;
    nodeADT n1, n2, m1, m2;

    table = GetGraphData(g2);
    foreach (n1 in Nodes(g1)) {
        m1 = Lookup(table, GetNodeData(n1));
        if (m1 == UNDEFINED) return (FALSE);
        foreach (n2 in Nodes(g1)) {
            m2 = Lookup(table, GetNodeData(n2));
            if (m2 == UNDEFINED) return (FALSE);
            if (CountArcs(n1, n2) != CountArcs(m1, m2)) return (FALSE);
        }
    }
    return (TRUE);
}

/*
 * Function: CountArcs
 * -------------------
 * Returns the number of arcs that go from n1 to n2.
 */

static int CountArcs(nodeADT n1, nodeADT n2)
{
    arcADT arc;
    int count;

    count = 0;
    foreach (arc in ArcsFrom(n1)) {
        if (EndOfArc(arc) == n2) count++;
    }
    return (count);
}
