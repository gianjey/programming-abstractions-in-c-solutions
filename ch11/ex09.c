/*
 * File: ex09.c
 * -----------
 * Chapter 11, exercise 9.  This program defines a version of
 * PlotFunction that takes, besides the function to plot, the range
 * of x values and the range of y values to display, and scales the
 * graph so that this rectangle of the plane fills the whole
 * graphics window.  The main program plots sin from -Pi to Pi with
 * y between -1 and 1.
 *
 * With the graphics library of this repository the picture is
 * written to the PostScript file graphics.ps.
 */

#include <stdio.h>
#include <math.h>
#include "genlib.h"
#include "graphics.h"

/*
 * Constants
 * ---------
 * Pi     -- The mathematical constant
 * NSteps -- Number of line segments used to draw the curve
 */

#define Pi 3.14159265358979323846
#define NSteps 200

/*
 * Type: doubleFnT
 * ---------------
 * The class of functions that take a double and return a double.
 */

typedef double (*doubleFnT)(double);

/* Private function prototypes */

void PlotFunction(doubleFnT fn, double xmin, double xmax,
                  double ymin, double ymax);

/* Main program */

int main(void)
{
    InitGraphics();
    PlotFunction(sin, -Pi, Pi, -1, 1);
    return (0);
}

/*
 * Function: PlotFunction
 * Usage: PlotFunction(fn, xmin, xmax, ymin, ymax);
 * ------------------------------------------------
 * Plots the function fn for x between xmin and xmax.  The graph is
 * scaled so that xmin and xmax correspond to the left and right
 * edges of the graphics window and ymin and ymax to its bottom and
 * top edges.  The curve is approximated by NSteps straight
 * segments that join NSteps + 1 points evenly spaced along the x
 * axis: the function computes the window coordinates (wx, wy) of
 * each point, moves the pen to the first one and draws a line to
 * each of the others (DrawLine takes displacements, hence the
 * subtraction of the current pen position).  Parts of the curve
 * whose value is outside the range from ymin to ymax fall outside
 * the window.
 */

void PlotFunction(doubleFnT fn, double xmin, double xmax,
                  double ymin, double ymax)
{
    double x, wx, wy, xScale, yScale;
    int i;

    if (xmax <= xmin || ymax <= ymin) {
        Error("PlotFunction: empty coordinate range");
    }
    xScale = GetWindowWidth() / (xmax - xmin);
    yScale = GetWindowHeight() / (ymax - ymin);
    for (i = 0; i <= NSteps; i++) {
        x = xmin + i * (xmax - xmin) / NSteps;
        wx = (x - xmin) * xScale;
        wy = (fn(x) - ymin) * yScale;
        if (i == 0) {
            MovePen(wx, wy);
        } else {
            DrawLine(wx - GetCurrentX(), wy - GetCurrentY());
        }
    }
}
