/*
 * File: graphio.h (version with distances)
 * ----------------------------------------
 * Chapter 16, exercise 9.  This interface extends the graphio.h
 * interface of exercise 1 (see ex01/graphio.h) so that the arcs of
 * a graph can carry a distance.  The text form of a graph is the
 * same, except that a line that defines arcs may end with a
 * distance in parentheses:
 *
 *     x                 a node named x
 *     x -> y            an arc from x to y
 *     x -> y (d)        an arc from x to y with distance d
 *     x <-> y           an arc from x to y and one from y to x
 *     x <-> y (d)       the same two arcs, each with distance d
 *
 * A distance is a non-negative integer.  A name may contain neither
 * of the arrows; a name on the right of an arrow may not end with a
 * right parenthesis, because that would be read as a distance.  The
 * description ends at the first blank line or at the end of the file.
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
 *     name to its nodeADT;
 *   - the data field of an arc defined with a distance is a pointer
 *     to an int holding that distance; the data field of an arc
 *     defined without one is NULL.
 */

graphADT ReadGraph(FILE *infile);

/*
 * Function: WriteGraph
 * Usage: WriteGraph(outfile, graph);
 * ----------------------------------
 * Writes a description of the graph on outfile in the format that
 * ReadGraph accepts.  The data fields of the nodes and of the arcs
 * must follow the conventions of ReadGraph.  Two opposite arcs that
 * have the same distance (or no distance) are written as one "<->"
 * line; nodes without arcs are written on lines of their own.
 */

void WriteGraph(FILE *outfile, graphADT graph);

#endif
