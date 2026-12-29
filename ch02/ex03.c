/*
 * File: ex03.c
 * ------------
 * Chapter 2, programming exercise 3.
 * The exercise asks for a variant of the gymnastics judging program
 * of Figure 2-2 in which one highest and one lowest score are left
 * out of the average.  The program keeps the dialogue of the book's
 * sample run (the same prompts and the same result line) so that
 * the two can be compared, but the code is written for this
 * repository: the panel of judges is a record that holds the marks
 * together with their number, and the functions that fill it and
 * compute the result are organized differently from the book's.
 * At least three judges are required, since two marks are dropped.
 */

#include <stdio.h>
#include "genlib.h"
#include "simpio.h"

/*
 * Constants
 * ---------
 * SmallestPanel -- Fewest judges for which a result exists
 * LargestPanel  -- Most judges the program has room for
 * LowestMark    -- Lower limit of a legal score
 * HighestMark   -- Upper limit of a legal score
 */

#define SmallestPanel   3
#define LargestPanel  100
#define LowestMark      0.0
#define HighestMark    10.0

/*
 * Type: panelT
 * ------------
 * The marks awarded by a panel of judges: marks[0] to
 * marks[size - 1] are in use, in the order in which the judges
 * were asked.
 */

typedef struct {
    double marks[LargestPanel];
    int size;
} panelT;

/* Private function prototypes */

static int AskPanelSize(void);
static void CollectMarks(panelT *panel, int size);
static double AskMark(int seat);
static bool IsLegalMark(double mark);
static double TrimmedMean(double array[], int n);

/* Main program */

int main(void)
{
    static panelT panel;

    CollectMarks(&panel, AskPanelSize());
    printf("The average score is %.2f\n",
           TrimmedMean(panel.marks, panel.size));
    return 0;
}

/*
 * Function: AskPanelSize
 * Usage: size = AskPanelSize();
 * -----------------------------
 * Asks how many judges there are and returns the answer.  The
 * program stops with an error message if the number is larger
 * than the panel record can hold or too small for a result to be
 * computed.
 */

static int AskPanelSize(void)
{
    int size;

    printf("Enter number of judges: ");
    size = GetInteger();
    if (size > LargestPanel) {
        Error("A panel has room for %d judges at most", LargestPanel);
    }
    if (size < SmallestPanel) {
        Error("At least %d judges are needed", SmallestPanel);
    }
    return (size);
}

/*
 * Function: CollectMarks
 * Usage: CollectMarks(&panel, size);
 * ----------------------------------
 * Records in the panel the marks of size judges, asking for them
 * in order.  In the dialogue the judges are numbered from 1.
 */

static void CollectMarks(panelT *panel, int size)
{
    int seat;

    panel->size = 0;
    for (seat = 1; seat <= size; seat++) {
        panel->marks[panel->size++] = AskMark(seat);
    }
}

/*
 * Function: AskMark
 * Usage: mark = AskMark(seat);
 * ----------------------------
 * Asks for the mark of the judge with the given number, as many
 * times as it takes to obtain a legal one, and returns it.
 */

static double AskMark(int seat)
{
    double mark;
    bool accepted;

    do {
        printf("Score for judge #%d: ", seat);
        mark = GetReal();
        accepted = IsLegalMark(mark);
        if (!accepted) printf("That score is out of range.  Try again.\n");
    } while (!accepted);
    return (mark);
}

/*
 * Function: IsLegalMark
 * Usage: if (IsLegalMark(mark)) . . .
 * -----------------------------------
 * Returns TRUE if the mark lies between LowestMark and HighestMark,
 * limits included.
 */

static bool IsLegalMark(double mark)
{
    return (mark >= LowestMark && mark <= HighestMark);
}

/*
 * Function: TrimmedMean
 * Usage: average = TrimmedMean(array, n);
 * ---------------------------------------
 * Returns the mean of the n values in the array after leaving out
 * the highest and the lowest one.  The function adds up all the
 * values while keeping track of the extremes, then subtracts the
 * two extremes from the total.  If the highest (or lowest) value
 * occurs several times, only one copy is discarded.  The array must
 * contain at least three values.
 */

static double TrimmedMean(double array[], int n)
{
    int i;
    double total, lowest, highest;

    if (n < 3) Error("TrimmedMean: at least three values are needed");
    total = lowest = highest = array[0];
    for (i = 1; i < n; i++) {
        total += array[i];
        if (array[i] < lowest) lowest = array[i];
        if (array[i] > highest) highest = array[i];
    }
    return ((total - lowest - highest) / (n - 2));
}
