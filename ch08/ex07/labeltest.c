/*
 * File: labeltest.c
 * -----------------
 * Chapter 8, programming exercise 7 (test program).
 *
 * This program exercises the labelgen.h interface with two
 * generators that are active at the same time, one for figure
 * numbers that start at 1 and one for point names that start at 0.
 * It reproduces the sample run shown in the exercise: the figure
 * numbers continue from 4 after five point names have been
 * generated, which shows that the two sequences are independent.
 */

#include <stdio.h>
#include "genlib.h"
#include "labelgen.h"

/* Private function prototypes */

static void DisplayLabels(string title, labelGeneratorADT generator, int n);

/* Main program */

int main(void)
{
    labelGeneratorADT figureNumbers, pointNumbers;

    figureNumbers = NewLabelGenerator("Figure ", 1);
    pointNumbers = NewLabelGenerator("P", 0);
    DisplayLabels("Figure numbers: ", figureNumbers, 3);
    DisplayLabels("Point numbers:  ", pointNumbers, 5);
    DisplayLabels("More figures:   ", figureNumbers, 3);
    FreeLabelGenerator(figureNumbers);
    FreeLabelGenerator(pointNumbers);
    return (0);
}

/*
 * Function: DisplayLabels
 * Usage: DisplayLabels(title, generator, n);
 * ------------------------------------------
 * Displays the title followed by the next n labels of the
 * generator, separated by commas, on one line.
 */

static void DisplayLabels(string title, labelGeneratorADT generator, int n)
{
    string label;
    int i;

    printf("%s", title);
    for (i = 0; i < n; i++) {
        if (i > 0) printf(", ");
        label = GetNextLabel(generator);
        printf("%s", label);
        FreeBlock(label);
    }
    printf("\n");
}
