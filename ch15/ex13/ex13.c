/*
 * File: ex13.c
 * ------------
 * Chapter 15, exercise 13.
 * This program tests the hybrid implementation of the set.h
 * interface (the file set.c in this folder).  It first runs the
 * test suite in setlib/settest.c, which looks at the package
 * only through set.h and therefore checks that the change of
 * representation is invisible.  Then, with the help of the
 * function declared in setpriv.h, it checks that integer sets
 * do change representation at the right moment.
 */

#include <stdio.h>
#include "genlib.h"
#include "set.h"
#include "iterator.h"
#include "settest.h"
#include "setpriv.h"

/* Private data: number of failed checks */

static int failures = 0;

/* Private function prototypes */

static void Check(bool condition, string what);
static string Representation(setADT set);
static void PrintIntSet(string label, setADT set);
static setADT IntSetFromArray(int array[], int n);
static bool HasElements(setADT set, int array[], int n);

/* Main program */

int main(void)
{
    setADT set, small1, small2, big, result, strings;
    int a1[] = { 3, 0, 255, 77 }, a2[] = { 77, 4, 255 };
    int a3[] = { 5, 77, 1000, -3 };
    int u12[] = { 0, 3, 4, 77, 255 }, i12[] = { 77, 255 }, d12[] = { 0, 3 };
    int u13[] = { -3, 0, 3, 5, 77, 255, 1000 }, i13[] = { 77 };
    int d13[] = { 0, 3, 255 }, d31[] = { -3, 5, 1000 };
    int before[] = { 0, 3, 77, 255 }, after[] = { 0, 3, 77, 255, 256 };
    int i;

    printf("Testing set.c (hybrid: characteristic vector or tree)\n");
    failures = TestSetPackage();

    printf("\nRepresentation of integer sets:\n");
    set = NewIntSet();
    Check(SetUsesCVector(set), "a new integer set is a vector");
    for (i = 0; i < 4; i++) AddIntElement(set, a1[i]);
    Check(SetUsesCVector(set), "elements 0..255 keep the vector");
    Check(NElements(set) == 4 && HasElements(set, before, 4),
          "contents before the conversion");
    PrintIntSet("  set", set);
    Check(!IsIntElement(set, 256) && !IsIntElement(set, -1),
          "testing an out-of-range value");
    DeleteIntElement(set, 5000);
    Check(SetUsesCVector(set) && NElements(set) == 4,
          "testing or deleting an out-of-range value changes nothing");
    printf("  AddIntElement(set, 256)\n");
    AddIntElement(set, 256);
    Check(!SetUsesCVector(set), "adding 256 converts the set to a tree");
    Check(NElements(set) == 5 && HasElements(set, after, 5),
          "the conversion preserves the elements");
    PrintIntSet("  set", set);
    DeleteIntElement(set, 256);
    DeleteIntElement(set, 3);
    AddIntElement(set, 3);
    Check(!SetUsesCVector(set) && HasElements(set, before, 4),
          "a converted set keeps working as a tree");
    FreeSet(set);

    set = NewIntSet();
    AddIntElement(set, -1);
    Check(!SetUsesCVector(set) && NElements(set) == 1
          && IsIntElement(set, -1), "a negative first element converts");
    FreeSet(set);

    printf("\nOperations on sets with different representations:\n");
    small1 = IntSetFromArray(a1, 4);
    small2 = IntSetFromArray(a2, 3);
    big = IntSetFromArray(a3, 4);
    PrintIntSet("  s1", small1);
    PrintIntSet("  s2", small2);
    PrintIntSet("  s3", big);
    Check(SetUsesCVector(small1) && SetUsesCVector(small2)
          && !SetUsesCVector(big), "s1 and s2 are vectors, s3 is a tree");

    result = Union(small1, small2);
    PrintIntSet("  Union(s1, s2)", result);
    Check(SetUsesCVector(result) && HasElements(result, u12, 5),
          "union of two vectors");
    FreeSet(result);
    result = Intersection(small1, small2);
    Check(SetUsesCVector(result) && HasElements(result, i12, 2),
          "intersection of two vectors");
    FreeSet(result);
    result = SetDifference(small1, small2);
    Check(SetUsesCVector(result) && HasElements(result, d12, 2),
          "difference of two vectors");
    FreeSet(result);

    result = Union(small1, big);
    PrintIntSet("  Union(s1, s3)", result);
    Check(!SetUsesCVector(result) && HasElements(result, u13, 7),
          "union of a vector and a tree");
    FreeSet(result);
    result = Union(big, small1);
    Check(!SetUsesCVector(result) && HasElements(result, u13, 7),
          "union of a tree and a vector");
    FreeSet(result);
    result = Intersection(small1, big);
    PrintIntSet("  Intersection(s1, s3)", result);
    Check(HasElements(result, i13, 1), "intersection of vector and tree");
    FreeSet(result);
    result = Intersection(big, small1);
    PrintIntSet("  Intersection(s3, s1)", result);
    Check(SetUsesCVector(result) && HasElements(result, i13, 1),
          "intersection of tree and vector fits in a vector");
    FreeSet(result);
    result = SetDifference(small1, big);
    Check(HasElements(result, d13, 3), "difference vector - tree");
    FreeSet(result);
    result = SetDifference(big, small1);
    PrintIntSet("  SetDifference(s3, s1)", result);
    Check(!SetUsesCVector(result) && HasElements(result, d31, 3),
          "difference tree - vector");
    FreeSet(result);

    result = IntSetFromArray(i13, 1);
    Check(IsSubset(result, small1) && IsSubset(result, big)
          && !IsSubset(big, small1) && !IsSubset(small1, big)
          && !IsSubset(small1, small2), "IsSubset with mixed forms");
    AddIntElement(result, 1000);
    DeleteIntElement(result, 1000);
    set = IntSetFromArray(i13, 1);
    Check(!SetUsesCVector(result) && SetUsesCVector(set)
          && SetEqual(result, set) && SetEqual(set, result),
          "a tree and a vector with the same elements are equal");
    FreeSet(result);
    FreeSet(set);

    strings = NewPtrSet(StringCmpFn);
    AddPtrElement(strings, "x");
    Check(!SetUsesCVector(strings), "a pointer set is always a tree");
    FreeSet(strings);
    FreeSet(small1);
    FreeSet(small2);
    FreeSet(big);

    if (failures == 0) {
        printf("\nAll tests passed.\n");
    } else {
        printf("\n%d checks failed.\n", failures);
    }
    return ((failures == 0) ? 0 : 1);
}

/*
 * Function: Check
 * Usage: Check(condition, what);
 * ------------------------------
 * This function prints the outcome of one check and counts the
 * failures.
 */

static void Check(bool condition, string what)
{
    printf("%-6s %s\n", condition ? "ok" : "FAILED", what);
    if (!condition) failures++;
}

/*
 * Function: Representation
 * Usage: str = Representation(set);
 * ---------------------------------
 * This function returns the name of the current representation
 * of the set.
 */

static string Representation(setADT set)
{
    return (SetUsesCVector(set) ? "vector" : "tree");
}

/*
 * Function: PrintIntSet
 * Usage: PrintIntSet(label, set);
 * -------------------------------
 * This function displays a line with the label, the elements of
 * the integer set and its representation.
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
    printf("}  [%s]\n", Representation(set));
}

/*
 * Function: IntSetFromArray
 * Usage: set = IntSetFromArray(array, n);
 * ---------------------------------------
 * This function creates the integer set that contains the first
 * n elements of the array.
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

/*
 * Function: HasElements
 * Usage: if (HasElements(set, array, n)) . . .
 * --------------------------------------------
 * This function returns TRUE if the iterator of the set
 * delivers exactly the n values of the array, in the same
 * order, and if NElements and IsIntElement agree.
 */

static bool HasElements(setADT set, int array[], int n)
{
    iteratorADT iterator;
    int element, i;
    bool ok;

    ok = (NElements(set) == n);
    i = 0;
    iterator = NewIterator(set);
    while (StepIterator(iterator, &element)) {
        if (i >= n || element != array[i]) ok = FALSE;
        i++;
    }
    FreeIterator(iterator);
    if (i != n) ok = FALSE;
    for (i = 0; i < n; i++) {
        if (!IsIntElement(set, array[i])) ok = FALSE;
    }
    return (ok);
}
