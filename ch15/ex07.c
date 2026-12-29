/*
 * File: ex07.c
 * ------------
 * Chapter 15, exercise 7.
 * This file implements AddArrayToSet(set, array, n), which adds
 * the first n elements of an array to a set and so makes it
 * easy to initialize a set whose elements are known when the
 * program is written.  The function works for both classes of
 * sets.  The test program builds a set of strings and two sets
 * of integers from arrays.
 *
 * The set and iterator packages in setlib/ follow the interfaces
 * of the book (set.h, iterator.h).
 */

#include <stdio.h>
#include "genlib.h"
#include "set.h"
#include "iterator.h"

/* Private function prototypes */

static void AddArrayToSet(setADT set, void *array, int n);
static void PrintIntSet(setADT set);
static void PrintStringSet(setADT set);

/* Main program */

int main(void)
{
    string articleArray[] = { "a", "an", "the" };
    int nArticles = sizeof articleArray / sizeof articleArray[0];
    setADT articleSet;
    int squareArray[] = { 49, 1, 25, 9, 36, 4, 16, 9, 1 };
    int nSquares = sizeof squareArray / sizeof squareArray[0];
    setADT squareSet;
    char vowelArray[] = "aeiou";
    int vowelCodes[5];
    setADT vowelSet;
    int i;

    articleSet = NewPtrSet(StringCmpFn);
    AddArrayToSet(articleSet, articleArray, nArticles);
    printf("articleSet = ");
    PrintStringSet(articleSet);
    printf("  (%d elements)\n", NElements(articleSet));

    squareSet = NewIntSet();
    AddArrayToSet(squareSet, squareArray, nSquares);
    printf("squareSet = ");
    PrintIntSet(squareSet);
    printf("  (%d elements from an array of %d)\n",
           NElements(squareSet), nSquares);

    AddArrayToSet(squareSet, squareArray, 0);
    printf("after adding 0 elements: %d elements\n", NElements(squareSet));

    /*
     * The array given to an integer set must be an array of int.
     * An array of characters, for example, has to be copied into
     * an array of int first.
     */
    for (i = 0; i < 5; i++) vowelCodes[i] = vowelArray[i];
    vowelSet = NewIntSet();
    AddArrayToSet(vowelSet, vowelCodes, 3);
    printf("first three vowels (character codes) = ");
    PrintIntSet(vowelSet);
    printf("\n");
    printf("'e' is %sin the set, 'u' is %sin the set\n",
           IsIntElement(vowelSet, 'e') ? "" : "not ",
           IsIntElement(vowelSet, 'u') ? "" : "not ");
    return (0);
}

/*
 * Function: AddArrayToSet
 * Usage: AddArrayToSet(set, array, n);
 * ------------------------------------
 * This function adds the first n elements of array to the set.
 * The parameter is declared as void * because the type of the
 * array depends on the class of the set: it must be an array of
 * int for an integer set and an array of pointers (an array of
 * strings, for instance) for a pointer set.  Elements of the
 * two kinds may have different sizes, so the address of element
 * i cannot be computed until the class is known.  The function
 * therefore converts the generic pointer to the right array
 * type first and lets the compiler do the address arithmetic.
 */

static void AddArrayToSet(setADT set, void *array, int n)
{
    int *intArray;
    void **ptrArray;
    int i;

    switch (GetSetClass(set)) {
      case IntSet:
        intArray = array;
        for (i = 0; i < n; i++) {
            AddIntElement(set, intArray[i]);
        }
        break;
      case PtrSet:
        ptrArray = array;
        for (i = 0; i < n; i++) {
            AddPtrElement(set, ptrArray[i]);
        }
        break;
    }
}

/*
 * Functions: PrintIntSet, PrintStringSet
 * --------------------------------------
 * These functions display a set in the usual notation.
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
