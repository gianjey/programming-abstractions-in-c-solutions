/*
 * File: ex06.c
 * ------------
 * Chapter 15, exercise 6.
 * This file implements PowerSet(s), which returns the set of
 * all the subsets of s.  The result is a pointer set whose
 * elements are sets; it is ordered by the function SetCmpFn of
 * exercise 5 (files ex05/setcmp.h and ex05/setcmp.c), so the
 * subsets come out by increasing size.  The test program shows
 * the power set of a set of strings, of a few integer sets and,
 * to check that sets can be nested further, of a power set.
 */

#include <stdio.h>
#include "genlib.h"
#include "set.h"
#include "iterator.h"
#include "setcmp.h"

/*
 * Type: elementT
 * --------------
 * A variable of this type can receive an element of a set of
 * either class from StepIterator.
 */

typedef union {
    int intRep;
    void *ptrRep;
} elementT;

/*
 * Type: printFnT
 * --------------
 * This is the class of functions that display a set.
 */

typedef void (*printFnT)(setADT set);

/* Private function prototypes */

static setADT PowerSet(setADT s);
static setADT NewSetLike(setADT s);
static setADT CopyWithElement(setADT s, elementT *ep);
static void PrintIntSet(setADT set);
static void PrintStringSet(setADT set);
static void PrintSetOfIntSets(setADT set);
static void PrintSetOfSets(setADT set, printFnT printFn);

/* Main program */

int main(void)
{
    setADT letters, numbers, power, power2;
    string letterArray[] = { "a", "b", "c" };
    int i, n;

    letters = NewPtrSet(StringCmpFn);
    for (i = 0; i < 3; i++) AddPtrElement(letters, letterArray[i]);
    power = PowerSet(letters);
    printf("PowerSet(");
    PrintStringSet(letters);
    printf(") =\n  ");
    PrintSetOfSets(power, PrintStringSet);
    printf("\n  (number of elements: %d)\n", NElements(power));

    numbers = NewIntSet();
    for (n = 0; n <= 4; n++) {
        power = PowerSet(numbers);
        printf("PowerSet(");
        PrintIntSet(numbers);
        printf(") =\n  ");
        PrintSetOfSets(power, PrintIntSet);
        printf("\n  (number of elements: %d)\n", NElements(power));
        AddIntElement(numbers, 10 * (n + 1));
    }

    numbers = NewIntSet();
    AddIntElement(numbers, 1);
    AddIntElement(numbers, 2);
    power = PowerSet(numbers);
    power2 = PowerSet(power);
    printf("PowerSet(PowerSet({1, 2})) =\n  ");
    PrintSetOfSets(power2, PrintSetOfIntSets);
    printf("\n  (number of elements: %d)\n", NElements(power2));

    numbers = NewIntSet();
    for (i = 1; i <= 12; i++) AddIntElement(numbers, i);
    power = PowerSet(numbers);
    printf("The power set of {1, 2, ..., 12} has %d elements.\n",
           NElements(power));
    return (0);
}

/*
 * Function: PowerSet
 * Usage: power = PowerSet(s);
 * ---------------------------
 * This function returns the power set of s, which may be an
 * integer set or a pointer set.  The result is a new pointer
 * set that uses SetCmpFn as its comparison function; each of
 * its elements is a new set of the same class (and with the
 * same comparison function) as s.  The set s is not changed.
 *
 * The function starts from the power set of the empty set,
 * which has the empty set as its only element, and then takes
 * the elements of s one at a time.  If P is the power set of
 * the elements seen so far and x is the next element, the
 * subsets of the larger set are those in P (the ones without x)
 * plus a copy of each of them with x added.  Every step doubles
 * the number of subsets, which gives the expected total of 2^N.
 * The inner loop relies on the fact that an iterator works on a
 * snapshot: the subsets added during the loop are not visited.
 */

static setADT PowerSet(setADT s)
{
    setADT power, subset;
    iteratorADT elementIterator, subsetIterator;
    elementT element;

    power = NewPtrSet(SetCmpFn);
    AddPtrElement(power, NewSetLike(s));
    elementIterator = NewIterator(s);
    while (StepIterator(elementIterator, &element)) {
        subsetIterator = NewIterator(power);
        while (StepIterator(subsetIterator, &subset)) {
            AddPtrElement(power, CopyWithElement(subset, &element));
        }
        FreeIterator(subsetIterator);
    }
    FreeIterator(elementIterator);
    return (power);
}

/*
 * Function: NewSetLike
 * Usage: set = NewSetLike(s);
 * ---------------------------
 * This function returns a new empty set with the same class and
 * the same comparison function as s.
 */

static setADT NewSetLike(setADT s)
{
    if (GetSetClass(s) == IntSet) return (NewIntSet());
    return (NewPtrSet(GetCompareFunction(s)));
}

/*
 * Function: CopyWithElement
 * Usage: set = CopyWithElement(s, &element);
 * ------------------------------------------
 * This function returns a new set that contains the elements of
 * s and the element stored in the union at address ep, which
 * must be of the type that matches the class of s.
 */

static setADT CopyWithElement(setADT s, elementT *ep)
{
    setADT single, result;

    single = NewSetLike(s);
    if (GetSetClass(s) == IntSet) {
        AddIntElement(single, ep->intRep);
    } else {
        AddPtrElement(single, ep->ptrRep);
    }
    result = Union(s, single);
    FreeSet(single);
    return (result);
}

/*
 * Functions: PrintIntSet, PrintStringSet, PrintSetOfIntSets
 * ---------------------------------------------------------
 * These functions display a set of integers, a set of strings
 * and a set of integer sets in the usual notation.
 */

static void PrintIntSet(setADT set)
{
    iteratorADT iterator;
    int element, count;

    printf("{");
    count = 0;
    iterator = NewIterator(set);
    while (StepIterator(iterator, &element)) {
        if (count++ > 0) printf(", ");
        printf("%d", element);
    }
    FreeIterator(iterator);
    printf("}");
}

static void PrintStringSet(setADT set)
{
    iteratorADT iterator;
    string element;
    int count;

    printf("{");
    count = 0;
    iterator = NewIterator(set);
    while (StepIterator(iterator, &element)) {
        if (count++ > 0) printf(", ");
        printf("%s", element);
    }
    FreeIterator(iterator);
    printf("}");
}

static void PrintSetOfIntSets(setADT set)
{
    PrintSetOfSets(set, PrintIntSet);
}

/*
 * Function: PrintSetOfSets
 * Usage: PrintSetOfSets(set, printFn);
 * ------------------------------------
 * This function displays a set whose elements are sets, calling
 * printFn to display each element.
 */

static void PrintSetOfSets(setADT set, printFnT printFn)
{
    iteratorADT iterator;
    setADT element;
    int count;

    printf("{");
    count = 0;
    iterator = NewIterator(set);
    while (StepIterator(iterator, &element)) {
        if (count++ > 0) printf(", ");
        printFn(element);
    }
    FreeIterator(iterator);
    printf("}");
}
