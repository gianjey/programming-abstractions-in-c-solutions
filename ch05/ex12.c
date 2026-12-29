/*
 * File: ex12.c
 * ------------
 * Chapter 5, exercise 12.  This program defines DrawCoastline,
 * which draws a random fractal line that resembles a coastline,
 * and uses it to draw a horizontal coastline centered in the
 * graphics window.  The picture is written to graphics.ps.
 */

#include <stdio.h>
#include <math.h>
#include "genlib.h"
#include "simpio.h"
#include "random.h"
#include "graphics.h"

/*
 * Constants
 * ---------
 * Pi        -- The mathematical constant pi
 * MaxOrder  -- Largest order accepted (4^order segments are drawn)
 */

#define Pi 3.1415926535
#define MaxOrder 8

/* Private function prototypes */

static void DrawCoastline(double length, double theta, int order);
static void DrawPolarLine(double r, double theta);

/* Main program */

int main(void)
{
    double length;
    int order;

    InitGraphics();
    printf("Program to draw a fractal coastline\n");
    printf("Enter length in inches: ");
    length = GetReal();
    printf("Enter order of fractal: ");
    order = GetInteger();
    if (length <= 0) Error("The length must be positive");
    if (order < 0 || order > MaxOrder) {
        Error("The order must be between 0 and %d", MaxOrder);
    }
    Randomize();
    MovePen((GetWindowWidth() - length) / 2, GetWindowHeight() / 2);
    DrawCoastline(length, 0, order);
    return (0);
}

/*
 * Function: DrawCoastline
 * Usage: DrawCoastline(length, theta, order);
 * -------------------------------------------
 * The DrawCoastline function starts at the current (x, y)
 * position and draws a fractal coastline of the specified length
 * moving in the direction given by the angle theta (measured as
 * in DrawPolarLine).  The parameter order gives the number of
 * recursive subdivisions into which each segment will be divided.
 *
 * An order 0 coastline is a straight line.  A coastline of higher
 * order consists of four coastlines of the next lower order, each
 * a third as long: the middle two form a triangular wedge that
 * points to the left or to the right of the direction of travel
 * with equal probability.  The pen always ends length inches away
 * from its starting point in the direction theta.
 */

static void DrawCoastline(double length, double theta, int order)
{
    double turn;

    if (order == 0) {
        DrawPolarLine(length, theta);
    } else {
        turn = (RandomChance(0.5)) ? 60 : -60;
        DrawCoastline(length / 3, theta, order - 1);
        DrawCoastline(length / 3, theta + turn, order - 1);
        DrawCoastline(length / 3, theta - turn, order - 1);
        DrawCoastline(length / 3, theta, order - 1);
    }
}

/*
 * Function: DrawPolarLine
 * Usage: DrawPolarLine(r, theta);
 * -------------------------------
 * This function draws a line of length r in the direction given
 * by the angle theta, measured in degrees counterclockwise from
 * the +x axis.  It has the same effect as the function of the
 * same name in the chapter.
 */

static void DrawPolarLine(double r, double theta)
{
    double radians;

    radians = theta / 180 * Pi;
    DrawLine(r * cos(radians), r * sin(radians));
}
