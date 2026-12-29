/*
 * File: graphio.h
 * ---------------
 * Chapter 16, exercise 1.  This interface exports functions that
 * read and write a text description of a graph whose nodes have
 * names.
 *
 * In the text form, each line has one of three shapes:
 *
 *     x          a node named x
 *     x -> y     an arc from x to y
 *     x <-> y    two arcs, one from x to y and one from y to x
 *
 * A name is any string that contains neither "->" nor "<->"; spaces
 * around a name are dropped, spaces inside it are kept.  A node comes
 * into existence the first time its name appears, so nodes that have
 * arcs need no line of their own.  The description ends at the first
 * blank line or at the end of the file.
 */

#ifndef _graphio_h
#define _graphio_h

#include <stdio.h>
#include "genlib.h"
#include "graph.h"

/*
 * Function: ReadGraph
 * Usage: graph = ReadGraph(infile);
 * ---------------------------------
 * Reads a graph description from infile, which must be open for
 * input, and returns the graph.  In the result
 *
 *   - the data field of every node is its name (a string);
 *   - the data field of the graph is a symtabADT that maps each
 *     name to its nodeADT, so that a client finds a node with
 *
 *         node = Lookup(GetGraphData(graph), name);
 *
 *     which gives UNDEFINED when no node has that name.
 */

graphADT ReadGraph(FILE *infile);

/*
 * Function: WriteGraph
 * Usage: WriteGraph(outfile, graph);
 * ----------------------------------
 * Writes a description of the graph on outfile in the format that
 * ReadGraph accepts.  The data field of each node must be its name.
 * A pair of opposite arcs is written as one "<->" line; nodes that
 * have no arcs at all are written on lines of their own.  No blank
 * line is written at the end.
 */

void WriteGraph(FILE *outfile, graphADT graph);

#endif
