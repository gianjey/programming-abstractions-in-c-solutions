/*
 * File: dijkstra.c
 * ----------------
 * Chapter 16, exercise 9.  This program finds minimum-distance paths
 * in a graph using Dijkstra's algorithm.  It
 *
 *   - reads a graph from a file in the format of the extended
 *     graphio.h interface, in which arcs have distances;
 *   - asks the user for the names of two cities;
 *   - finds the shortest path from the first to the second and
 *     displays it with its total distance.
 *
 * On request, the program also displays a trace of the algorithm in
 * the style of the one shown in the chapter for the trip from San
 * Francisco to Boston.  The trace level is chosen when the program
 * starts: 0 shows only the result, 1 shows every step, and 2 also
 * lists the contents of the priority queue after every step.
 *
 * The pieces of the solution are the extended graph reader
 * (graphio.h), the path abstraction (path.h) and the queue package
 * with the priority queue extension (queue.h).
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
#include "path.h"

/*
 * Private variables
 * -----------------
 * traceLevel -- 0 for no trace, 1 for the steps, 2 for the steps
 *               and the contents of the queue
 * distances  -- Table that maps the name of each node whose distance
 *               has been fixed to a pointer to that distance
 */

static int traceLevel = 0;
static symtabADT distances = NULL;

/* Private function prototypes */

static pathADT FindShortestPath(nodeADT start, nodeADT finish);
static void ExaminePath(pathADT path, nodeADT node, queueADT waiting);
static void EnqueueExtensions(pathADT path, nodeADT node, queueADT waiting);
static pathADT NextPath(queueADT waiting);
static void ForgetDistances(void);
static void FixNodeDistance(nodeADT node, int distance);
static bool IsDistanceFixed(nodeADT node);
static void TraceIgnoredNode(nodeADT node);
static void TraceArcs(nodeADT node);
static void TraceQueue(queueADT queue);
static void DisplayPath(pathADT path);
static string NodeName(nodeADT node);
static graphADT OpenGraph(void);
static nodeADT AskForNode(graphADT graph, string prompt);

/* Main program */

int main(void)
{
    graphADT graph;
    nodeADT start, finish;
    pathADT path;

    graph = OpenGraph();
    printf("Trace level (0 = none, 1 = steps, 2 = steps and queue): ");
    traceLevel = GetInteger();
    while ((start = AskForNode(graph, "Start: ")) != NULL
           && (finish = AskForNode(graph, "Destination: ")) != NULL) {
        path = FindShortestPath(start, finish);
        if (path == NULL) {
            printf("There is no path from %s to %s.\n",
                   NodeName(start), NodeName(finish));
        } else if (PathLength(path) == 0) {
            printf("Shortest path: %s (0)\n", NodeName(start));
        } else {
            printf("Shortest path: ");
            DisplayPath(path);
            printf("\n");
        }
    }
    return (0);
}

/*
 * Function: FindShortestPath
 * Usage: path = FindShortestPath(start, finish);
 * ----------------------------------------------
 * Returns the path with the smallest total distance that leads from
 * start to finish, or NULL if finish cannot be reached.  If the two
 * nodes are the same, the result is the empty path.
 *
 * The function applies Dijkstra's algorithm as the chapter
 * formulates it, with the functions the chapter names
 * (PriorityEnqueue, NewExtendedPath, TotalPathDistance,
 * FixNodeDistance, IsDistanceFixed).  Paths are examined in order of
 * increasing total distance; the ones still to be examined wait in a
 * priority queue in which the priority of a path is its distance.
 * The variable current is the path under examination and here the
 * node at its end; the search begins with the empty path at start.
 * Each cycle hands the current path to ExaminePath, which decides
 * what it contributes, and then takes the shortest waiting path as
 * the new current one.  The search succeeds when the current path
 * ends at finish and fails when no path is waiting.
 */

static pathADT FindShortestPath(nodeADT start, nodeADT finish)
{
    queueADT waiting;
    pathADT current;
    nodeADT here;

    ForgetDistances();
    waiting = NewQueue();
    current = NewPath();
    here = start;
    while (current != NULL && here != finish) {
        ExaminePath(current, here, waiting);
        FreePath(current);
        current = NextPath(waiting);
        if (current != NULL) here = EndOfPath(current);
    }
    if (current != NULL) {
        if (!IsDistanceFixed(finish)) {
            FixNodeDistance(finish, TotalPathDistance(current));
        }
        if (traceLevel > 1) TraceQueue(waiting);
    }
    while (!QueueIsEmpty(waiting)) {
        FreePath(Dequeue(waiting));
    }
    FreeQueue(waiting);
    return (current);
}

/*
 * Function: ExaminePath
 * Usage: ExaminePath(path, node, waiting);
 * ----------------------------------------
 * Processes a path that has come to the front of the queue; node is
 * the node at which it ends.  If the distance to the node is already
 * fixed, a path at least as short was examined earlier and this one
 * contributes nothing.  Otherwise the path is the shortest route to
 * the node: its length becomes the fixed distance of the node, and
 * the path grows by one arc in every possible direction.
 */

static void ExaminePath(pathADT path, nodeADT node, queueADT waiting)
{
    if (IsDistanceFixed(node)) {
        if (traceLevel > 0) TraceIgnoredNode(node);
    } else {
        FixNodeDistance(node, TotalPathDistance(path));
        if (traceLevel > 0) TraceArcs(node);
        EnqueueExtensions(path, node, waiting);
    }
    if (traceLevel > 1) TraceQueue(waiting);
}

/*
 * Function: EnqueueExtensions
 * Usage: EnqueueExtensions(path, node, waiting);
 * ----------------------------------------------
 * Extends the path, which ends at node, by each arc that leaves the
 * node, and puts the longer paths in the priority queue.  An arc
 * that leads to a node whose distance is fixed is skipped, because
 * no shorter route to that node can be found any more.
 */

static void EnqueueExtensions(pathADT path, nodeADT node, queueADT waiting)
{
    pathADT longer;
    arcADT arc;

    foreach (arc in ArcsFrom(node)) {
        if (IsDistanceFixed(EndOfArc(arc))) continue;
        longer = NewExtendedPath(path, arc);
        PriorityEnqueue(waiting, longer, TotalPathDistance(longer));
        if (traceLevel > 0) {
            printf("  Enqueue the path: ");
            DisplayPath(longer);
            printf("\n");
        }
    }
}

/*
 * Function: NextPath
 * Usage: path = NextPath(waiting);
 * --------------------------------
 * Removes and returns the shortest path in the priority queue, or
 * returns NULL if the queue is empty.
 */

static pathADT NextPath(queueADT waiting)
{
    pathADT path;

    if (QueueIsEmpty(waiting)) {
        if (traceLevel > 0) printf("The queue is empty\n");
        return (NULL);
    }
    path = Dequeue(waiting);
    if (traceLevel > 0) {
        printf("Dequeue the shortest path: ");
        DisplayPath(path);
        printf("\n");
    }
    return (path);
}

/*
 * Function: ForgetDistances
 * Usage: ForgetDistances();
 * -------------------------
 * Prepares a new search by discarding the distances fixed by the
 * previous one.
 */

static void ForgetDistances(void)
{
    if (distances != NULL) FreeSymbolTable(distances);
    distances = NewSymbolTable();
}

/*
 * Functions: FixNodeDistance, IsDistanceFixed
 * Usage: FixNodeDistance(node, distance);
 *        if (IsDistanceFixed(node)) . . .
 * -------------------------------------------
 * FixNodeDistance records that the minimum distance from the start
 * to the node is now known; IsDistanceFixed returns TRUE if that has
 * happened.  The data field of a node holds its name, so the
 * distances are kept in a separate symbol table indexed by name,
 * which ForgetDistances empties at the beginning of each search.
 */

static void FixNodeDistance(nodeADT node, int distance)
{
    int *dp;

    dp = New(int *);
    *dp = distance;
    Enter(distances, NodeName(node), dp);
    if (traceLevel > 0) {
        printf("Fix the distance to %s at %d\n", NodeName(node), distance);
    }
}

static bool IsDistanceFixed(nodeADT node)
{
    return (Lookup(distances, NodeName(node)) != UNDEFINED);
}

/*
 * Function: TraceArcs
 * Usage: TraceArcs(node);
 * -----------------------
 * Displays the part of the trace that describes the arcs leaving a
 * node whose distance has just been fixed: the list of the nodes at
 * the other end, and then the ones that will be ignored because
 * their distance is already known.
 */

static void TraceArcs(nodeADT node)
{
    arcADT arc;
    bool first;

    printf("Process the arcs out of %s (", NodeName(node));
    first = TRUE;
    foreach (arc in ArcsFrom(node)) {
        printf("%s%s", first ? "" : ", ", NodeName(EndOfArc(arc)));
        first = FALSE;
    }
    printf(")\n");
    foreach (arc in ArcsFrom(node)) {
        if (IsDistanceFixed(EndOfArc(arc))) TraceIgnoredNode(EndOfArc(arc));
    }
}

/*
 * Function: TraceIgnoredNode
 * Usage: TraceIgnoredNode(node);
 * ------------------------------
 * Displays the line of the trace for a node that is passed over
 * because its distance has already been fixed.
 */

static void TraceIgnoredNode(nodeADT node)
{
    printf("  Ignore %s because its distance is known\n", NodeName(node));
}

/*
 * Function: TraceQueue
 * Usage: TraceQueue(queue);
 * -------------------------
 * Lists the paths in the priority queue, in the order in which they
 * would be dequeued.
 */

static void TraceQueue(queueADT queue)
{
    int i, n;

    n = QueueLength(queue);
    if (n == 0) {
        printf("    Queue: empty\n");
        return;
    }
    for (i = 0; i < n; i++) {
        printf("    %s ", (i == 0) ? "Queue:" : "      ");
        DisplayPath(GetQueueElement(queue, i));
        printf("\n");
    }
}

/*
 * Function: DisplayPath
 * Usage: DisplayPath(path);
 * -------------------------
 * Displays the names of the nodes along a nonempty path, separated
 * by arrows, followed by the total distance in parentheses.
 */

static void DisplayPath(pathADT path)
{
    int i;

    printf("%s", NodeName(StartOfPath(path)));
    for (i = 0; i < PathLength(path); i++) {
        printf(" -> %s", NodeName(EndOfArc(GetPathArc(path, i))));
    }
    printf(" (%d)", TotalPathDistance(path));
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
