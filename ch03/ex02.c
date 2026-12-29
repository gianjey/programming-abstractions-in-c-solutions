/*
 * File: ex02.c
 * ------------
 * Chapter 3, programming exercise 2.
 * This program simulates flipping a coin until a given number of
 * consecutive heads (three) has come up, showing each flip, and
 * then reports how many flips were needed.
 */

#include <stdio.h>
#include "genlib.h"
#include "random.h"

/*
 * Constant: HeadsNeeded
 * ---------------------
 * The length of the run of heads that ends the simulation.
 */

#define HeadsNeeded 3

/* Main program */

int main(void)
{
    int nFlips, nHeads;

    Randomize();
    nFlips = nHeads = 0;
    while (nHeads < HeadsNeeded) {
        nFlips++;
        if (RandomChance(0.50)) {
            printf("heads\n");
            nHeads++;
        } else {
            printf("tails\n");
            nHeads = 0;
        }
    }
    printf("It took %d flips to get %d consecutive heads.\n",
           nFlips, HeadsNeeded);
    return 0;
}
