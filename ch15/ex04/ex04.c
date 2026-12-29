/*
 * File: ex04.c
 * ------------
 * Chapter 15, exercise 4.
 * This program tests the implementation of the set.h interface
 * that represents a set as a sorted linked list (the file set.c
 * in this folder).  It runs the test suite in setlib/settest.c,
 * which only uses the functions of set.h and iterator.h, and
 * then prints a small example.
 */

#include <stdio.h>
#include "genlib.h"
#include "set.h"
#include "iterator.h"
#include "settest.h"

/* Private function prototypes */

static void PrintIntSet(string label, setADT set);

/* Main program */

int main(void)
{
    setADT odds, primes, result;
    int primeArray[] = { 7, 2, 5, 3 };
    int failures, i;

    printf("Testing set.c (sorted linked lists)\n");
    failures = TestSetPackage();
    if (failures == 0) {
        printf("All tests passed.\n");
    } else {
        printf("%d checks failed.\n", failures);
    }
    odds = NewIntSet();
    primes = NewIntSet();
    for (i = 9; i >= 1; i -= 2) AddIntElement(odds, i);
    for (i = 0; i < 4; i++) AddIntElement(primes, primeArray[i]);
    printf("\nExample:\n");
    PrintIntSet("odds", odds);
    PrintIntSet("primes", primes);
    result = Union(odds, primes);
    PrintIntSet("Union(odds, primes)", result);
    FreeSet(result);
    result = Intersection(odds, primes);
    PrintIntSet("Intersection(odds, primes)", result);
    FreeSet(result);
    result = SetDifference(odds, primes);
    PrintIntSet("SetDifference(odds, primes)", result);
    FreeSet(result);
    FreeSet(odds);
    FreeSet(primes);
    return ((failures == 0) ? 0 : 1);
}

/*
 * Function: PrintIntSet
 * Usage: PrintIntSet(label, set);
 * -------------------------------
 * This function displays a line with the label and the elements
 * of the integer set.
 */

static void PrintIntSet(string label, setADT set)
{
    iteratorADT iterator;
    int element, count;

    printf("%s = {", label);
    count = 0;
    iterator = NewIterator(set);
    while (StepIterator(iterator, &element)) {
        if (count++ > 0) printf(", ");
        printf("%d", element);
    }
    FreeIterator(iterator);
    printf("}\n");
}
