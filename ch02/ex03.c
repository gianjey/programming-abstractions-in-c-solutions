/*
 * File: ex03.c
 * ------------
 * Chapter 2, programming exercise 3.
 * A variant of the gymnastics judging program of Figure 2-2 (the
 * structure and the function names follow the book's gymjudge.c):
 * the scores of the judges are read into an array, and the average
 * is computed after discarding one highest and one lowest score.
 * At least three judges are therefore required.
 */

#include <stdio.h>
#include "genlib.h"
#include "simpio.h"

/* Constants */

#define MaxJudges 100
#define MinJudges   3
#define MinScore    0.0
#define MaxScore   10.0

/* Private function prototypes */

static void ReadAllScores(double scores[], int nJudges);
static double GetScore(int judge);
static double TrimmedMean(double array[], int n);

/* Main program */

int main(void)
{
    double scores[MaxJudges];
    int nJudges;

    printf("Enter number of judges: ");
    nJudges = GetInteger();
    if (nJudges > MaxJudges) Error("Too many judges");
    if (nJudges < MinJudges) {
        Error("At least %d judges are needed", MinJudges);
    }
    ReadAllScores(scores, nJudges);
    printf("The average score is %.2f\n", TrimmedMean(scores, nJudges));
    return 0;
}

/*
 * Function: ReadAllScores
 * Usage: ReadAllScores(scores, nJudges);
 * --------------------------------------
 * Reads one score for each judge into the array scores, whose
 * allocated size must be at least nJudges.
 */

static void ReadAllScores(double scores[], int nJudges)
{
    int i;

    for (i = 0; i < nJudges; i++) {
        scores[i] = GetScore(i);
    }
}

/*
 * Function: GetScore
 * Usage: score = GetScore(judge);
 * -------------------------------
 * Reads the score of one judge, asking again until the value lies
 * between MinScore and MaxScore.  Judges are numbered from 0
 * internally and from 1 in the prompt.
 */

static double GetScore(int judge)
{
    double score;

    while (TRUE) {
        printf("Score for judge #%d: ", judge + 1);
        score = GetReal();
        if (score >= MinScore && score <= MaxScore) break;
        printf("That score is out of range.  Try again.\n");
    }
    return (score);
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
