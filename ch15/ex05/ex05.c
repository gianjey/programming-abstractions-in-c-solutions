/*
 * File: ex05.c
 * ------------
 * Chapter 15, exercise 5.
 * This program tests SetCompare and SetCmpFn, which are defined
 * in setcmp.c.  It compares a few pairs of integer sets and of
 * string sets, shows that mismatched sets are rejected, and
 * finally uses SetCmpFn as the comparison function of a set
 * whose elements are themselves sets.
 */

#include <stdio.h>
#include "genlib.h"
#include "exception.h"
#include "set.h"
#include "iterator.h"
#include "setcmp.h"

/* Private function prototypes */

static setADT IntSetFromArray(int array[], int n);
static setADT StringSetFromArray(string array[], int n);
static void PrintIntSet(setADT set);
static void PrintStringSet(setADT set);
static void ShowIntComparison(int a1[], int n1, int a2[], int n2);
static void ShowStringComparison(string a1[], int n1, string a2[], int n2);

/* Main program */

int main(void)
{
    int a23[] = { 2, 3 }, a012[] = { 0, 1, 2 };
    int a134[] = { 1, 3, 4 }, a123[] = { 1, 2, 3 }, a321[] = { 3, 2, 1 };
    int a5[] = { 5 }, am1[] = { -1 }, a124[] = { 1, 2, 4 };
    string sab[] = { "a", "b" }, sac[] = { "a", "c" }, sz[] = { "z" };
    string sba[] = { "b", "a" };
    setADT s1, s2, family, element;
    iteratorADT iterator;
    int count;

    printf("Integer sets:\n");
    ShowIntComparison(a23, 2, a012, 3);
    ShowIntComparison(a134, 3, a123, 3);
    ShowIntComparison(a123, 3, a321, 3);
    ShowIntComparison(a123, 3, a124, 3);
    ShowIntComparison(a5, 1, am1, 1);
    ShowIntComparison(a5, 0, am1, 0);
    ShowIntComparison(a5, 1, am1, 0);
    printf("String sets:\n");
    ShowStringComparison(sab, 2, sac, 2);
    ShowStringComparison(sz, 1, sab, 2);
    ShowStringComparison(sab, 2, sba, 2);
    ShowStringComparison(sac, 2, sab, 2);

    printf("Sets of different classes:\n");
    s1 = IntSetFromArray(a23, 2);
    s2 = StringSetFromArray(sab, 2);
    try {
        printf("  %d\n", SetCompare(s1, s2));
      except(ErrorException)
        printf("  Error: %s\n", (string) GetExceptionValue());
    } endtry
    FreeSet(s1);
    FreeSet(s2);

    printf("A set of sets ordered by SetCmpFn:\n  {");
    family = NewPtrSet(SetCmpFn);
    AddPtrElement(family, IntSetFromArray(a134, 3));
    AddPtrElement(family, IntSetFromArray(a012, 3));
    AddPtrElement(family, IntSetFromArray(a5, 1));
    AddPtrElement(family, IntSetFromArray(a23, 2));
    AddPtrElement(family, IntSetFromArray(a5, 0));
    AddPtrElement(family, IntSetFromArray(a123, 3));
    AddPtrElement(family, IntSetFromArray(a321, 3));
    AddPtrElement(family, IntSetFromArray(am1, 1));
    count = 0;
    iterator = NewIterator(family);
    while (StepIterator(iterator, &element)) {
        if (count++ > 0) printf(", ");
        PrintIntSet(element);
    }
    FreeIterator(iterator);
    printf("}\n");
    printf("  (%d elements: {3, 2, 1} was recognized as a duplicate"
           " of {1, 2, 3})\n", NElements(family));
    s1 = IntSetFromArray(a23, 2);
    printf("  {2, 3} is %san element\n",
           IsPtrElement(family, s1) ? "" : "not ");
    AddIntElement(s1, 4);
    printf("  {2, 3, 4} is %san element\n",
           IsPtrElement(family, s1) ? "" : "not ");
    return (0);
}

/*
 * Functions: IntSetFromArray, StringSetFromArray
 * Usage: set = IntSetFromArray(array, n);
 *        set = StringSetFromArray(array, n);
 * ----------------------------------------------
 * These functions create a set that contains the first n
 * elements of the array.
 */

static setADT IntSetFromArray(int array[], int n)
{
    setADT set;
    int i;

    set = NewIntSet();
    for (i = 0; i < n; i++) {
        AddIntElement(set, array[i]);
    }
    return (set);
}

static setADT StringSetFromArray(string array[], int n)
{
    setADT set;
    int i;

    set = NewPtrSet(StringCmpFn);
    for (i = 0; i < n; i++) {
        AddPtrElement(set, array[i]);
    }
    return (set);
}

/*
 * Functions: PrintIntSet, PrintStringSet
 * Usage: PrintIntSet(set);
 *        PrintStringSet(set);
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

/*
 * Functions: ShowIntComparison, ShowStringComparison
 * Usage: ShowIntComparison(a1, n1, a2, n2);
 *        ShowStringComparison(a1, n1, a2, n2);
 * --------------------------------------------------
 * These functions build two sets from the arrays, display them
 * and display the result of SetCompare, in both directions.
 */

static void ShowIntComparison(int a1[], int n1, int a2[], int n2)
{
    setADT s1, s2;

    s1 = IntSetFromArray(a1, n1);
    s2 = IntSetFromArray(a2, n2);
    printf("  SetCompare(");
    PrintIntSet(s1);
    printf(", ");
    PrintIntSet(s2);
    printf(") = %2d,  reversed = %2d\n",
           SetCompare(s1, s2), SetCompare(s2, s1));
    FreeSet(s1);
    FreeSet(s2);
}

static void ShowStringComparison(string a1[], int n1, string a2[], int n2)
{
    setADT s1, s2;

    s1 = StringSetFromArray(a1, n1);
    s2 = StringSetFromArray(a2, n2);
    printf("  SetCompare(");
    PrintStringSet(s1);
    printf(", ");
    PrintStringSet(s2);
    printf(") = %2d,  reversed = %2d\n",
           SetCompare(s1, s2), SetCompare(s2, s1));
    FreeSet(s1);
    FreeSet(s2);
}
