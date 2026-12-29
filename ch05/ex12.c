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
 * HalfTurnDegrees  -- Half a revolution measured in degrees
 * HalfTurnRadians  -- The same angle in radians (ten decimals)
 * MaxOrder         -- Largest order accepted (4^order segments
 *                     are drawn)
 */

#define HalfTurnDegrees 180
#define HalfTurnRadians 3.1415926535
#define MaxOrder 8

/* Private function prototypes */

static void DrawCoastline(double length, double theta, int order);
static void DrawSegment(double distance, double heading);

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
 * This function draws a random fractal coastline that begins at
 * the pen position and spans length inches along the direction
 * theta (degrees counterclockwise from the +x axis, the same
 * convention as DrawPolarLine in the chapter).  The order
 * parameter says how many levels of subdivision are applied to
 * the line.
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
        DrawSegment(length, theta);
    } else {
        turn = (RandomChance(0.5)) ? 60 : -60;
        DrawCoastline(length / 3, theta, order - 1);
        DrawCoastline(length / 3, theta + turn, order - 1);
        DrawCoastline(length / 3, theta - turn, order - 1);
        DrawCoastline(length / 3, theta, order - 1);
    }
}

/*
 * Function: DrawSegment
 * Usage: DrawSegment(distance, heading);
 * --------------------------------------
 * This function moves the pen distance inches along the given
 * heading and leaves a straight line behind it.  The heading is
 * an angle in degrees: 0 points to the right and positive angles
 * turn counterclockwise.  The graphics library draws lines from
 * horizontal and vertical displacements, which are the adjacent
 * and opposite sides of the right triangle whose hypotenuse is
 * the segment; the trigonometric functions need the angle as a
 * fraction of a half turn expressed in radians.
 */

static void DrawSegment(double distance, double heading)
{
    double angle;

    angle = heading / HalfTurnDegrees * HalfTurnRadians;
    DrawLine(distance * cos(angle), distance * sin(angle));
}
