/*
 * File: ex02.c
 * ------------
 * Chapter 1, exercise 2.
 * This program reads a distance in meters and displays the
 * equivalent English distance as a whole number of feet plus
 * a number of inches shown with two decimal places.  The total
 * number of inches is rounded to hundredths before it is split,
 * so that the inches displayed are always less than 12.
 */

#include <stdio.h>
#include <math.h>
#include "genlib.h"
#include "simpio.h"

/*
 * Constants
 * ---------
 * MetersPerInch -- Length of one inch in meters
 * InchesPerFoot -- Number of inches in a foot
 */

#define MetersPerInch 0.0254
#define InchesPerFoot 12

/* Main program */

int main(void)
{
    double meters, totalInches, inches;
    int feet;

    printf("This program converts meters to feet and inches.\n");
    printf("Enter distance in meters: ");
    meters = GetReal();
    if (meters < 0) Error("The distance must not be negative");
    totalInches = floor(meters / MetersPerInch * 100 + 0.5) / 100;
    feet = (int) (totalInches / InchesPerFoot);
    inches = totalInches - (double) feet * InchesPerFoot;
    printf("%g meters = %d ft %.2f in\n", meters, feet, inches);
    return 0;
}
