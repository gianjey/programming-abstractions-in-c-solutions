/*
 * File: testgraph.c
 * -----------------
 * Chapter 16, exercise 13.  Test program for an implementation of
 * the complete graph.h interface.  It does not depend on how the
 * package is implemented, so the same program checks the set-based
 * version (lib/graph.c), the adjacency list version of exercise 13
 * (ex13/graph.c) and the version with iterators of exercise 14
 * (ex14/graph.c).
 *
 * The program builds a small directed graph that includes a pair of
 * parallel arcs, an arc from a node to itself and an isolated node,
 * and compares what every function of the interface returns with
 * the expected answer.  It then builds a larger graph whose arcs
 * follow a simple rule and checks all the connections.  Each check
 * that fails is reported; the last line gives the totals.
 */

#include <stdio.h>
#include "genlib.h"
#include "strlib.h"
#include "set.h"
#include "foreach.h"
#include "graph.h"

/*
 * Constants
 * ---------
 * NSmall -- Number of nodes in the small graph
 * NBig   -- Number of nodes in the large graph
 */

#define NSmall 6
#define NBig 150

/* Private variables: counters for the checks */

static int nChecks = 0;
static int nFailures = 0;

/* Private function prototypes */

static void TestSmallGraph(void);
static void TestBigGraph(void);
static void TestTwoGraphs(void);
static void Check(bool condition, string description);
static string NodeNames(setADT nodes);
static string ArcNames(setADT arcs);
static bool BigRule(int i, int j);

/* Main program */

int main(void)
{
    TestSmallGraph();
    TestBigGraph();
    TestTwoGraphs();
    printf("%d checks, %d failures\n", nChecks, nFailures);
    return (0);
}

/*
 * Function: TestSmallGraph
 * ------------------------
 * The small graph has nodes A to F and these arcs, created in this
 * order: A->B, A->C, B->C, C->A, A->B (parallel), D->D, E->A.
 * Node F is isolated.
 */

static void TestSmallGraph(void)
{
    static string names[NSmall] = { "A", "B", "C", "D", "E", "F" };
    static int ends[7][2] = {
        {0, 1}, {0, 2}, {1, 2}, {2, 0}, {0, 1}, {3, 3}, {4, 0}
    };
    static string arcNames[7] = {
        "A->B#0", "A->C#1", "B->C#2", "C->A#3", "A->B#4", "D->D#5", "E->A#6"
    };
    graphADT graph;
    nodeADT n[NSmall], node;
    arcADT a[7], arc;
    int i, count;

    graph = NewGraph();
    Check(NElements(Nodes(graph)) == 0, "new graph has no nodes");
    Check(NElements(Arcs(graph)) == 0, "new graph has no arcs");
    Check(GetGraphData(graph) == NULL, "new graph has no data");
    for (i = 0; i < NSmall; i++) {
        n[i] = NewNode(graph);
        Check(GetNodeData(n[i]) == NULL, "new node has no data");
        Check(!HasBeenVisited(n[i]), "new node is not visited");
        SetNodeData(n[i], names[i]);
    }
    for (i = 0; i < 7; i++) {
        if (i == 2 || i == 5) {
            Connect(n[ends[i][0]], n[ends[i][1]]);
            a[i] = NULL;
            foreach (arc in ArcsFrom(n[ends[i][0]])) {
                if (GetArcData(arc) == NULL) a[i] = arc;
            }
            Check(a[i] != NULL, "Connect creates an arc");
        } else {
            a[i] = NewArc(n[ends[i][0]], n[ends[i][1]]);
            Check(GetArcData(a[i]) == NULL, "new arc has no data");
        }
        SetArcData(a[i], arcNames[i]);
    }

    Check(StringEqual(NodeNames(Nodes(graph)), "A B C D E F"), "Nodes");
    Check(StringEqual(ArcNames(Arcs(graph)),
                      "A->B#0 A->C#1 B->C#2 C->A#3 A->B#4 D->D#5 E->A#6"),
          "Arcs");
    Check(StringEqual(NodeNames(ConnectedNodes(n[0])), "B C"),
          "ConnectedNodes(A)");
    Check(StringEqual(NodeNames(ConnectedNodes(n[1])), "C"),
          "ConnectedNodes(B)");
    Check(StringEqual(NodeNames(ConnectedNodes(n[3])), "D"),
          "ConnectedNodes(D)");
    Check(StringEqual(NodeNames(ConnectedNodes(n[5])), ""),
          "ConnectedNodes(F)");
    Check(StringEqual(ArcNames(ArcsFrom(n[0])), "A->B#0 A->C#1 A->B#4"),
          "ArcsFrom(A)");
    Check(StringEqual(ArcNames(ArcsFrom(n[2])), "C->A#3"), "ArcsFrom(C)");
    Check(StringEqual(ArcNames(ArcsFrom(n[5])), ""), "ArcsFrom(F)");
    Check(StringEqual(ArcNames(ArcsTo(n[0])), "C->A#3 E->A#6"), "ArcsTo(A)");
    Check(StringEqual(ArcNames(ArcsTo(n[1])), "A->B#0 A->B#4"), "ArcsTo(B)");
    Check(StringEqual(ArcNames(ArcsTo(n[2])), "A->C#1 B->C#2"), "ArcsTo(C)");
    Check(StringEqual(ArcNames(ArcsTo(n[3])), "D->D#5"), "ArcsTo(D)");
    Check(StringEqual(ArcNames(ArcsFrom(n[3])), "D->D#5"), "ArcsFrom(D)");
    Check(StringEqual(ArcNames(ArcsTo(n[4])), ""), "ArcsTo(E)");

    Check(IsConnected(n[0], n[1]), "IsConnected(A, B)");
    Check(!IsConnected(n[1], n[0]), "!IsConnected(B, A)");
    Check(IsConnected(n[2], n[0]), "IsConnected(C, A)");
    Check(IsConnected(n[3], n[3]), "IsConnected(D, D)");
    Check(!IsConnected(n[0], n[0]), "!IsConnected(A, A)");
    Check(!IsConnected(n[5], n[0]), "!IsConnected(F, A)");
    Check(!IsConnected(n[0], n[4]), "!IsConnected(A, E)");

    for (i = 0; i < 7; i++) {
        Check(StartOfArc(a[i]) == n[ends[i][0]], "StartOfArc");
        Check(EndOfArc(a[i]) == n[ends[i][1]], "EndOfArc");
        Check(GetArcData(a[i]) == arcNames[i], "GetArcData");
    }
    for (i = 0; i < NSmall; i++) {
        Check(GetGraph(n[i]) == graph, "GetGraph");
        Check(GetNodeData(n[i]) == names[i], "GetNodeData");
    }
    SetGraphData(graph, names);
    Check(GetGraphData(graph) == names, "GetGraphData");

    SetVisitedFlag(n[1]);
    SetVisitedFlag(n[4]);
    count = 0;
    foreach (node in Nodes(graph)) {
        if (HasBeenVisited(node)) count++;
    }
    Check(count == 2 && HasBeenVisited(n[1]) && HasBeenVisited(n[4]),
          "SetVisitedFlag");
    ClearVisitedFlag(n[1]);
    Check(!HasBeenVisited(n[1]) && HasBeenVisited(n[4]), "ClearVisitedFlag");
    FreeGraph(graph);
}

/*
 * Function: TestBigGraph
 * ----------------------
 * Builds a graph of NBig nodes in which node i has an arc to node j
 * exactly when BigRule(i, j) is TRUE, and checks IsConnected for
 * every pair as well as the sizes of the sets of arcs of each node.
 */

static void TestBigGraph(void)
{
    graphADT graph;
    nodeADT nodes[NBig];
    int i, j, nArcs, outDegree, inDegree;

    graph = NewGraph();
    for (i = 0; i < NBig; i++) {
        nodes[i] = NewNode(graph);
    }
    nArcs = 0;
    for (i = 0; i < NBig; i++) {
        for (j = 0; j < NBig; j++) {
            if (BigRule(i, j)) {
                Connect(nodes[i], nodes[j]);
                nArcs++;
            }
        }
    }
    Check(NElements(Nodes(graph)) == NBig, "big graph: number of nodes");
    Check(NElements(Arcs(graph)) == nArcs, "big graph: number of arcs");
    for (i = 0; i < NBig; i++) {
        outDegree = inDegree = 0;
        for (j = 0; j < NBig; j++) {
            Check(IsConnected(nodes[i], nodes[j]) == BigRule(i, j),
                  "big graph: IsConnected");
            if (BigRule(i, j)) outDegree++;
            if (BigRule(j, i)) inDegree++;
        }
        Check(NElements(ArcsFrom(nodes[i])) == outDegree,
              "big graph: ArcsFrom");
        Check(NElements(ArcsTo(nodes[i])) == inDegree, "big graph: ArcsTo");
        Check(NElements(ConnectedNodes(nodes[i])) == outDegree,
              "big graph: ConnectedNodes");
    }
    FreeGraph(graph);
}

/*
 * Function: TestTwoGraphs
 * -----------------------
 * Checks that two graphs are independent of each other.
 */

static void TestTwoGraphs(void)
{
    graphADT g1, g2;
    nodeADT a, b, c;

    g1 = NewGraph();
    g2 = NewGraph();
    a = NewNode(g1);
    b = NewNode(g1);
    c = NewNode(g2);
    Connect(a, b);
    Check(GetGraph(a) == g1 && GetGraph(c) == g2, "two graphs: GetGraph");
    Check(NElements(Nodes(g1)) == 2 && NElements(Nodes(g2)) == 1,
          "two graphs: Nodes");
    Check(NElements(Arcs(g1)) == 1 && NElements(Arcs(g2)) == 0,
          "two graphs: Arcs");
    FreeGraph(g1);
    FreeGraph(g2);
}

/*
 * Function: Check
 * Usage: Check(condition, description);
 * -------------------------------------
 * Counts one check and reports it if the condition is FALSE.
 */

static void Check(bool condition, string description)
{
    nChecks++;
    if (!condition) {
        nFailures++;
        printf("FAILED: %s\n", description);
    }
}

/*
 * Functions: NodeNames, ArcNames
 * ------------------------------
 * These functions return a string with the data strings of the
 * elements of a set of nodes or of arcs, separated by spaces, in
 * the order of iteration.
 */

static string NodeNames(setADT nodes)
{
    nodeADT node;
    string result;

    result = "";
    foreach (node in nodes) {
        if (StringLength(result) > 0) result = Concat(result, " ");
        result = Concat(result, GetNodeData(node));
    }
    return (result);
}

static string ArcNames(setADT arcs)
{
    arcADT arc;
    string result;

    result = "";
    foreach (arc in arcs) {
        if (StringLength(result) > 0) result = Concat(result, " ");
        result = Concat(result, GetArcData(arc));
    }
    return (result);
}

/*
 * Function: BigRule
 * -----------------
 * The rule that defines the arcs of the large graph.
 */

static bool BigRule(int i, int j)
{
    return (j == (i + 1) % NBig || (3 * i + j) % 11 == 0);
}
