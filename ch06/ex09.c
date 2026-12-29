/*
 * File: ex09.c
 * ------------
 * Chapter 6, exercise 9.  This program uses backtracking to solve
 * the Instant Insanity puzzle.  Four cubes, whose faces are
 * painted red, blue, green or white, have to be put in a row so
 * that each of the four long sides of the row (front, top, back
 * and bottom) shows four different colors.
 *
 * The cubes are those of the book and are described in the array
 * cubes below.  The program places the cubes one at a time.  For
 * each cube it tries every way of turning it that gives a
 * different set of visible faces; a placement is accepted if none
 * of its four visible colors has already been used on the same
 * side of the row, and is taken back if the remaining cubes
 * cannot be placed.
 */

#include <stdio.h>
#include "genlib.h"

/*
 * Constants
 * ---------
 * NCubes -- Number of cubes in the puzzle
 * NSides -- Number of long sides of the row of cubes
 * NPairs -- Number of pairs of opposite faces of a cube
 */

#define NCubes 4
#define NSides 4
#define NPairs 3

/*
 * Type: sideT
 * -----------
 * The four sides of the row on which colors must not repeat.
 * Front and Back are opposite, and so are Top and Bottom.
 */

typedef enum { Front, Top, Back, Bottom } sideT;

/*
 * Private variable: cubes
 * -----------------------
 * Each cube is given by the colors of its faces as they appear in
 * the unfolded diagrams of the book, which have the shape
 *
 *            +---+
 *            | 4 |
 *    +---+---+---+---+
 *    | 0 | 1 | 2 | 3 |
 *    +---+---+---+---+
 *            | 5 |
 *            +---+
 *
 * The strip 0-1-2-3 wraps around the cube, so the pairs of
 * opposite faces are (0, 2), (1, 3) and (4, 5).  To solve a
 * different set of cubes it is enough to change these strings.
 */

static string cubes[NCubes] = {
    "WBBRGG",
    "WWGBRG",
    "RRWBWG",
    "GRRRBW"
};

/*
 * Private variable: opposite
 * --------------------------
 * The positions, in the strings above, of the two faces of each
 * pair of opposite faces.
 */

static int opposite[NPairs][2] = { { 0, 2 }, { 1, 3 }, { 4, 5 } };

/*
 * Private variable: visible
 * -------------------------
 * visible[i][side] is the color that cube i shows on the given
 * side of the row; hidden[i] holds the colors of the two faces
 * that look along the row.  Entries are valid for the cubes
 * placed so far.
 */

static char visible[NCubes][NSides];
static char hidden[NCubes][2];

/* Private function prototypes */

static bool PlaceCubes(int k);
static bool TryOrientation(int k, int axis, int first, int flips);
static void DisplaySolution(void);
static string ColorName(char color);

/* Main program */

int main(void)
{
    if (PlaceCubes(0)) {
        DisplaySolution();
    } else {
        printf("The puzzle has no solution.\n");
    }
    return (0);
}

/*
 * Function: PlaceCubes
 * Usage: if (PlaceCubes(k)) . . .
 * -------------------------------
 * Assuming cubes 0 to k - 1 are in place, tries to place cubes k
 * to NCubes - 1 and returns TRUE if it succeeds.
 *
 * Only the colors on the four long sides matter, so a way of
 * turning a cube is described by three choices: which pair of
 * opposite faces looks along the row and is hidden (axis), which
 * of the two remaining pairs goes on front and back (first), and
 * whether each of those two pairs is reversed (the two bits of
 * flips).  That makes 3 * 2 * 4 = 24 possibilities, as many as
 * the rotations of a cube; each of them can be obtained by a
 * rotation because turning the hidden pair end for end changes
 * nothing that is visible.
 */

static bool PlaceCubes(int k)
{
    int axis, first, flips;

    if (k == NCubes) return (TRUE);
    for (axis = 0; axis < NPairs; axis++) {
        for (first = 0; first < 2; first++) {
            for (flips = 0; flips < 4; flips++) {
                if (TryOrientation(k, axis, first, flips)
                    && PlaceCubes(k + 1)) {
                    return (TRUE);
                }
            }
        }
    }
    return (FALSE);
}

/*
 * Function: TryOrientation
 * Usage: if (TryOrientation(k, axis, first, flips)) . . .
 * -------------------------------------------------------
 * Stores in visible[k] the colors that cube k shows when it is
 * turned as described by the last three arguments (see
 * PlaceCubes), and returns TRUE if none of those colors repeats a
 * color shown on the same side by cubes 0 to k - 1.  Nothing has
 * to be undone when a placement is given up, because row k is
 * simply overwritten by the next attempt.
 */

static bool TryOrientation(int k, int axis, int first, int flips)
{
    int frontPair, topPair, frontFlip, topFlip, i;
    sideT side;

    frontPair = (axis + 1 + first) % NPairs;
    topPair = (axis + 2 - first) % NPairs;
    frontFlip = flips % 2;
    topFlip = flips / 2;
    visible[k][Front] = cubes[k][opposite[frontPair][frontFlip]];
    visible[k][Back] = cubes[k][opposite[frontPair][1 - frontFlip]];
    visible[k][Top] = cubes[k][opposite[topPair][topFlip]];
    visible[k][Bottom] = cubes[k][opposite[topPair][1 - topFlip]];
    hidden[k][0] = cubes[k][opposite[axis][0]];
    hidden[k][1] = cubes[k][opposite[axis][1]];
    for (i = 0; i < k; i++) {
        for (side = Front; side <= Bottom; side++) {
            if (visible[i][side] == visible[k][side]) return (FALSE);
        }
    }
    return (TRUE);
}

/*
 * Function: DisplaySolution
 * Usage: DisplaySolution();
 * -------------------------
 * Prints, for each cube of the row, the color on each long side
 * and the colors of the two faces that are hidden along the row.
 */

static void DisplaySolution(void)
{
    int i;
    sideT side;

    printf("Cube    Front   Top     Back    Bottom  (hidden faces)\n");
    for (i = 0; i < NCubes; i++) {
        printf("%-8d", i + 1);
        for (side = Front; side <= Bottom; side++) {
            printf("%-8s", ColorName(visible[i][side]));
        }
        printf("(%s, %s)\n", ColorName(hidden[i][0]),
               ColorName(hidden[i][1]));
    }
}

/*
 * Function: ColorName
 * Usage: name = ColorName(color);
 * -------------------------------
 * Returns the name of the color with the given initial.
 */

static string ColorName(char color)
{
    switch (color) {
      case 'R': return ("red");
      case 'B': return ("blue");
      case 'G': return ("green");
      case 'W': return ("white");
    }
    return ("?");
}
