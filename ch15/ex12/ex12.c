/*
 * File: ex12.c
 * ------------
 * Chapter 15, exercise 12.
 * This program tests the characteristic vectors of cvector.c,
 * and in particular the functions CVectorIntersection and
 * CVectorDifference.  It shows the three operations on two
 * small sets and then compares them, bit by bit, with the
 * definitions of the operations on many random sets.
 */

#include <stdio.h>
#include "genlib.h"
#include "random.h"
#include "exception.h"
#include "cvector.h"

/*
 * Constant: NTrials
 * -----------------
 * This is the number of pairs of random sets that are tested.
 */

#define NTrials 500

/* Private function prototypes */

static cVectorADT CVectorFromArray(int array[], int n);
static cVectorADT RandomCVector(double probability);
static void PrintCVector(string label, cVectorADT cv);
static int RandomTest(void);

/* Main program */

int main(void)
{
    int oddArray[] = { 1, 3, 5, 7, 9, 31, 32, 63, 64, 255 };
    int primeArray[] = { 2, 3, 5, 7, 31, 127, 255 };
    cVectorADT odds, primes, result;
    int errors;

    odds = CVectorFromArray(oddArray, sizeof oddArray / sizeof (int));
    primes = CVectorFromArray(primeArray, sizeof primeArray / sizeof (int));
    PrintCVector("cv1", odds);
    PrintCVector("cv2", primes);
    result = CVectorUnion(odds, primes);
    PrintCVector("CVectorUnion(cv1, cv2)", result);
    FreeCVector(result);
    result = CVectorIntersection(odds, primes);
    PrintCVector("CVectorIntersection(cv1, cv2)", result);
    FreeCVector(result);
    result = CVectorDifference(odds, primes);
    PrintCVector("CVectorDifference(cv1, cv2)", result);
    FreeCVector(result);
    result = CVectorDifference(primes, odds);
    PrintCVector("CVectorDifference(cv2, cv1)", result);
    FreeCVector(result);
    PrintCVector("cv1 after the operations", odds);

    errors = RandomTest();
    printf("\nRandom test, %d pairs of sets, %d elements checked for"
           " each operation: %d errors\n", NTrials, RangeSize, errors);

    printf("Out of range: ");
    try {
        CVectorSet(odds, RangeSize);
        printf("NOT DETECTED\n");
      except(ErrorException)
        printf("Error: %s\n", (string) GetExceptionValue());
    } endtry
    FreeCVector(odds);
    FreeCVector(primes);
    return ((errors == 0) ? 0 : 1);
}

/*
 * Function: CVectorFromArray
 * Usage: cv = CVectorFromArray(array, n);
 * ---------------------------------------
 * This function returns the characteristic vector of the set
 * that contains the first n elements of the array.
 */

static cVectorADT CVectorFromArray(int array[], int n)
{
    cVectorADT cv;
    int i;

    cv = NewCVector();
    for (i = 0; i < n; i++) {
        CVectorSet(cv, array[i]);
    }
    return (cv);
}

/*
 * Function: RandomCVector
 * Usage: cv = RandomCVector(probability);
 * ---------------------------------------
 * This function returns a vector in which each bit is 1 with
 * the given probability.
 */

static cVectorADT RandomCVector(double probability)
{
    cVectorADT cv;
    int k;

    cv = NewCVector();
    for (k = 0; k < RangeSize; k++) {
        if (RandomChance(probability)) CVectorSet(cv, k);
    }
    return (cv);
}

/*
 * Function: PrintCVector
 * Usage: PrintCVector(label, cv);
 * -------------------------------
 * This function displays the label and the set represented by
 * the vector.
 */

static void PrintCVector(string label, cVectorADT cv)
{
    int k, count;

    printf("%s = {", label);
    count = 0;
    for (k = 0; k < RangeSize; k++) {
        if (CVectorTest(cv, k)) {
            if (count++ > 0) printf(", ");
            printf("%d", k);
        }
    }
    printf("}\n");
}

/*
 * Function: RandomTest
 * Usage: errors = RandomTest();
 * -----------------------------
 * This function builds NTrials pairs of random vectors, of
 * varying density, and checks every bit of their union,
 * intersection and difference against the logical definition
 * of the operation.  It also checks that the arguments are not
 * modified and that clearing a bit works.  The result is the
 * number of discrepancies.
 */

static int RandomTest(void)
{
    cVectorADT cv1, cv2, copy1, copy2, u, n, d;
    int trial, k, errors;
    bool b1, b2;

    errors = 0;
    for (trial = 0; trial < NTrials; trial++) {
        cv1 = RandomCVector(RandomReal(0, 1));
        cv2 = RandomCVector(RandomReal(0, 1));
        copy1 = NewCVector();
        copy2 = NewCVector();
        for (k = 0; k < RangeSize; k++) {
            if (CVectorTest(cv1, k)) CVectorSet(copy1, k);
            CVectorSet(copy2, k);
            if (!CVectorTest(cv2, k)) CVectorClear(copy2, k);
        }
        u = CVectorUnion(cv1, cv2);
        n = CVectorIntersection(cv1, cv2);
        d = CVectorDifference(cv1, cv2);
        for (k = 0; k < RangeSize; k++) {
            b1 = CVectorTest(copy1, k);
            b2 = CVectorTest(copy2, k);
            if (CVectorTest(cv1, k) != b1) errors++;
            if (CVectorTest(cv2, k) != b2) errors++;
            if (CVectorTest(u, k) != (b1 || b2)) errors++;
            if (CVectorTest(n, k) != (b1 && b2)) errors++;
            if (CVectorTest(d, k) != (b1 && !b2)) errors++;
        }
        FreeCVector(cv1);
        FreeCVector(cv2);
        FreeCVector(copy1);
        FreeCVector(copy2);
        FreeCVector(u);
        FreeCVector(n);
        FreeCVector(d);
    }
    return (errors);
}
