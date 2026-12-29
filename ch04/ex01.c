/*
 * File: ex01.c
 * ------------
 * Chapter 4, programming exercise 1.
 * This program computes the number of cannonballs in a square
 * pyramid of a given height.  The function Cannonball is purely
 * recursive: it uses no iterative constructs.
 */

#include <stdio.h>
#include "genlib.h"
#include "simpio.h"

/* Private function prototypes */

static int Cannonball(int height);

/* Main program */

int main(void)
{
    int height;

    printf("This program counts the cannonballs in a pyramid.\n");
    printf("Height of the pyramid: ");
    height = GetInteger();
    if (height < 0) Error("The height must not be negative");
    printf("Cannonball(%d) = %d\n", height, Cannonball(height));
    return 0;
}

/*
 * Function: Cannonball
 * Usage: n = Cannonball(height);
 * ------------------------------
 * Returns the number of cannonballs in a pyramid with the given
 * number of layers.  A pyramid of height 0 is empty.  Otherwise,
 * the bottom layer is a square with height * height balls and it
 * supports a pyramid whose height is one less.
 */

static int Cannonball(int height)
{
    if (height == 0) {
        return (0);
    } else {
        return (height * height + Cannonball(height - 1));
    }
}
