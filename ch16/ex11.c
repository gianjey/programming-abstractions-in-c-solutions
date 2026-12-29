/*
 * File: ex11.c
 * ------------
 * Chapter 16, exercise 11.  This program finds a minimum spanning
 * tree of an undirected graph with Kruskal's algorithm.  The work is
 * done by the function
 *
 *     static graphADT MinimumSpanningTree(graphADT graph);
 *
 * which returns a new graph that has the same nodes as the original
 * but only the arcs that belong to the minimum spanning tree.  While
 * it runs, the function reports each edge it considers, in order of
 * increasing cost, marking the ones it leaves out.
 *
 * The graph is read from a file in the format of the extended
 * graphio.h interface of exercise 9 (ex09/graphio.h), in which a
 * connection is written "x <-> y (cost)".  The main program displays
 * the resulting tree in the same format, with its total cost.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "genlib.h"
#include "strlib.h"
#include "simpio.h"
#include "symtab.h"
#include "set.h"
#include "foreach.h"
#include "graph.h"
#include "graphio.h"

/*
 * Type: edgeT
 * -----------
 * An undirected edge of the original graph: the names of its two
 * endpoints, in alphabetical order, and its cost.
 */

typedef struct {
    string name1, name2;
    int cost;
} edgeT;

/* Private function prototypes */

static graphADT MinimumSpanningTree(graphADT graph);
static int CollectEdges(graphADT graph, edgeT **edgesPtr);
static int EdgeCmpFn(const void *p1, const void *p2);
static void AddEdge(nodeADT n1, nodeADT n2, int cost);
static int ArcCost(arcADT arc);
static bool PathExists(nodeADT n1, nodeADT n2);
static bool RecPathExists(nodeADT n1, nodeADT n2);
static graphADT OpenGraph(void);

/* Main program */

int main(void)
{
    graphADT graph, tree;
    arcADT arc;
    int total;

    graph = OpenGraph();
    tree = MinimumSpanningTree(graph);
    printf("\nMinimum spanning tree:\n");
    WriteGraph(stdout, tree);
    total = 0;
    foreach (arc in Arcs(tree)) {
        total += ArcCost(arc);
    }
    printf("Total cost: %d\n", total / 2);
    return (0);
}

/*
 * Function: MinimumSpanningTree
 * Usage: tree = MinimumSpanningTree(graph);
 * -----------------------------------------
 * Returns a new graph whose nodes match those of graph (same names,
 * and a symbol table of the names in the graph data field, as in a
 * graph built by ReadGraph) and whose arcs are those of a minimum
 * spanning tree of graph.  Each edge of the tree is represented, as
 * in the original, by a pair of opposite arcs that carry the cost.
 *
 * The function implements Kruskal's algorithm.  It takes the edges
 * in order of increasing cost.  If the endpoints of an edge are not
 * yet joined by a path in the tree under construction, the edge is
 * added to it; otherwise the edge would close a cycle and is left
 * out.  If the original graph is not connected, the result is a
 * minimum spanning tree of each of its connected components.
 */

static graphADT MinimumSpanningTree(graphADT graph)
{
    graphADT tree;
    symtabADT table;
    nodeADT node, n1, n2;
    edgeT *edges;
    int i, nEdges;

    tree = NewGraph();
    table = NewSymbolTable();
    SetGraphData(tree, table);
    foreach (node in Nodes(graph)) {
        n1 = NewNode(tree);
        SetNodeData(n1, GetNodeData(node));
        Enter(table, GetNodeData(node), n1);
    }
    nEdges = CollectEdges(graph, &edges);
    printf("Process edges in order of cost:\n");
    for (i = 0; i < nEdges; i++) {
        printf("%d: %s -> %s", edges[i].cost, edges[i].name1, edges[i].name2);
        n1 = Lookup(table, edges[i].name1);
        n2 = Lookup(table, edges[i].name2);
        if (PathExists(n1, n2)) {
            printf(" (not needed)");
        } else {
            AddEdge(n1, n2, edges[i].cost);
        }
        printf("\n");
    }
    FreeBlock(edges);
    return (tree);
}

/*
 * Function: CollectEdges
 * Usage: nEdges = CollectEdges(graph, &edges);
 * --------------------------------------------
 * Builds a dynamically allocated array with the undirected edges of
 * the graph, sorted by increasing cost (and alphabetically among
 * edges of equal cost), stores its address in *edgesPtr, and returns
 * the number of edges.  Every arc of the graph is first turned into
 * an edge whose endpoints are in alphabetical order; after sorting,
 * the two arcs that represent the same connection are adjacent and
 * identical, so one of them is removed.  An arc from a node to
 * itself can never be part of a tree and is ignored.
 */

static int CollectEdges(graphADT graph, edgeT **edgesPtr)
{
    edgeT *edges;
    arcADT arc;
    string name1, name2;
    int i, n, nEdges;

    edges = NewArray(NElements(Arcs(graph)) + 1, edgeT);
    n = 0;
    foreach (arc in Arcs(graph)) {
        name1 = GetNodeData(StartOfArc(arc));
        name2 = GetNodeData(EndOfArc(arc));
        if (StringCompare(name1, name2) == 0) continue;
        if (StringCompare(name1, name2) < 0) {
            edges[n].name1 = name1;
            edges[n].name2 = name2;
        } else {
            edges[n].name1 = name2;
            edges[n].name2 = name1;
        }
        edges[n++].cost = ArcCost(arc);
    }
    qsort(edges, n, sizeof (edgeT), EdgeCmpFn);
    nEdges = 0;
    for (i = 0; i < n; i++) {
        if (nEdges == 0 || EdgeCmpFn(&edges[i], &edges[nEdges - 1]) != 0) {
            edges[nEdges++] = edges[i];
        }
    }
    *edgesPtr = edges;
    return (nEdges);
}

/*
 * Function: EdgeCmpFn
 * -------------------
 * Comparison function for edges: by cost, then by the names of the
 * endpoints.
 */

static int EdgeCmpFn(const void *p1, const void *p2)
{
    const edgeT *e1 = p1, *e2 = p2;
    int cmp;

    if (e1->cost != e2->cost) return ((e1->cost < e2->cost) ? -1 : 1);
    cmp = strcmp(e1->name1, e2->name1);
    if (cmp != 0) return (cmp);
    return (strcmp(e1->name2, e2->name2));
}

/*
 * Function: AddEdge
 * Usage: AddEdge(n1, n2, cost);
 * -----------------------------
 * Connects n1 and n2 in both directions with arcs of the given cost.
 */

static void AddEdge(nodeADT n1, nodeADT n2, int cost)
{
    int *cp;

    cp = New(int *);
    *cp = cost;
    SetArcData(NewArc(n1, n2), cp);
    cp = New(int *);
    *cp = cost;
    SetArcData(NewArc(n2, n1), cp);
}

/*
 * Function: ArcCost
 * -----------------
 * Returns the cost stored with an arc, or 1 if the arc has none.
 */

static int ArcCost(arcADT arc)
{
    int *cp;

    cp = GetArcData(arc);
    return ((cp == NULL) ? 1 : *cp);
}

/*
 * Functions: PathExists, RecPathExists
 * Usage: if (PathExists(n1, n2)) . . .
 * ------------------------------------
 * PathExists returns TRUE if there is a path from n1 to n2.  This is
 * the function of exercise 7: it clears the visited flags and calls
 * RecPathExists, which searches depth-first from n1 for n2.
 */

static bool PathExists(nodeADT n1, nodeADT n2)
{
    nodeADT node;

    foreach (node in Nodes(GetGraph(n1))) {
        ClearVisitedFlag(node);
    }
    return (RecPathExists(n1, n2));
}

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
