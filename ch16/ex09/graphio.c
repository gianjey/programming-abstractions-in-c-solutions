/*
 * File: graphio.c (version with distances)
 * ----------------------------------------
 * Chapter 16, exercise 9.  Implementation of the extended graphio.h
 * interface.  The code is the one of exercise 1 (ex01/graphio.c)
 * with the additions needed to read and write the optional distance
 * of an arc.
 */

#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "genlib.h"
#include "strlib.h"
#include "simpio.h"
#include "symtab.h"
#include "set.h"
#include "foreach.h"
#include "graph.h"
#include "graphio.h"

/* Private function prototypes */

static void DefineArcs(graphADT graph, string line, int pos, int arrowLength,
                       bool bothWays);
static void DefineArc(nodeADT n1, nodeADT n2, int *distance);
static int *ScanDistance(string spec, int *endOfName);
static bool SameDistance(arcADT a1, arcADT a2);
static nodeADT FindOrCreateNode(graphADT graph, string name);
static string TrimmedSubString(string s, int p1, int p2);
static bool IsBlankLine(string line);

/* Exported entries */

/*
 * Implementation notes: ReadGraph
 * -------------------------------
 * The double arrow is searched for first, because the characters of
 * the single arrow also occur inside it.
 */

graphADT ReadGraph(FILE *infile)
{
    graphADT graph;
    string line;
    int pos;

    graph = NewGraph();
    SetGraphData(graph, NewSymbolTable());
    while ((line = ReadLine(infile)) != NULL && !IsBlankLine(line)) {
        if ((pos = FindString("<->", line, 0)) != -1) {
            DefineArcs(graph, line, pos, 3, TRUE);
        } else if ((pos = FindString("->", line, 0)) != -1) {
            DefineArcs(graph, line, pos, 2, FALSE);
        } else {
            (void) FindOrCreateNode(graph,
                       TrimmedSubString(line, 0, StringLength(line) - 1));
        }
        FreeBlock(line);
    }
    if (line != NULL) FreeBlock(line);
    return (graph);
}

/*
 * Implementation notes: WriteGraph
 * --------------------------------
 * The arcs are copied into an array so that each can be marked when
 * it has been written.  For every arc x -> y not yet written, the
 * function looks for an unwritten arc y -> x with the same distance;
 * if there is one, the two are written together with a double arrow.
 */

void WriteGraph(FILE *outfile, graphADT graph)
{
    nodeADT node, n1, n2;
    arcADT arc, *arcs;
    bool *written;
    int i, j, nArcs;

    foreach (node in Nodes(graph)) {
        if (NElements(ArcsFrom(node)) == 0 && NElements(ArcsTo(node)) == 0) {
            fprintf(outfile, "%s\n", (string) GetNodeData(node));
        }
    }
    nArcs = NElements(Arcs(graph));
    arcs = NewArray(nArcs + 1, arcADT);
    written = NewArray(nArcs + 1, bool);
    nArcs = 0;
    foreach (arc in Arcs(graph)) {
        arcs[nArcs] = arc;
        written[nArcs++] = FALSE;
    }
    for (i = 0; i < nArcs; i++) {
        if (written[i]) continue;
        n1 = StartOfArc(arcs[i]);
        n2 = EndOfArc(arcs[i]);
        for (j = i + 1; j < nArcs; j++) {
            if (!written[j] && StartOfArc(arcs[j]) == n2
                            && EndOfArc(arcs[j]) == n1
                            && SameDistance(arcs[i], arcs[j])) break;
        }
        if (n1 != n2 && j < nArcs) {
            written[j] = TRUE;
            fprintf(outfile, "%s <-> %s", (string) GetNodeData(n1),
                                          (string) GetNodeData(n2));
        } else {
            fprintf(outfile, "%s -> %s", (string) GetNodeData(n1),
                                         (string) GetNodeData(n2));
        }
        if (GetArcData(arcs[i]) != NULL) {
            fprintf(outfile, " (%d)", *((int *) GetArcData(arcs[i])));
        }
        fprintf(outfile, "\n");
        written[i] = TRUE;
    }
    FreeBlock(arcs);
    FreeBlock(written);
}

/* Private functions */

/*
 * Function: DefineArcs
 * Usage: DefineArcs(graph, line, pos, arrowLength, bothWays);
 * -----------------------------------------------------------
 * Processes a line that contains an arrow of arrowLength characters
 * at position pos.  The text before the arrow is the name of the
 * first node; the text after it is the name of the second node,
 * possibly followed by a distance.  One arc is created, or two if
 * bothWays is TRUE.
 */

static void DefineArcs(graphADT graph, string line, int pos, int arrowLength,
                       bool bothWays)
{
    nodeADT n1, n2;
    string spec;
    int *distance;
    int endOfName;

    n1 = FindOrCreateNode(graph, TrimmedSubString(line, 0, pos - 1));
    spec = TrimmedSubString(line, pos + arrowLength, StringLength(line) - 1);
    distance = ScanDistance(spec, &endOfName);
    n2 = FindOrCreateNode(graph, TrimmedSubString(spec, 0, endOfName));
    DefineArc(n1, n2, distance);
    if (bothWays) DefineArc(n2, n1, distance);
    if (distance != NULL) FreeBlock(distance);
    FreeBlock(spec);
}

/*
 * Function: DefineArc
 * Usage: DefineArc(n1, n2, distance);
 * -----------------------------------
 * Creates an arc from n1 to n2.  If distance is not NULL, the arc
 * receives its own copy of the integer to which it points.
 */

static void DefineArc(nodeADT n1, nodeADT n2, int *distance)
{
    arcADT arc;
    int *dp;

    arc = NewArc(n1, n2);
    if (distance != NULL) {
        dp = New(int *);
        *dp = *distance;
        SetArcData(arc, dp);
    }
}

/*
 * Function: ScanDistance
 * Usage: distance = ScanDistance(spec, &endOfName);
 * -------------------------------------------------
 * Examines the text that follows an arrow.  If it ends with a
 * parenthesized distance, the function returns a pointer to a newly
 * allocated integer holding the distance and sets *endOfName to the
 * index of the character before the left parenthesis.  Otherwise it
 * returns NULL and sets *endOfName to the index of the last
 * character.
 */

static int *ScanDistance(string spec, int *endOfName)
{
    int *distance;
    int i, len, open, value;

    len = StringLength(spec);
    *endOfName = len - 1;
    if (len == 0 || spec[len - 1] != ')') return (NULL);
    open = len - 2;
    while (open >= 0 && spec[open] != '(') open--;
    if (open < 0) Error("ReadGraph: Missing ( in \"%s\"", spec);
    value = 0;
    i = open + 1;
    while (isspace((unsigned char) spec[i])) i++;
    if (!isdigit((unsigned char) spec[i])) {
        Error("ReadGraph: Illegal distance in \"%s\"", spec);
    }
    while (isdigit((unsigned char) spec[i])) {
        value = 10 * value + (spec[i++] - '0');
    }
    while (isspace((unsigned char) spec[i])) i++;
    if (i != len - 1) Error("ReadGraph: Illegal distance in \"%s\"", spec);
    distance = New(int *);
    *distance = value;
    *endOfName = open - 1;
    return (distance);
}

/*
 * Function: SameDistance
 * ----------------------
 * Returns TRUE if the two arcs have the same distance or if neither
 * has one.
 */

static bool SameDistance(arcADT a1, arcADT a2)
{
    int *d1, *d2;

    d1 = GetArcData(a1);
    d2 = GetArcData(a2);
    if (d1 == NULL || d2 == NULL) return (d1 == d2);
    return (*d1 == *d2);
}

/*
 * Function: FindOrCreateNode
 * Usage: node = FindOrCreateNode(graph, name);
 * --------------------------------------------
 * Returns the node with the given name, creating it and entering it
 * in the symbol table of the graph if the name is new.
 */

static nodeADT FindOrCreateNode(graphADT graph, string name)
{
    symtabADT table;
    nodeADT node;

    if (StringLength(name) == 0) Error("ReadGraph: Missing node name");
    table = GetGraphData(graph);
    node = Lookup(table, name);
    if (node == UNDEFINED) {
        node = NewNode(graph);
        SetNodeData(node, name);
        Enter(table, name, node);
    }
    return (node);
}

/*
 * Function: TrimmedSubString
 * Usage: name = TrimmedSubString(s, p1, p2);
 * ------------------------------------------
 * Returns a copy of the characters of s between positions p1 and p2
 * inclusive, without the white space at either end.
 */

static string TrimmedSubString(string s, int p1, int p2)
{
    while (p1 <= p2 && isspace((unsigned char) s[p1])) p1++;
    while (p2 >= p1 && isspace((unsigned char) s[p2])) p2--;
    return (SubString(s, p1, p2));
}

/*
 * Function: IsBlankLine
 * ---------------------
 * Returns TRUE if the line contains nothing but white space.
 */

static bool IsBlankLine(string line)
{
    int i;

    for (i = 0; line[i] != '\0'; i++) {
        if (!isspace((unsigned char) line[i])) return (FALSE);
    }
    return (TRUE);
}
