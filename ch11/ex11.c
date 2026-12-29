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
static void SplitInThree(char *base, int n, int elementSize, cmpFnT cmpFn,
                         int *pBelow, int *pAbove);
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
 * uses the Quicksort algorithm: it chooses a pivot element, divides
 * the array into the elements that are less than the pivot, those
 * equal to it and those greater than it, and then sorts the first
 * and the last group (the middle one is already in its final
 * place, which keeps the function fast on arrays with many equal
 * elements).  To keep the depth of the recursion logarithmic even
 * in the worst case, only the smaller of the two groups is sorted
 * by a recursive call; the larger one is handled by the next cycle
 * of the loop.
 */

void qsort(void *array, int n, int elementSize, cmpFnT cmpFn)
{
    char *base;
    int below, above;

    base = array;
    while (n > 1) {
        SplitInThree(base, n, elementSize, cmpFn, &below, &above);
        if (below < n - above) {
            qsort(base, below, elementSize, cmpFn);
            base += above * elementSize;
            n -= above;
        } else {
            qsort(base + above * elementSize, n - above, elementSize, cmpFn);
            n = below;
        }
    }
}

/*
 * Function: SplitInThree
 * Usage: SplitInThree(base, n, elementSize, cmpFn, &below, &above);
 * -----------------------------------------------------------------
 * Rearranges the n elements that start at base (n must be at least
 * 1) around a pivot, which is the middle element, a good choice
 * for arrays that are already in order.  On return the elements
 * with index less than below are less than the pivot, those from
 * below to above - 1 are equal to it and those from above on are
 * greater.
 *
 * The function makes a single pass with the index next.  At every
 * moment the elements before index below are known to be less than
 * the pivot, those from below to next - 1 equal to it, and those
 * from above on greater; the ones from next to above - 1 have not
 * been examined yet.  The element at index below is therefore
 * always equal to the pivot and serves as the term of comparison.
 */

static void SplitInThree(char *base, int n, int elementSize, cmpFnT cmpFn,
                         int *pBelow, int *pAbove)
{
    int below, next, above, sign;

    SwapElements(base, base + (n / 2) * elementSize, elementSize);
    below = 0;
    next = 1;
    above = n;
    while (next < above) {
        sign = cmpFn(base + next * elementSize, base + below * elementSize);
        if (sign < 0) {
            SwapElements(base + below * elementSize,
                         base + next * elementSize, elementSize);
            below++;
            next++;
        } else if (sign > 0) {
            above--;
            SwapElements(base + next * elementSize,
                         base + above * elementSize, elementSize);
        } else {
            next++;
        }
    }
    *pBelow = below;
    *pAbove = above;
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
 * pointT (ordered by x and then by y).  The first two compute the
 * result from the two relational tests, each of which is 0 or 1.
 */

static int IntCmpFn(const void *p1, const void *p2)
{
    const int *a = p1, *b = p2;

    return ((*a > *b) - (*a < *b));
}

static int DoubleCmpFn(const void *p1, const void *p2)
{
    const double *a = p1, *b = p2;

    return ((*a > *b) - (*a < *b));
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
