/*
 * File: ex11.c
 * ------------
 * Chapter 1, exercise 11.
 * This program approximates pi by computing the area of a quarter
 * circle of radius 2, which is exactly pi.  The quarter circle is
 * cut into 100 vertical rectangles of equal width; the height of
 * each rectangle is the height of the circle at the midpoint of
 * the rectangle's base.
 */

#include <stdio.h>
#include <math.h>
#include "genlib.h"

/*
 * Constants
 * ---------
 * Radius      -- Radius of the circle in inches
 * NRectangles -- Number of rectangles used in the approximation
 */

#define Radius 2.0
#define NRectangles 100

/* Main program */

int main(void)
{
    int i;
    double w, x, h, area;

    w = Radius / NRectangles;
    area = 0;
    for (i = 0; i < NRectangles; i++) {
        x = (i + 0.5) * w;
        h = sqrt(Radius * Radius - x * x);
        area += h * w;
    }
    printf("Area of the quarter circle with %d rectangles: %.10f\n",
           NRectangles, area);
    return 0;
}
