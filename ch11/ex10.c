/*
 * File: ex10.c
 * -----------
 * Chapter 11, exercise 10.  This program defines the function
 * Integrate, which approximates the definite integral of a function
 * by adding up the areas of rectangles of equal width whose height
 * is the value of the function at the middle of each rectangle.
 * The main program applies it to a few functions whose integrals
 * are known.
 */

#include <stdio.h>
#include <math.h>
#include "genlib.h"

/* Constants */

#define Pi 3.1415926535897932

/*
 * Type: doubleFnT
 * ---------------
 * The class of functions that take a double and return a double,
 * which are the functions Integrate can be applied to.
 */

typedef double (*doubleFnT)(double);

/* Private function prototypes */

double Integrate(doubleFnT fn, double low, double high, int nRectangles);
static double Square(double x);
static double Reciprocal(double x);
static void Report(string what, double value, double exact);

/* Main program */

int main(void)
{
    Report("sin, 0 to 3.1415926, 18 rectangles",
           Integrate(sin, 0, 3.1415926, 18), 2);
    Report("sin, 0 to Pi, 1 rectangle", Integrate(sin, 0, Pi, 1), 2);
    Report("sin, 0 to Pi, 1000 rectangles", Integrate(sin, 0, Pi, 1000), 2);
    Report("sin, 0 to 2 Pi, 18 rectangles", Integrate(sin, 0, 2 * Pi, 18), 0);
    Report("sin, Pi to 2 Pi, 18 rectangles",
           Integrate(sin, Pi, 2 * Pi, 18), -2);
    Report("sin, Pi to 0, 18 rectangles", Integrate(sin, Pi, 0, 18), -2);
    Report("x squared, 0 to 3, 100 rectangles",
           Integrate(Square, 0, 3, 100), 9);
    Report("1/x, 1 to e, 100 rectangles",
           Integrate(Reciprocal, 1, exp(1), 100), 1);
    Report("sqrt, 0 to 4, 10000 rectangles",
           Integrate(sqrt, 0, 4, 10000), 16.0 / 3);
    Report("exp, 2 to 2, 5 rectangles", Integrate(exp, 2, 2, 5), 0);
    return (0);
}

/*
 * Function: Integrate
 * Usage: value = Integrate(fn, low, high, nRectangles);
 * -----------------------------------------------------
 * Returns an approximation of the definite integral of fn between
 * low and high.  The interval is divided into nRectangles strips
 * of equal width; each contributes the area of the rectangle whose
 * height is the value of fn at the midpoint of the strip, which is
 * negative where the function is below the x-axis.  If high is
 * less than low the width is negative and so the sign of the result
 * is reversed, as in calculus.  The number of rectangles must be
 * positive.
 */

double Integrate(doubleFnT fn, double low, double high, int nRectangles)
{
    double width, sum;
    int i;

    if (nRectangles <= 0) {
        Error("Integrate: the number of rectangles must be positive");
    }
    width = (high - low) / nRectangles;
    sum = 0;
    for (i = 0; i < nRectangles; i++) {
        sum += fn(low + (i + 0.5) * width);
    }
    return (sum * width);
}

/*
 * Functions: Square, Reciprocal
 * -----------------------------
 * Two more functions of the class doubleFnT used by the tests.
 */

static double Square(double x)
{
    return (x * x);
}

static double Reciprocal(double x)
{
    return (1 / x);
}

/*
 * Function: Report
 * Usage: Report(what, value, exact);
 * ----------------------------------
 * Displays an approximation next to the exact value.
 */

static void Report(string what, double value, double exact)
{
    printf("%-36s %12.8f  (exact %.8f)\n", what, value, exact);
}
