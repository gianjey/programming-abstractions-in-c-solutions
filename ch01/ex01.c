/*
 * File: ex01.c
 * ------------
 * Chapter 1, exercise 1.
 * This program reads a temperature in degrees Celsius and displays
 * the equivalent temperature in degrees Fahrenheit, using the
 * formula F = 9/5 C + 32.
 */

#include <stdio.h>
#include "genlib.h"
#include "simpio.h"

/* Private function prototypes */

static double CelsiusToFahrenheit(double c);

/* Main program */

int main(void)
{
    double celsius;

    printf("This program converts Celsius to Fahrenheit.\n");
    printf("Enter temperature in degrees Celsius: ");
    celsius = GetReal();
    printf("%g C = %g F\n", celsius, CelsiusToFahrenheit(celsius));
    return 0;
}

/*
 * Function: CelsiusToFahrenheit
 * Usage: f = CelsiusToFahrenheit(c);
 * ----------------------------------
 * Returns the Fahrenheit equivalent of the Celsius temperature c.
 * The constants are written as floating-point values so that the
 * division 9.0 / 5.0 is not truncated.
 */

static double CelsiusToFahrenheit(double c)
{
    return (9.0 / 5.0 * c + 32);
}
