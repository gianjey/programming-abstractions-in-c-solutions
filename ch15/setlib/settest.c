/*
 * File: settest.c
 * ---------------
 * This file implements the test suite declared in settest.h.
 * Besides a few fixed cases, it compares the set package with a
 * much simpler model (an array of Boolean values indexed by the
 * element) on a long sequence of random operations.
 */

#include <stdio.h>
#include <string.h>
#include "genlib.h"
#include "strlib.h"
#include "random.h"
#include "exception.h"
#include "cmpfn.h"
#include "set.h"
#include "iterator.h"
#include "settest.h"

/*
 * Constants
 * ---------
 * LowValue, HighValue -- Range of the elements used in the
 *                        random test; it deliberately extends
 *                        on both sides of the interval [0, 255]
 * ModelSize           -- Number of values in that range
 * NRandomOps          -- Number of random operations
 * NBig                -- Size of the large sorted set
 */

#define LowValue  -60
#define HighValue 420
#define ModelSize (HighValue - LowValue + 1)
#define NRandomOps 20000
#define NBig 20000

/* Private data: the number of failed checks in the current group */

static int failures;

/* Private function prototypes */

static void Check(bool condition, string what);
static int EndGroup(string name);
static void TestIntBasics(void);
static void TestRandomOperations(void);
static bool MatchesModel(setADT set, bool model[]);
static void RandomModel(setADT set, bool model[], int low, int high);
static void TestHighLevelOperations(int low, int high);
static void TestStringSets(void);
static void TestLargeSet(void);
static void TestErrors(void);
static int ReverseStringCmpFn(const void *p1, const void *p2);

/* Exported entries */

int TestSetPackage(void)
{
    int total;

    total = 0;
    TestIntBasics();
    total += EndGroup("integer sets: add, delete, membership, iteration");
    TestRandomOperations();
    total += EndGroup("integer sets: random operations against a model");
    TestHighLevelOperations(0, 255);
    total += EndGroup("union, intersection, difference, subset [0, 255]");
    TestHighLevelOperations(LowValue, HighValue);
    total += EndGroup("union, intersection, difference, subset [-60, 420]");
    TestStringSets();
    total += EndGroup("pointer sets of strings");
    TestLargeSet();
    total += EndGroup("large set built in sorted order");
    TestErrors();
    total += EndGroup("errors reported for mismatched sets");
    return (total);
}

/* Private functions */

/*
 * Functions: Check, EndGroup
 * --------------------------
 * Check records a failure, and says which, if its condition is
 * FALSE.  EndGroup prints the outcome of the group of checks
 * made since the last call and returns its number of failures.
 */

static void Check(bool condition, string what)
{
    if (!condition) {
        printf("    failed: %s\n", what);
        failures++;
    }
}

static int EndGroup(string name)
{
    int n;

    n = failures;
    failures = 0;
    printf("%-6s %s\n", (n == 0) ? "ok" : "FAILED", name);
    return (n);
}

static void TestIntBasics(void)
{
    setADT set;
    iteratorADT iterator;
    int x, previous, count;
    int values[] = { 40, -7, 300, 12, 0, 255, 256, 12, -7, 99 };
    int i, n;

    n = sizeof values / sizeof values[0];
    set = NewIntSet();
    Check(GetSetClass(set) == IntSet, "class of an integer set");
    Check(SetIsEmpty(set), "a new set is empty");
    Check(NElements(set) == 0, "a new set has 0 elements");
    Check(!IsIntElement(set, 0), "0 is not in the empty set");
    for (i = 0; i < n; i++) {
        AddIntElement(set, values[i]);
    }
    Check(NElements(set) == 8, "duplicates are not counted");
    Check(!SetIsEmpty(set), "the set is no longer empty");
    for (i = 0; i < n; i++) {
        Check(IsIntElement(set, values[i]), "added element is present");
    }
    Check(!IsIntElement(set, 13), "13 was never added");
    Check(!IsIntElement(set, -8), "-8 was never added");
    count = 0;
    previous = 0;
    iterator = NewIterator(set);
    while (StepIterator(iterator, &x)) {
        if (count > 0) Check(x > previous, "iteration in increasing order");
        previous = x;
        count++;
    }
    FreeIterator(iterator);
    Check(count == 8, "iterator visits every element once");
    DeleteIntElement(set, 12);
    DeleteIntElement(set, 300);
    DeleteIntElement(set, 1000);
    Check(NElements(set) == 6, "two deletions, one of a missing element");
    Check(!IsIntElement(set, 12), "12 was deleted");
    Check(!IsIntElement(set, 300), "300 was deleted");
    Check(IsIntElement(set, 256), "256 is still there");
    iterator = NewIterator(set);
    AddIntElement(set, 77);
    count = 0;
    while (StepIterator(iterator, &x)) count++;
    FreeIterator(iterator);
    Check(count == 6, "an iterator is a snapshot of the set");
    for (i = 0; i < n; i++) {
        DeleteIntElement(set, values[i]);
    }
    DeleteIntElement(set, 77);
    Check(SetIsEmpty(set), "set is empty after deleting everything");
    iterator = NewIterator(set);
    Check(!StepIterator(iterator, &x), "iterator on an empty set");
    FreeIterator(iterator);
    FreeSet(set);
}

static void TestRandomOperations(void)
{
    setADT set;
    bool model[ModelSize];
    int i, x;

    for (i = 0; i < ModelSize; i++) model[i] = FALSE;
    set = NewIntSet();
    for (i = 0; i < NRandomOps; i++) {
        /* Start inside [0, 255] and widen the range later on */
        if (i < NRandomOps / 4) {
            x = RandomInteger(0, 255);
        } else {
            x = RandomInteger(LowValue, HighValue);
        }
        switch (RandomInteger(0, 2)) {
          case 0:
            AddIntElement(set, x);
            model[x - LowValue] = TRUE;
            break;
          case 1:
            DeleteIntElement(set, x);
            model[x - LowValue] = FALSE;
            break;
          case 2:
            Check(IsIntElement(set, x) == model[x - LowValue],
                  "membership agrees with the model");
            break;
        }
        if (i % 500 == 0) {
            Check(MatchesModel(set, model), "contents agree with the model");
        }
    }
    Check(MatchesModel(set, model), "final contents agree with the model");
    FreeSet(set);
}

/*
 * Function: MatchesModel
 * Usage: if (MatchesModel(set, model)) . . .
 * ------------------------------------------
 * This function returns TRUE if the set contains exactly the
 * values marked in the model, if NElements agrees and if the
 * iterator delivers the elements in increasing order.
 */

static bool MatchesModel(setADT set, bool model[])
{
    iteratorADT iterator;
    int i, x, expected, count, previous;
    bool ok;

    expected = 0;
    for (i = 0; i < ModelSize; i++) {
        if (model[i]) expected++;
    }
    ok = (NElements(set) == expected);
    ok = ok && (SetIsEmpty(set) == (expected == 0));
    count = 0;
    previous = LowValue - 1;
    iterator = NewIterator(set);
    while (StepIterator(iterator, &x)) {
        if (x < LowValue || x > HighValue || !model[x - LowValue]) ok = FALSE;
        if (x <= previous) ok = FALSE;
        previous = x;
        count++;
    }
    FreeIterator(iterator);
    return (ok && count == expected);
}

/*
 * Function: RandomModel
 * Usage: RandomModel(set, model, low, high);
 * ------------------------------------------
 * This function fills an empty set, and the model that goes
 * with it, with random values between low and high.
 */

static void RandomModel(setADT set, bool model[], int low, int high)
{
    int i, x, n;

    for (i = 0; i < ModelSize; i++) model[i] = FALSE;
    n = RandomInteger(0, 120);
    for (i = 0; i < n; i++) {
        x = RandomInteger(low, high);
        AddIntElement(set, x);
        model[x - LowValue] = TRUE;
    }
}

static void TestHighLevelOperations(int low, int high)
{
    setADT s1, s2, result, empty;
    bool m1[ModelSize], m2[ModelSize], expected[ModelSize];
    bool subset, equal;
    int trial, i;

    empty = NewIntSet();
    for (trial = 0; trial < 60; trial++) {
        s1 = NewIntSet();
        s2 = NewIntSet();
        RandomModel(s1, m1, low, high);
        if (trial % 3 == 0) {
            /* Make s2 a subset of s1, sometimes equal to it */
            for (i = 0; i < ModelSize; i++) {
                m2[i] = m1[i] && (trial % 6 == 0 || RandomChance(0.7));
                if (m2[i]) AddIntElement(s2, i + LowValue);
            }
        } else if (trial % 3 == 1) {
            /* A set of one implementation range against the other */
            RandomModel(s2, m2, LowValue, HighValue);
        } else {
            RandomModel(s2, m2, low, high);
        }
        subset = equal = TRUE;
        for (i = 0; i < ModelSize; i++) {
            if (m2[i] && !m1[i]) subset = FALSE;
            if (m2[i] != m1[i]) equal = FALSE;
        }
        Check(IsSubset(s2, s1) == subset, "IsSubset agrees with the model");
        Check(SetEqual(s1, s2) == equal, "SetEqual agrees with the model");
        Check(SetEqual(s2, s1) == equal, "SetEqual is symmetric");

        for (i = 0; i < ModelSize; i++) expected[i] = m1[i] || m2[i];
        result = Union(s1, s2);
        Check(MatchesModel(result, expected), "Union");
        Check(IsSubset(s1, result) && IsSubset(s2, result),
              "both sets are subsets of their union");
        FreeSet(result);

        for (i = 0; i < ModelSize; i++) expected[i] = m1[i] && m2[i];
        result = Intersection(s1, s2);
        Check(MatchesModel(result, expected), "Intersection");
        FreeSet(result);

        for (i = 0; i < ModelSize; i++) expected[i] = m1[i] && !m2[i];
        result = SetDifference(s1, s2);
        Check(MatchesModel(result, expected), "SetDifference");
        FreeSet(result);

        Check(MatchesModel(s1, m1), "first argument is not changed");
        Check(MatchesModel(s2, m2), "second argument is not changed");

        result = Union(s1, empty);
        Check(SetEqual(result, s1), "union with the empty set");
        FreeSet(result);
        result = Intersection(empty, s1);
        Check(SetIsEmpty(result), "intersection with the empty set");
        FreeSet(result);
        result = SetDifference(s1, s1);
        Check(SetIsEmpty(result), "difference of a set with itself");
        FreeSet(result);
        Check(IsSubset(empty, s1), "the empty set is a subset of any set");
        Check(IsSubset(s1, s1), "a set is a subset of itself");
        FreeSet(s1);
        FreeSet(s2);
    }
    FreeSet(empty);
}

static void TestStringSets(void)
{
    setADT s1, s2, result;
    iteratorADT iterator;
    string words1[] = { "pear", "apple", "fig", "kiwi", "apple", "plum" };
    string words2[] = { "fig", "lime", "pear" };
    string sorted[] = { "apple", "fig", "kiwi", "pear", "plum" };
    string word;
    int i;

    s1 = NewPtrSet(StringCmpFn);
    s2 = NewPtrSet(StringCmpFn);
    Check(GetSetClass(s1) == PtrSet, "class of a pointer set");
    Check(GetCompareFunction(s1) == StringCmpFn, "comparison function");
    for (i = 0; i < 6; i++) AddPtrElement(s1, words1[i]);
    for (i = 0; i < 3; i++) AddPtrElement(s2, words2[i]);
    Check(NElements(s1) == 5, "duplicate string is not counted");
    /* Equal strings stored at different addresses are one element */
    AddPtrElement(s1, CopyString("kiwi"));
    Check(NElements(s1) == 5, "elements are compared by cmpFn, not address");
    Check(IsPtrElement(s1, CopyString("plum")), "membership by content");
    Check(!IsPtrElement(s1, "lime"), "lime is not in s1");
    i = 0;
    iterator = NewIterator(s1);
    while (StepIterator(iterator, &word)) {
        Check(i < 5 && StringEqual(word, sorted[i]), "alphabetical order");
        i++;
    }
    FreeIterator(iterator);
    Check(i == 5, "iterator visits the five strings");
    result = Union(s1, s2);
    Check(NElements(result) == 6 && IsPtrElement(result, "lime"),
          "union of string sets");
    Check(GetCompareFunction(result) == StringCmpFn,
          "result keeps the comparison function");
    FreeSet(result);
    result = Intersection(s1, s2);
    Check(NElements(result) == 2 && IsPtrElement(result, "fig")
          && IsPtrElement(result, "pear"), "intersection of string sets");
    Check(IsSubset(result, s1) && IsSubset(result, s2),
          "intersection is a subset of both");
    FreeSet(result);
    result = SetDifference(s1, s2);
    Check(NElements(result) == 3 && !IsPtrElement(result, "fig"),
          "difference of string sets");
    FreeSet(result);
    DeletePtrElement(s1, "fig");
    DeletePtrElement(s1, "banana");
    Check(NElements(s1) == 4 && !IsPtrElement(s1, "fig"),
          "deletion from a string set");
    Check(!SetEqual(s1, s2), "different string sets are not equal");
    FreeSet(s1);
    FreeSet(s2);
}

static void TestLargeSet(void)
{
    setADT set, evens, result;
    iteratorADT iterator;
    int i, x, count;
    bool ordered;

    set = NewIntSet();
    evens = NewIntSet();
    for (i = 0; i < NBig; i++) {
        AddIntElement(set, i);
        if (i % 2 == 0) AddIntElement(evens, i);
    }
    Check(NElements(set) == NBig, "size of the large set");
    result = SetDifference(set, evens);
    Check(NElements(result) == NBig / 2, "size of the difference");
    count = 0;
    ordered = TRUE;
    iterator = NewIterator(result);
    while (StepIterator(iterator, &x)) {
        if (x != 2 * count + 1) ordered = FALSE;
        count++;
    }
    FreeIterator(iterator);
    Check(ordered && count == NBig / 2, "the difference is the odd numbers");
    FreeSet(result);
    for (i = NBig - 1; i >= 0; i -= 2) DeleteIntElement(set, i);
    Check(SetEqual(set, evens), "deleting the odd numbers leaves the evens");
    for (i = 0; i < NBig; i += 2) DeleteIntElement(set, i);
    Check(SetIsEmpty(set), "the large set can be emptied");
    FreeSet(set);
    FreeSet(evens);
}

/*
 * Function: TestErrors
 * --------------------
 * This function checks that the calls that mix sets of
 * different kinds are reported with Error.  The calls to Error
 * are intercepted with the exception package.
 */

static void TestErrors(void)
{
    setADT intSet, strSet, revSet;
    setADT volatile result;
    volatile int caught;

    intSet = NewIntSet();
    strSet = NewPtrSet(StringCmpFn);
    revSet = NewPtrSet(ReverseStringCmpFn);
    caught = 0;
    result = NULL;
    try {
        AddPtrElement(intSet, "x");
      except(ErrorException)
        caught++;
    } endtry
    try {
        AddIntElement(strSet, 1);
      except(ErrorException)
        caught++;
    } endtry
    try {
        (void) IsIntElement(strSet, 1);
      except(ErrorException)
        caught++;
    } endtry
    try {
        DeletePtrElement(intSet, "x");
      except(ErrorException)
        caught++;
    } endtry
    try {
        result = Union(intSet, strSet);
      except(ErrorException)
        caught++;
    } endtry
    try {
        result = Intersection(strSet, revSet);
      except(ErrorException)
        caught++;
    } endtry
    try {
        result = SetDifference(revSet, strSet);
      except(ErrorException)
        caught++;
    } endtry
    try {
        (void) IsSubset(strSet, intSet);
      except(ErrorException)
        caught++;
    } endtry
    try {
        (void) SetEqual(strSet, revSet);
      except(ErrorException)
        caught++;
    } endtry
    Check(caught == 9, "nine illegal calls must raise nine errors");
    Check(result == NULL, "an illegal operation returns no set");
    Check(SetIsEmpty(intSet) && SetIsEmpty(strSet),
          "illegal additions leave the sets empty");
    FreeSet(intSet);
    FreeSet(strSet);
    FreeSet(revSet);
}

static int ReverseStringCmpFn(const void *p1, const void *p2)
{
    return (-StringCmpFn(p1, p2));
}
