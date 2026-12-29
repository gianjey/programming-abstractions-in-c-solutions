/*
 * File: path.c
 * ------------
 * Chapter 16, exercise 9.  Implementation of the path.h interface.
 * A path owns an array with its arcs and remembers its total
 * distance, so that TotalPathDistance takes constant time.
 * Extending a path copies the array, which keeps every path
 * independent of the others and makes FreePath trivial.
 */

#include <stdio.h>
#include "genlib.h"
#include "graph.h"
#include "path.h"

/*
 * Type: pathCDT
 * -------------
 * The array arcs holds the nArcs arcs of the path in order.
 */

struct pathCDT {
    arcADT *arcs;
    int nArcs;
    int distance;
};

/* Private function prototypes */

static int ArcDistance(arcADT arc);

/* Exported entries */

pathADT NewPath(void)
{
    pathADT path;

    path = New(pathADT);
    path->arcs = NULL;
    path->nArcs = 0;
    path->distance = 0;
    return (path);
}

pathADT NewExtendedPath(pathADT path, arcADT arc)
{
    pathADT newPath;
    int i;

    if (path->nArcs > 0 && StartOfArc(arc) != EndOfPath(path)) {
        Error("NewExtendedPath: Arc does not start at the end of the path");
    }
    newPath = New(pathADT);
    newPath->nArcs = path->nArcs + 1;
    newPath->arcs = NewArray(newPath->nArcs, arcADT);
    for (i = 0; i < path->nArcs; i++) {
        newPath->arcs[i] = path->arcs[i];
    }
    newPath->arcs[path->nArcs] = arc;
    newPath->distance = path->distance + ArcDistance(arc);
    return (newPath);
}

void FreePath(pathADT path)
{
    if (path->arcs != NULL) FreeBlock(path->arcs);
    FreeBlock(path);
}

nodeADT StartOfPath(pathADT path)
{
    if (path->nArcs == 0) Error("StartOfPath: Path is empty");
    return (StartOfArc(path->arcs[0]));
}

nodeADT EndOfPath(pathADT path)
{
    if (path->nArcs == 0) Error("EndOfPath: Path is empty");
    return (EndOfArc(path->arcs[path->nArcs - 1]));
}

int TotalPathDistance(pathADT path)
{
    return (path->distance);
}

int PathLength(pathADT path)
{
    return (path->nArcs);
}

arcADT GetPathArc(pathADT path, int index)
{
    if (index < 0 || index >= path->nArcs) {
        Error("GetPathArc: Index is out of range");
    }
    return (path->arcs[index]);
}

/* Private functions */

/*
 * Function: ArcDistance
 * Usage: distance = ArcDistance(arc);
 * -----------------------------------
 * Returns the distance stored with the arc, or 1 if it has none.
 */

static int ArcDistance(arcADT arc)
{
    int *dp;

    dp = GetArcData(arc);
    return ((dp == NULL) ? 1 : *dp);
}
