/*
 * File: ex14.c
 * ------------
 * Chapter 7, programming exercise 14.
 * This program implements the function MajorityElement, which
 * returns the value that occupies more than half of the positions
 * in an integer array, or the constant NoMajorityElement if there
 * is no such value.  The function runs in O(N) time, uses O(1)
 * additional space (two integer variables and a loop index; no
 * arrays and no recursion), and does not change the array.
 *
 * The main program lets the user type in arrays to try, after
 * checking the function against a straightforward quadratic
 * implementation on a large number of random arrays.
 */

#include <stdio.h>
#include "genlib.h"
#include "simpio.h"
#include "random.h"

/*
 * Constants
 * ---------
 * NoMajorityElement -- Result when no majority element exists; the
 *                      elements of the array must be nonnegative,
 *                      so this value cannot appear in it
 * Sentinel          -- Value that ends the input of an array
 * MaxElements       -- Maximum size of an array typed by the user
 * NTrials           -- Number of random arrays in the self-test
 */

#define NoMajorityElement (-1)
#define Sentinel          (-1)
#define MaxElements       100
#define NTrials           20000

/* Function prototypes */

int MajorityElement(int array[], int n);
static int SlowMajorityElement(int array[], int n);
static void RunRandomTests(void);

/* Main program */

int main(void)
{
    int array[MaxElements];
    int n, value, result;

    RunRandomTests();
    printf("Enter nonnegative integers, one per line (%d to stop).\n",
           Sentinel);
    n = 0;
    while (TRUE) {
        printf(" ? ");
        value = GetInteger();
        if (value == Sentinel) break;
        if (value < 0) {
            printf("Values must not be negative.\n");
        } else if (n == MaxElements) {
            printf("Too many values.\n");
        } else {
            array[n++] = value;
        }
    }
    result = MajorityElement(array, n);
    if (result == NoMajorityElement) {
        printf("There is no majority element.\n");
    } else {
        printf("The majority element is %d.\n", result);
    }
    return (0);
}

/*
 * Function: MajorityElement
 * Usage: value = MajorityElement(array, n);
 * -----------------------------------------
 * This function returns the value that appears in more than half
 * of the n positions of array, or NoMajorityElement if no value
 * does.  The elements must be nonnegative.
 *
 * The function makes two passes over the array.  The first pass
 * keeps a candidate value and a counter.  Each element equal to
 * the candidate adds one to the counter; each different element
 * subtracts one; and when the counter is zero the next element
 * becomes the new candidate.  Subtracting one amounts to pairing
 * off an occurrence of the candidate with an element of a
 * different value and discarding both.  Every such pair contains
 * at most one occurrence of any particular value, so a value that
 * fills more than half of the array cannot be used up by the
 * pairings: if a majority element exists, it must be the candidate
 * left at the end.
 *
 * The converse is not true (the first pass produces a candidate
 * even when there is no majority), so the second pass counts how
 * many times the candidate actually occurs.
 */

int MajorityElement(int array[], int n)
{
    int i, candidate, count;

    candidate = NoMajorityElement;
    count = 0;
    for (i = 0; i < n; i++) {
        if (count == 0) {
            candidate = array[i];
            count = 1;
        } else if (array[i] == candidate) {
            count++;
        } else {
            count--;
        }
    }
    count = 0;
    for (i = 0; i < n; i++) {
        if (array[i] == candidate) count++;
    }
    if (count > n / 2) return (candidate);
    return (NoMajorityElement);
}

/*
 * Function: SlowMajorityElement
 * Usage: value = SlowMajorityElement(array, n);
 * ---------------------------------------------
 * This function computes the same result as MajorityElement by
 * counting the occurrences of every element, which takes O(N^2)
 * time.  It is used only to check the fast version.
 */

static int SlowMajorityElement(int array[], int n)
{
    int i, j, count;

    for (i = 0; i < n; i++) {
        count = 0;
        for (j = 0; j < n; j++) {
            if (array[j] == array[i]) count++;
        }
        if (count > n / 2) return (array[i]);
    }
    return (NoMajorityElement);
}

/*
 * Function: RunRandomTests
 * Usage: RunRandomTests();
 * ------------------------
 * This function compares MajorityElement with SlowMajorityElement
 * on NTrials random arrays of 0 to 20 elements.  The values come
 * from a range of one to four different values, so that arrays
 * with and without a majority element are both common.  The
 * function also checks that the array is left unchanged.
 */

static void RunRandomTests(void)
{
    int array[20], copy[20];
    int trial, i, n, range, result, failures, withMajority;

    Randomize();
    failures = withMajority = 0;
    for (trial = 0; trial < NTrials; trial++) {
        n = RandomInteger(0, 20);
        range = RandomInteger(0, 3);
        for (i = 0; i < n; i++) {
            array[i] = copy[i] = RandomInteger(0, range);
        }
        result = MajorityElement(array, n);
        if (result != SlowMajorityElement(array, n)) failures++;
        if (result != NoMajorityElement) withMajority++;
        for (i = 0; i < n; i++) {
            if (array[i] != copy[i]) failures++;
        }
    }
    printf("Random tests: %d arrays (%d with a majority element),",
           NTrials, withMajority);
    printf(" %d failures.\n", failures);
}
