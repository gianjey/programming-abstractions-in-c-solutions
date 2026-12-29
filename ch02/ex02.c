/*
 * File: ex02.c
 * ------------
 * Chapter 2, programming exercise 2.
 * Computes the surface area (the lateral surface, A = 2 pi h r) and
 * the volume (V = pi h r^2) of a cylinder from its height and the
 * radius of its base.  As the exercise requires, the main program
 * consists of three calls: one reads the data, one computes the
 * results and one displays them.  Values that must travel back to
 * the caller are passed by reference.
 */

#include <stdio.h>
#include "genlib.h"
#include "simpio.h"

/* Constants */

#define Pi 3.14159265358979323846

/* Private function prototypes */

static void GetCylinderData(double *pHeight, double *pRadius);
static void ComputeCylinder(double height, double radius,
                            double *pArea, double *pVolume);
static void DisplayResults(double area, double volume);

/* Main program */

int main(void)
{
    double height, radius, area, volume;

    GetCylinderData(&height, &radius);
    ComputeCylinder(height, radius, &area, &volume);
    DisplayResults(area, volume);
    return 0;
}

/*
 * Function: GetCylinderData
 * Usage: GetCylinderData(&height, &radius);
 * -----------------------------------------
 * Reads the height and the radius of the cylinder from the user and
 * stores them in the variables to which the two arguments point.
 * Negative dimensions are rejected.
 */

static void GetCylinderData(double *pHeight, double *pRadius)
{
    printf("Enter the height of the cylinder: ");
    *pHeight = GetReal();
    printf("Enter the radius of the base: ");
    *pRadius = GetReal();
    if (*pHeight < 0 || *pRadius < 0) {
        Error("The dimensions of a cylinder cannot be negative");
    }
}

/*
 * Function: ComputeCylinder
 * Usage: ComputeCylinder(height, radius, &area, &volume);
 * -------------------------------------------------------
 * Computes the surface area and the volume of the cylinder.  The
 * inputs are passed by value; the two results are returned through
 * the pointers pArea and pVolume.
 */

static void ComputeCylinder(double height, double radius,
                            double *pArea, double *pVolume)
{
    *pArea = 2 * Pi * height * radius;
    *pVolume = Pi * height * radius * radius;
}

/*
 * Function: DisplayResults
 * Usage: DisplayResults(area, volume);
 * ------------------------------------
 * Displays the two results.  Nothing has to be returned, so the
 * parameters are passed by value.
 */

static void DisplayResults(double area, double volume)
{
    printf("Surface area: %g\n", area);
    printf("Volume:       %g\n", volume);
}
