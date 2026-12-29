/*
 * File: ex15.c
 * ------------
 * Chapter 16, exercise 15.  This program simulates the distributed
 * routing algorithm of the early ARPANET on a network described by
 * a graph.  Every node (an IMP) keeps a routing array with one entry
 * for each node of the network: the number of hops needed to reach
 * that node, as far as the IMP knows.  At start-up an IMP knows only
 * that it is 0 hops away from itself.  The IMPs then repeatedly send
 * their arrays to their neighbors.  An IMP that receives an array
 * goes through its known entries and replaces its own entry for the
 * same destination with the incoming value plus one, unless its own
 * entry is already known and no larger.
 *
 * The simulation proceeds in rounds.  In each round every IMP sends
 * the array it had at the beginning of the round to each of the
 * nodes to which it is connected.  The program displays all the
 * routing arrays after every round, one row per IMP, with a question
 * mark for an unknown entry, and stops when a round changes nothing.
 * The user can then restart one of the nodes, which makes it forget
 * everything but its own entry, and watch it learn the routes again.
 *
 * The network is read from a file in the format of the graphio.h
 * interface of exercise 1; the file arpanet.txt contains the
 * ten-node network shown in the book.  The links are expected to
 * work in both directions (lines of the form "x <-> y"): with a
 * one-way arc x -> y, node y would learn a route to x that it
 * cannot actually use.
 */

#include <stdio.h>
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
 * Constant: Unknown
 * -----------------
 * The value of a routing array entry for a destination to which no
 * route is known yet.
 */

#define Unknown (-1)

/*
 * Type: impT
 * ----------
 * The state of one IMP: its node in the graph, its position in the
 * routing arrays, its own routing array, and the copy of that array
 * that it transmits during the current round.
 */

typedef struct {
    nodeADT node;
    int index;
    int *hops;
    int *message;
} impT;

/*
 * Type: networkT
 * --------------
 * The whole network: the IMPs in alphabetical order, their number,
 * and a symbol table that maps the name of a node to its impT.
 */

typedef struct {
    impT *imps;
    int nImps;
    symtabADT table;
} networkT;

/* Private function prototypes */

static networkT *NewNetwork(graphADT graph);
static void StartUp(networkT *network, impT *imp);
static int RunUntilStable(networkT *network);
static bool RunRound(networkT *network);
static bool ReceiveRoutingArray(impT *imp, int message[], int n);
static void DisplayRoutingArrays(networkT *network);
static int ImpCmpFn(const void *p1, const void *p2);
static string NodeName(nodeADT node);
static graphADT OpenGraph(void);
static nodeADT AskForNode(graphADT graph, string prompt);

/* Main program */

int main(void)
{
    graphADT graph;
    networkT *network;
    nodeADT node;
    int i, rounds;

    graph = OpenGraph();
    network = NewNetwork(graph);
    for (i = 0; i < network->nImps; i++) {
        StartUp(network, &network->imps[i]);
    }
    printf("At start-up:\n");
    DisplayRoutingArrays(network);
    rounds = RunUntilStable(network);
    printf("The routing arrays are stable after %d round%s.\n",
           rounds, (rounds == 1) ? "" : "s");
    while ((node = AskForNode(graph, "Node to restart: ")) != NULL) {
        StartUp(network, Lookup(network->table, NodeName(node)));
        printf("After restarting %s:\n", NodeName(node));
        DisplayRoutingArrays(network);
        rounds = RunUntilStable(network);
        printf("The routing arrays are stable after %d round%s.\n",
               rounds, (rounds == 1) ? "" : "s");
    }
    return (0);
}

/*
 * Function: NewNetwork
 * Usage: network = NewNetwork(graph);
 * -----------------------------------
 * Creates the simulation data for the graph: one impT for each
 * node, sorted by name so that the index positions of the routing
 * arrays follow alphabetical order.
 */

static networkT *NewNetwork(graphADT graph)
{
    networkT *network;
    nodeADT node;
    int i, n;

    network = New(networkT *);
    n = NElements(Nodes(graph));
    network->nImps = n;
    network->imps = NewArray(n + 1, impT);
    network->table = NewSymbolTable();
    i = 0;
    foreach (node in Nodes(graph)) {
        network->imps[i++].node = node;
    }
    qsort(network->imps, n, sizeof (impT), ImpCmpFn);
    for (i = 0; i < n; i++) {
        network->imps[i].index = i;
        network->imps[i].hops = NewArray(n, int);
        network->imps[i].message = NewArray(n, int);
        Enter(network->table, NodeName(network->imps[i].node),
              &network->imps[i]);
    }
    return (network);
}

/*
 * Function: StartUp
 * Usage: StartUp(network, imp);
 * -----------------------------
 * Puts the routing array of an IMP in its start-up state: every
 * entry is unknown except its own, which is 0.
 */

static void StartUp(networkT *network, impT *imp)
{
    int i;

    for (i = 0; i < network->nImps; i++) {
        imp->hops[i] = Unknown;
    }
    imp->hops[imp->index] = 0;
}

/*
 * Function: RunUntilStable
 * Usage: rounds = RunUntilStable(network);
 * ----------------------------------------
 * Runs rounds of message exchange, displaying the routing arrays
 * after each one, until a round changes no entry.  The function
 * returns the number of rounds that changed something.
 */

static int RunUntilStable(networkT *network)
{
    int rounds;

    rounds = 0;
    while (RunRound(network)) {
        rounds++;
        printf("After round %d:\n", rounds);
        DisplayRoutingArrays(network);
    }
    return (rounds);
}

/*
 * Function: RunRound
 * Usage: changed = RunRound(network);
 * -----------------------------------
 * Simulates one round, in which every IMP forwards its routing
 * array to its neighbors.  All the messages of a round are sent
 * "at the same time": each IMP first saves a copy of its array, and
 * the copies are what the neighbors receive, so that information
 * advances exactly one hop per round.  The function returns TRUE if
 * any entry of any routing array changed.
 */

static bool RunRound(networkT *network)
{
    impT *imp, *neighbor;
    nodeADT target;
    bool changed;
    int i, j;

    for (i = 0; i < network->nImps; i++) {
        imp = &network->imps[i];
        for (j = 0; j < network->nImps; j++) {
            imp->message[j] = imp->hops[j];
        }
    }
    changed = FALSE;
    for (i = 0; i < network->nImps; i++) {
        imp = &network->imps[i];
        foreach (target in ConnectedNodes(imp->node)) {
            neighbor = Lookup(network->table, NodeName(target));
            if (ReceiveRoutingArray(neighbor, imp->message, network->nImps)) {
                changed = TRUE;
            }
        }
    }
    return (changed);
}

/*
 * Function: ReceiveRoutingArray
 * Usage: changed = ReceiveRoutingArray(imp, message, n);
 * ------------------------------------------------------
 * Performs the computation an IMP makes when the routing array of a
 * neighbor arrives.  For each known entry of the incoming array, the
 * destination can be reached through that neighbor in one hop more
 * than the neighbor needs; the IMP adopts that value if it knows no
 * route to the destination or only a longer one.  The function
 * returns TRUE if the array of the IMP changed.
 */

static bool ReceiveRoutingArray(impT *imp, int message[], int n)
{
    bool changed;
    int i;

    changed = FALSE;
    for (i = 0; i < n; i++) {
        if (message[i] != Unknown
            && (imp->hops[i] == Unknown || message[i] + 1 < imp->hops[i])) {
            imp->hops[i] = message[i] + 1;
            changed = TRUE;
        }
    }
    return (changed);
}

/*
 * Function: DisplayRoutingArrays
 * Usage: DisplayRoutingArrays(network);
 * -------------------------------------
 * Displays a table with the routing array of each IMP on a row.
 */

static void DisplayRoutingArrays(networkT *network)
{
    int i, j;

    printf("  %-6s", "");
    for (j = 0; j < network->nImps; j++) {
        printf(" %5s", NodeName(network->imps[j].node));
    }
    printf("\n");
    for (i = 0; i < network->nImps; i++) {
        printf("  %-6s", NodeName(network->imps[i].node));
        for (j = 0; j < network->nImps; j++) {
            if (network->imps[i].hops[j] == Unknown) {
                printf(" %5s", "?");
            } else {
                printf(" %5d", network->imps[i].hops[j]);
            }
        }
        printf("\n");
    }
}

/*
 * Function: ImpCmpFn
 * ------------------
 * Comparison function that sorts impT records by node name.
 */

static int ImpCmpFn(const void *p1, const void *p2)
{
    return (strcmp(NodeName(((const impT *) p1)->node),
                   NodeName(((const impT *) p2)->node)));
}

/*
 * Function: NodeName
 * ------------------
 * Returns the name of a node, which is stored in its data field.
 */

static string NodeName(nodeADT node)
{
    return ((string) GetNodeData(node));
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
