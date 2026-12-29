/*
 * File: testgraph.c
 * -----------------
 * Chapter 16, exercises 2 and 3.  Test program for an implementation
 * of the preliminary graph.h interface.  The same program is used
 * with the dynamic array implementation of exercise 2 and with the
 * expandable adjacency matrix of exercise 3.  It builds the airline
 * graph of the chapter, displays its adjacency matrix as computed by
 * IsConnected, and then checks a larger graph (200 nodes, far more
 * than the fixed limit of the original matrix implementation) whose
 * connections follow a known rule.
 */

#include <stdio.h>
#include "genlib.h"
#include "graph.h"

/*
 * Constants
 * ---------
 * NCities    -- Number of cities in the airline graph
 * NRoutes    -- Number of routes in the airline graph
 * NBigNodes  -- Number of nodes in the large test graph
 */

#define NCities 10
#define NRoutes 12
#define NBigNodes 200

/* Private data: the cities and the routes of the airline graph */

static string cities[NCities] = {
    "Atlanta", "Boston", "Chicago", "Dallas", "Denver", "Los Angeles",
    "New York", "Portland", "San Francisco", "Seattle"
};

static int routes[NRoutes][2] = {
    {0, 2}, {0, 3}, {0, 6}, {1, 6}, {1, 9}, {2, 4},
    {3, 4}, {3, 5}, {3, 8}, {4, 8}, {7, 8}, {7, 9}
};

/* Private function prototypes */

static void TestAirlineGraph(void);
static void TestBigGraph(void);
static bool ShouldBeConnected(int i, int j);

/* Main program */

int main(void)
{
    TestAirlineGraph();
    TestBigGraph();
    return (0);
}

/*
 * Function: TestAirlineGraph
 * --------------------------
 * Builds the undirected airline graph plus the one-way arc
 * Seattle -> Atlanta, and displays the adjacency matrix.
 */

static void TestAirlineGraph(void)
{
    graphADT graph;
    nodeADT nodes[NCities];
    int i, j, count;

    graph = NewGraph();
    for (i = 0; i < NCities; i++) {
        nodes[i] = NewNode(graph);
    }
    for (i = 0; i < NRoutes; i++) {
        Connect(nodes[routes[i][0]], nodes[routes[i][1]]);
        Connect(nodes[routes[i][1]], nodes[routes[i][0]]);
    }
    Connect(nodes[9], nodes[0]);
    Connect(nodes[9], nodes[0]);
    printf("Adjacency matrix of the airline graph");
    printf(" (with a one-way arc Seattle -> Atlanta):\n");
    count = 0;
    for (i = 0; i < NCities; i++) {
        printf("%-14s", cities[i]);
        for (j = 0; j < NCities; j++) {
            printf(" %c", IsConnected(nodes[i], nodes[j]) ? 'x' : '.');
            if (IsConnected(nodes[i], nodes[j])) count++;
        }
        printf("\n");
    }
    printf("Number of arcs: %d (expected %d)\n", count, 2 * NRoutes + 1);
}

/*
 * Function: TestBigGraph
 * ----------------------
 * Creates NBigNodes nodes, connecting each new node as soon as it
 * exists so that expansion happens while arcs are already present,
 * and then compares IsConnected with the rule for every pair.
 */

static void TestBigGraph(void)
{
    graphADT graph;
    nodeADT nodes[NBigNodes];
    int i, j, errors;

    graph = NewGraph();
    for (i = 0; i < NBigNodes; i++) {
        nodes[i] = NewNode(graph);
        for (j = 0; j <= i; j++) {
            if (ShouldBeConnected(i, j)) Connect(nodes[i], nodes[j]);
            if (i != j && ShouldBeConnected(j, i)) Connect(nodes[j], nodes[i]);
        }
    }
    errors = 0;
    for (i = 0; i < NBigNodes; i++) {
        for (j = 0; j < NBigNodes; j++) {
            if (IsConnected(nodes[i], nodes[j]) != ShouldBeConnected(i, j)) {
                errors++;
            }
        }
    }
    printf("Graph with %d nodes: %d wrong answers from IsConnected\n",
           NBigNodes, errors);
}

/*
 * Function: ShouldBeConnected
 * ---------------------------
 * The rule that defines the arcs of the large test graph: node i
 * has an arc to its successor in a ring, and to node j whenever
 * i + 2 * j is a multiple of 7.
 */

static bool ShouldBeConnected(int i, int j)
{
    return (j == (i + 1) % NBigNodes || (i + 2 * j) % 7 == 0);
}
