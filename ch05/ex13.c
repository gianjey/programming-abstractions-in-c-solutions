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
 * Pi            -- The mathematical constant pi
 * TrunkLength   -- Length of the trunk in inches
 * ShrinkFactor  -- Ratio between a branch and the one it grows from
 * BranchAngle   -- Angle in degrees by which each new branch veers
 * SureLength    -- Branches at least this long always split
 * MinLength     -- Branches shorter than this never split
 */

#define Pi 3.1415926535
#define TrunkLength  1.6
#define ShrinkFactor 0.75
#define BranchAngle  20.0
#define SureLength   0.6
#define MinLength    0.05

/* Private function prototypes */

static void DrawTree(double length, double theta);
static double BranchProbability(double length);
static void DrawPolarLine(double r, double theta);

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

    DrawPolarLine(length, theta);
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
