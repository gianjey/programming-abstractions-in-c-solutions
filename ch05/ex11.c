/*
 * File: ex11.c
 * ------------
 * Chapter 5, exercise 11.  This program draws one inch of a ruler
 * at the center of the graphics window: a horizontal line 1 inch
 * long with tick marks at the half inch, the quarter inches, the
 * eighths and the sixteenths.  Each tick is half as tall as the
 * next larger one.  The picture is written to graphics.ps.
 */

#include <stdio.h>
#include "genlib.h"
#include "graphics.h"

/*
 * Constants
 * ---------
 * RulerLength   -- Length of the ruler line in inches
 * HalfInchTick  -- Height of the tick at the half-inch position
 * SmallestUnit  -- Finest subdivision that gets a tick mark
 */

#define RulerLength  1.0
#define HalfInchTick 0.2
#define SmallestUnit (1.0 / 16)

/* Private function prototypes */

static void DrawRuler(double x, double y, double length);
static void DrawTickMarks(double x, double y, double width, double height);

/* Main program */

int main(void)
{
    InitGraphics();
    DrawRuler((GetWindowWidth() - RulerLength) / 2,
              GetWindowHeight() / 2, RulerLength);
    return (0);
}

/*
 * Function: DrawRuler
 * Usage: DrawRuler(x, y, length);
 * -------------------------------
 * This function draws the base line of the ruler, which starts
 * at (x, y) and extends length inches to the right, and then
 * adds the tick marks above it.
 */

static void DrawRuler(double x, double y, double length)
{
    MovePen(x, y);
    DrawLine(length, 0);
    DrawTickMarks(x, y, length, HalfInchTick);
}

/*
 * Function: DrawTickMarks
 * Usage: DrawTickMarks(x, y, width, height);
 * ------------------------------------------
 * This function draws the tick marks that subdivide the interval
 * of the given width whose left end is (x, y).  It draws a tick
 * of the specified height at the midpoint and then subdivides
 * each half in the same way using ticks half as tall.  The
 * recursion stops when the interval is no wider than the smallest
 * unit, which needs no further marks.
 */

static void DrawTickMarks(double x, double y, double width, double height)
{
    if (width > SmallestUnit) {
        MovePen(x + width / 2, y);
        DrawLine(0, height);
        DrawTickMarks(x, y, width / 2, height / 2);
        DrawTickMarks(x + width / 2, y, width / 2, height / 2);
    }
}
