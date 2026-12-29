/*
 * File: ex13.c  (the program the book calls drawtree.c)
 * -----------------------------------------------------
 * Chapter 5, exercise 13.  This program draws a stylized tree.
 * A tree is a trunk that may be topped by two smaller trees that
 * veer off to either side.  Whether a branch splits is decided
 * at random with a probability that depends on its length, so
 * the tree is irregular and the recursion comes to an end as the
 * branches get shorter.  The picture is written to graphics.ps.
 */

#include <stdio.h>
#include <math.h>
#include "genlib.h"
#include "random.h"
#include "graphics.h"

/*
 * Constants
 * ---------
 * HalfTurnDegrees  -- Half a revolution measured in degrees
 * HalfTurnRadians  -- The same angle in radians (ten decimals)
 * TrunkLength      -- Length of the trunk in inches
 * ShrinkFactor     -- Ratio between a branch and the one it
 *                     grows from
 * BranchAngle      -- Angle in degrees by which each new branch
 *                     veers
 * SureLength       -- Branches at least this long always split
 * MinLength        -- Branches shorter than this never split
 */

#define HalfTurnDegrees 180
#define HalfTurnRadians 3.1415926535
#define TrunkLength  1.6
#define ShrinkFactor 0.75
#define BranchAngle  20.0
#define SureLength   0.6
#define MinLength    0.05

/* Private function prototypes */

static void DrawTree(double length, double theta);
static double BranchProbability(double length);
static void DrawSegment(double distance, double heading);

/* Main program */

int main(void)
{
    InitGraphics();
    Randomize();
    MovePen(GetWindowWidth() / 2, GetWindowHeight() / 2 - 2 * TrunkLength);
    DrawTree(TrunkLength, 90);
    return (0);
}

/*
 * Function: DrawTree
 * Usage: DrawTree(length, theta);
 * -------------------------------
 * This function draws a tree whose trunk starts at the current
 * pen position, has the given length, and grows in the direction
 * theta (degrees counterclockwise from the +x axis).  After
 * drawing the trunk, the function decides at random whether the
 * trunk branches.  If it does, two smaller trees are drawn from
 * the top of the trunk, one turned to each side.  On return the
 * pen is at the top of the trunk.
 */

static void DrawTree(double length, double theta)
{
    double x, y;

    DrawSegment(length, theta);
    if (RandomChance(BranchProbability(length))) {
        x = GetCurrentX();
        y = GetCurrentY();
        DrawTree(length * ShrinkFactor, theta + BranchAngle);
        MovePen(x, y);
        DrawTree(length * ShrinkFactor, theta - BranchAngle);
        MovePen(x, y);
    }
}

/*
 * Function: BranchProbability
 * Usage: p = BranchProbability(length);
 * -------------------------------------
 * This function returns the probability that a branch of the
 * given length splits in two.  Long branches always split, the
 * probability then falls in proportion to the length, and
 * branches shorter than MinLength never split, which guarantees
 * that the recursion terminates.
 */

static double BranchProbability(double length)
{
    if (length >= SureLength) return (1.0);
    if (length < MinLength) return (0.0);
    return (length / SureLength);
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
