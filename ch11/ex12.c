/*
 * File: ex12.c
 * -----------
 * Chapter 11, exercise 12.  This program contains an implementation
 * of the general binary search function bsearch, with the prototype
 * given in the exercise: the key is passed by address and the
 * sorted array as a void pointer together with the number of
 * elements, the size of an element in bytes and a comparison
 * function.  The main program searches arrays of several types and
 * checks the results.
 *
 * The function defined here has the same name as the one declared
 * in <stdlib.h>, which genlib.h includes, but its parameters have
 * type int instead of size_t.  To keep the two declarations from
 * conflicting, the library declaration is given a different name
 * while the headers are read.
 */

#define bsearch LibraryBsearch
#include <stdio.h>
#include "genlib.h"
#include "strlib.h"
#undef bsearch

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
 * Type: cityT
 * -----------
 * A structure type used to test the search in an array of records
 * ordered by name.
 */

typedef struct {
    string name;
    int areaCode;
} cityT;

/* Private function prototypes */

void *bsearch(const void *key, const void *array, int n,
              int elementSize, cmpFnT cmpFn);
static int IntCmpFn(const void *p1, const void *p2);
static int StringCmpFn(const void *p1, const void *p2);
static int CityCmpFn(const void *p1, const void *p2);
static void SearchInteger(int key, int array[], int n);
static void SearchName(string key, string array[], int n);
static void SearchCity(string name, cityT array[], int n);

/* Main program */

int main(void)
{
    int primes[] = { 2, 3, 5, 7, 11, 13, 17, 19, 23, 29 };
    string names[] = { "Bashful", "Doc", "Dopey", "Grumpy", "Happy",
                       "Sleepy", "Sneezy" };
    cityT cities[] = { { "Atlanta", 404 }, { "Boston", 617 },
                       { "Chicago", 312 }, { "Denver", 303 },
                       { "Seattle", 206 } };
    int *big;
    int i, n, key, errors;

    n = sizeof primes / sizeof primes[0];
    for (key = 1; key <= 30; key++) {
        SearchInteger(key, primes, n);
    }
    printf("\n");
    SearchInteger(5, primes, 0);
    SearchInteger(2, primes, 1);
    SearchInteger(3, primes, 1);

    n = sizeof names / sizeof names[0];
    SearchName("Bashful", names, n);
    SearchName("Grumpy", names, n);
    SearchName("Sneezy", names, n);
    SearchName("Snow White", names, n);
    SearchName("Aardvark", names, n);
    SearchName("Zorro", names, n);

    n = sizeof cities / sizeof cities[0];
    SearchCity("Chicago", cities, n);
    SearchCity("Seattle", cities, n);
    SearchCity("Dallas", cities, n);

    /* Every even number below 200000 is in the array, no odd one is */

    n = 100000;
    big = NewArray(n, int);
    for (i = 0; i < n; i++) {
        big[i] = 2 * i;
    }
    errors = 0;
    for (key = -1; key <= 2 * n; key++) {
        int *ip = bsearch(&key, big, n, sizeof(int), IntCmpFn);
        if (key >= 0 && key < 2 * n && key % 2 == 0) {
            if (ip != &big[key / 2]) errors++;
        } else {
            if (ip != NULL) errors++;
        }
    }
    printf("Large array: %d wrong answers out of %d searches\n",
           errors, 2 * n + 2);
    FreeBlock(big);
    return (0);
}

/*
 * Function: bsearch
 * Usage: ep = bsearch(&key, array, n, elementSize, cmpFn);
 * --------------------------------------------------------
 * Searches the array, which must be sorted in the ascending order
 * defined by cmpFn, for an element equal to the value that key
 * points to.  The array has n elements of elementSize bytes each.
 * The comparison function is always called with the address of the
 * key as its first argument and the address of an array element as
 * its second.  The function returns the address of a matching
 * element (any one of them, if several match), or NULL if there is
 * none.  The search keeps track of the part of the array in which
 * the key can still be, as the address of its first element and
 * its number of elements; at every step it looks at the middle
 * element of that part and discards the half that cannot contain
 * the key.
 */

void *bsearch(const void *key, const void *array, int n,
              int elementSize, cmpFnT cmpFn)
{
    const char *first, *probe;
    int count, half, sign;

    first = array;
    count = n;
    while (count > 0) {
        half = count / 2;
        probe = first + half * elementSize;
        sign = cmpFn(key, probe);
        if (sign == 0) return ((void *) probe);
        if (sign > 0) {
            first = probe + elementSize;
            count -= half + 1;
        } else {
            count = half;
        }
    }
    return (NULL);
}

/*
 * Functions: IntCmpFn, StringCmpFn, CityCmpFn
 * -------------------------------------------
 * Comparison functions for arrays of int, string and cityT
 * (ordered by name).
 */

static int IntCmpFn(const void *p1, const void *p2)
{
    const int *a = p1, *b = p2;

    return ((*a > *b) - (*a < *b));
}

static int StringCmpFn(const void *p1, const void *p2)
{
    return (StringCompare(*(string *) p1, *(string *) p2));
}

static int CityCmpFn(const void *p1, const void *p2)
{
    return (StringCompare(((cityT *) p1)->name, ((cityT *) p2)->name));
}

/*
 * Functions: SearchInteger, SearchName, SearchCity
 * --------------------------------------------
 * Each of these functions searches an array for a key and displays
 * the index of the element that bsearch returns.
 */

static void SearchInteger(int key, int array[], int n)
{
    int *ip;

    ip = bsearch(&key, array, n, sizeof(int), IntCmpFn);
    if (ip == NULL) {
        printf("%d: not found (n = %d)\n", key, n);
    } else {
        printf("%d: found at index %d (n = %d)\n", key, (int) (ip - array), n);
    }
}

static void SearchName(string key, string array[], int n)
{
    string *sp;

    sp = bsearch(&key, array, n, sizeof(string), StringCmpFn);
    if (sp == NULL) {
        printf("%s: not found\n", key);
    } else {
        printf("%s: found at index %d\n", key, (int) (sp - array));
    }
}

static void SearchCity(string name, cityT array[], int n)
{
    cityT key, *cp;

    key.name = name;
    key.areaCode = 0;
    cp = bsearch(&key, array, n, sizeof(cityT), CityCmpFn);
    if (cp == NULL) {
        printf("%s: not found\n", name);
    } else {
        printf("%s: found at index %d, area code %d\n", name,
               (int) (cp - array), cp->areaCode);
    }
}
