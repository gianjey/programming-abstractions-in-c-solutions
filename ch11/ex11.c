/*
 * File: ex11.c
 * -----------
 * Chapter 11, exercise 11.  This program contains an implementation
 * of the Quicksort algorithm with the general prototype of the
 * library function qsort, as that prototype is given in the
 * chapter: the array is passed as a void pointer together with the
 * number of elements, the size of an element in bytes and a
 * comparison function.  The main program sorts arrays of several
 * types and checks the results.
 *
 * The function defined here has the same name as the one declared
 * in <stdlib.h>, which genlib.h includes, but its parameters have
 * type int instead of size_t.  To keep the two declarations from
 * conflicting, the library declaration is given a different name
 * while the headers are read.
 */

#define qsort LibraryQsort
#include <stdio.h>
#include <string.h>
#include "genlib.h"
#include "strlib.h"
#include "random.h"
#undef qsort

/*
 * Type: cmpFnT
 * ------------
 * The class of comparison functions.  A comparison function takes
 * the addresses of two values and returns a negative number, zero
 * or a positive number depending on whether the first value is
 * less than, equal to or greater than the second.
 */

typedef int (*cmpFnT)(const void *p1, const void *p2);

/*
 * Type: pointT
 * ------------
 * A structure type used to test the sorting of records.
 */

typedef struct {
    int x, y;
    char label[12];
} pointT;

/* Private function prototypes */

void qsort(void *array, int n, int elementSize, cmpFnT cmpFn);
static int Partition(char *base, int n, int elementSize, cmpFnT cmpFn);
static void SwapElements(char *p1, char *p2, int elementSize);
static int IntCmpFn(const void *p1, const void *p2);
static int DoubleCmpFn(const void *p1, const void *p2);
static int StringCmpFn(const void *p1, const void *p2);
static int PointCmpFn(const void *p1, const void *p2);
static bool IsSorted(void *array, int n, int elementSize, cmpFnT cmpFn);
static void TestLargeArray(string what, int n, int range, bool ordered);

/* Main program */

int main(void)
{
    int digits[] = { 31, 41, 59, 26, 53, 58, 97, 93, 23, 84 };
    double reals[] = { 2.5, -1.0, 3.25, 0.0, -7.5, 2.5 };
    string names[] = { "Grumpy", "Sleepy", "Sneezy", "Bashful",
                       "Doc", "Happy", "Dopey" };
    pointT points[] = { { 3, 1, "c" }, { 1, 2, "a" }, { 3, 0, "b" },
                        { 0, 5, "d" }, { 1, 1, "e" } };
    int one[] = { 7 };
    int i, n;

    n = sizeof digits / sizeof digits[0];
    qsort(digits, n, sizeof(int), IntCmpFn);
    printf("Integers:");
    for (i = 0; i < n; i++) printf(" %d", digits[i]);
    printf("\n");

    n = sizeof reals / sizeof reals[0];
    qsort(reals, n, sizeof(double), DoubleCmpFn);
    printf("Doubles: ");
    for (i = 0; i < n; i++) printf(" %g", reals[i]);
    printf("\n");

    n = sizeof names / sizeof names[0];
    qsort(names, n, sizeof(string), StringCmpFn);
    printf("Strings: ");
    for (i = 0; i < n; i++) printf(" %s", names[i]);
    printf("\n");

    n = sizeof points / sizeof points[0];
    qsort(points, n, sizeof(pointT), PointCmpFn);
    printf("Records: ");
    for (i = 0; i < n; i++) {
        printf(" (%d,%d,%s)", points[i].x, points[i].y, points[i].label);
    }
    printf("\n");

    qsort(one, 1, sizeof(int), IntCmpFn);
    qsort(one, 0, sizeof(int), IntCmpFn);
    printf("One element: %d\n", one[0]);

    TestLargeArray("100000 random integers", 100000, 1000000, FALSE);
    TestLargeArray("100000 integers with many duplicates", 100000, 10, FALSE);
    TestLargeArray("100000 equal integers", 100000, 1, FALSE);
    TestLargeArray("100000 integers already in order", 100000, 0, TRUE);
    return (0);
}

/*
 * Function: qsort
 * Usage: qsort(array, n, elementSize, cmpFn);
 * -------------------------------------------
 * Sorts the n elements of array, each of which occupies elementSize
 * bytes, into the ascending order defined by cmpFn.  The function
 * uses the Quicksort algorithm: it partitions the array around a
 * pivot element and then sorts the two parts.  To keep the depth
 * of the recursion logarithmic even in the worst case, only the
 * smaller part is sorted by a recursive call; the larger one is
 * handled by the next cycle of the loop.
 */

void qsort(void *array, int n, int elementSize, cmpFnT cmpFn)
{
    char *base;
    int boundary;

    base = array;
    while (n >= 2) {
        boundary = Partition(base, n, elementSize, cmpFn);
        if (boundary < n - boundary - 1) {
            qsort(base, boundary, elementSize, cmpFn);
            base += (boundary + 1) * elementSize;
            n -= boundary + 1;
        } else {
            qsort(base + (boundary + 1) * elementSize, n - boundary - 1,
                  elementSize, cmpFn);
            n = boundary;
        }
    }
}

/*
 * Function: Partition
 * Usage: boundary = Partition(base, n, elementSize, cmpFn);
 * ---------------------------------------------------------
 * Rearranges the n elements that start at base around a pivot and
 * returns the index at which the pivot ends up: the elements before
 * it are less than or equal to the pivot, those after it greater
 * than or equal to it.  The pivot is the middle element (a good
 * choice for arrays that are already in order), which is first
 * moved to position 0.  Two indices then move toward each other
 * from the two ends, exchanging the elements that are on the wrong
 * side.
 */

static int Partition(char *base, int n, int elementSize, cmpFnT cmpFn)
{
    char *pivot;
    int lh, rh;

    SwapElements(base, base + (n / 2) * elementSize, elementSize);
    pivot = base;
    lh = 1;
    rh = n - 1;
    repeat {
        while (lh < rh && cmpFn(base + rh * elementSize, pivot) >= 0) rh--;
        while (lh < rh && cmpFn(base + lh * elementSize, pivot) < 0) lh++;
        if (lh == rh) break;
        SwapElements(base + lh * elementSize, base + rh * elementSize,
                     elementSize);
    }
    if (cmpFn(base + lh * elementSize, pivot) >= 0) return (0);
    SwapElements(base, base + lh * elementSize, elementSize);
    return (lh);
}

/*
 * Function: SwapElements
 * Usage: SwapElements(p1, p2, elementSize);
 * -----------------------------------------
 * Exchanges, byte by byte, the two elements of elementSize bytes
 * at addresses p1 and p2.
 */

static void SwapElements(char *p1, char *p2, int elementSize)
{
    char tmp;
    int i;

    if (p1 == p2) return;
    for (i = 0; i < elementSize; i++) {
        tmp = p1[i];
        p1[i] = p2[i];
        p2[i] = tmp;
    }
}

/*
 * Functions: IntCmpFn, DoubleCmpFn, StringCmpFn, PointCmpFn
 * ---------------------------------------------------------
 * Comparison functions for arrays of int, double, string and
 * pointT (ordered by x and then by y).
 */

static int IntCmpFn(const void *p1, const void *p2)
{
    int v1, v2;

    v1 = *(int *) p1;
    v2 = *(int *) p2;
    if (v1 == v2) return (0);
    return ((v1 < v2) ? -1 : +1);
}

static int DoubleCmpFn(const void *p1, const void *p2)
{
    double v1, v2;

    v1 = *(double *) p1;
    v2 = *(double *) p2;
    if (v1 == v2) return (0);
    return ((v1 < v2) ? -1 : +1);
}

static int StringCmpFn(const void *p1, const void *p2)
{
    return (StringCompare(*(string *) p1, *(string *) p2));
}

static int PointCmpFn(const void *p1, const void *p2)
{
    const pointT *pt1 = p1, *pt2 = p2;

    if (pt1->x != pt2->x) return ((pt1->x < pt2->x) ? -1 : +1);
    if (pt1->y != pt2->y) return ((pt1->y < pt2->y) ? -1 : +1);
    return (0);
}

/*
 * Function: IsSorted
 * Usage: if (IsSorted(array, n, elementSize, cmpFn)) . . .
 * --------------------------------------------------------
 * Returns TRUE if no element of the array is less than the one
 * before it.
 */

static bool IsSorted(void *array, int n, int elementSize, cmpFnT cmpFn)
{
    char *base;
    int i;

    base = array;
    for (i = 1; i < n; i++) {
        if (cmpFn(base + (i - 1) * elementSize, base + i * elementSize) > 0) {
            return (FALSE);
        }
    }
    return (TRUE);
}

/*
 * Function: TestLargeArray
 * Usage: TestLargeArray(what, n, range, ordered);
 * -----------------------------------------------
 * Sorts an array of n integers and reports whether the result is in
 * order and has the same sum as the original.  The elements are
 * the numbers 0 to n - 1 if ordered is TRUE and random numbers
 * between 0 and range - 1 otherwise.
 */

static void TestLargeArray(string what, int n, int range, bool ordered)
{
    int *array;
    double before, after;
    int i;

    array = NewArray(n, int);
    before = after = 0;
    for (i = 0; i < n; i++) {
        array[i] = (ordered) ? i : RandomInteger(0, range - 1);
        before += array[i];
    }
    qsort(array, n, sizeof(int), IntCmpFn);
    for (i = 0; i < n; i++) {
        after += array[i];
    }
    printf("%s: %s\n", what,
           (IsSorted(array, n, sizeof(int), IntCmpFn) && before == after)
               ? "sorted" : "NOT SORTED");
    FreeBlock(array);
}
