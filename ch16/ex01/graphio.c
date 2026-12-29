/*
 * File: graphio.c
 * ---------------
 * Chapter 16, exercise 1.  Implementation of the graphio.h interface.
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
    nodeADT n1, n2;
    string line;
    int pos, len;

    graph = NewGraph();
    SetGraphData(graph, NewSymbolTable());
    while ((line = ReadLine(infile)) != NULL && !IsBlankLine(line)) {
        len = StringLength(line);
        if ((pos = FindString("<->", line, 0)) != -1) {
            n1 = FindOrCreateNode(graph, TrimmedSubString(line, 0, pos - 1));
            n2 = FindOrCreateNode(graph,
                                  TrimmedSubString(line, pos + 3, len - 1));
            Connect(n1, n2);
            Connect(n2, n1);
        } else if ((pos = FindString("->", line, 0)) != -1) {
            n1 = FindOrCreateNode(graph, TrimmedSubString(line, 0, pos - 1));
            n2 = FindOrCreateNode(graph,
                                  TrimmedSubString(line, pos + 2, len - 1));
            Connect(n1, n2);
        } else {
            (void) FindOrCreateNode(graph, TrimmedSubString(line, 0, len - 1));
        }
        FreeBlock(line);
    }
    if (line != NULL) FreeBlock(line);
    return (graph);
}

/*
 * Implementation notes: WriteGraph
 * --------------------------------
 * The arcs are copied into an array so that each arc can be marked
 * when it has been written.  For every arc x -> y not yet written,
 * the function looks for an unwritten arc y -> x; if there is one,
 * the two are written together with a double arrow.  Parallel arcs
 * therefore come out with the right multiplicity.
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
                            && EndOfArc(arcs[j]) == n1) break;
        }
        if (n1 != n2 && j < nArcs) {
            written[j] = TRUE;
            fprintf(outfile, "%s <-> %s\n", (string) GetNodeData(n1),
                                            (string) GetNodeData(n2));
        } else {
            fprintf(outfile, "%s -> %s\n", (string) GetNodeData(n1),
                                           (string) GetNodeData(n2));
        }
        written[i] = TRUE;
    }
    FreeBlock(arcs);
    FreeBlock(written);
}

/* Private functions */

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
