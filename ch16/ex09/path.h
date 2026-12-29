/*
 * File: path.h
 * ------------
 * Chapter 16, exercise 9.  This interface exports the type pathADT,
 * which represents a path through a graph: a sequence of arcs in
 * which every arc starts at the node where the preceding one ends.
 * The operations are the ones the chapter describes for use with
 * Dijkstra's algorithm, plus the selectors a client needs in order
 * to display a path.
 *
 * The length of a path is the sum of the distances of its arcs.
 * The distance of an arc is the integer to which its data field
 * points, which is the convention of the graphio.h interface of
 * this exercise; an arc whose data field is NULL counts as distance
 * 1, so that in a graph without distances the length of a path is
 * its number of hops.
 */

#ifndef _path_h
#define _path_h

#include "genlib.h"
#include "graph.h"

/*
 * Type: pathADT
 * -------------
 * The abstract type of a path.  A path never changes once it has
 * been created.
 */

typedef struct pathCDT *pathADT;

/*
 * Function: NewPath
 * Usage: path = NewPath();
 * ------------------------
 * Returns an empty path, which contains no arcs and has length 0.
 */

pathADT NewPath(void);

/*
 * Function: NewExtendedPath
 * Usage: newPath = NewExtendedPath(path, arc);
 * --------------------------------------------
 * Returns a new path consisting of the arcs of path followed by
 * arc.  The original path is not changed.  Unless path is empty,
 * arc must start at the node where path ends.
 */

pathADT NewExtendedPath(pathADT path, arcADT arc);

/*
 * Function: FreePath
 * Usage: FreePath(path);
 * ----------------------
 * Frees the storage of the path (not the arcs themselves).
 */

void FreePath(pathADT path);

/*
 * Functions: StartOfPath, EndOfPath
 * Usage: node = StartOfPath(path);
 *        node = EndOfPath(path);
 * ---------------------------------
 * These functions return the first and the last node of the path.
 * It is an error to call them on an empty path.
 */

nodeADT StartOfPath(pathADT path);
nodeADT EndOfPath(pathADT path);

/*
 * Function: TotalPathDistance
 * Usage: distance = TotalPathDistance(path);
 * ------------------------------------------
 * Returns the sum of the distances of the arcs in the path.
 */

int TotalPathDistance(pathADT path);

/*
 * Functions: PathLength, GetPathArc
 * Usage: n = PathLength(path);
 *        arc = GetPathArc(path, index);
 * -------------------------------------
 * PathLength returns the number of arcs in the path; GetPathArc
 * returns the arc at the given position, counting from 0.
 */

int PathLength(pathADT path);
arcADT GetPathArc(pathADT path, int index);

#endif
