/*
 * File: ex11.c
 * ------------
 * Chapter 4, programming exercise 11.
 * This program tests a recursive implementation of the binary
 * search function FindStringInSortedArray that needs no
 * subsidiary function: the half of the array to search is passed
 * to the recursive call as an array in its own right, using
 * pointer arithmetic for its starting address.  The interface of
 * the function is the one given in the book.
 */

#include <stdio.h>
#include "genlib.h"
#include "simpio.h"
#include "strlib.h"

/* Function prototypes */

int FindStringInSortedArray(string key, string array[], int n);

/* Private data: a sorted array used by the test program */

static string cities[] = {
    "Ancona", "Bari", "Bologna", "Cagliari", "Firenze", "Genova",
    "Milano", "Napoli", "Palermo", "Roma", "Torino", "Venezia"
};

#define NCities (sizeof cities / sizeof cities[0])

/* Main program */

int main(void)
{
    string key;
    int i, index, n, errors;

    n = NCities;
    errors = 0;
    for (i = 0; i < n; i++) {
        if (FindStringInSortedArray(cities[i], cities, n) != i) errors++;
    }
    for (i = 0; i <= n; i++) {
        if (FindStringInSortedArray("Aosta", cities, i) != -1) errors++;
        if (FindStringInSortedArray("Zara", cities, i) != -1) errors++;
        if (i > 0 && FindStringInSortedArray("Ancona", cities, i) != 0) {
            errors++;
        }
    }
    printf("Self-test: %d errors.\n", errors);
    printf("Search the list of %d cities (blank line to stop).\n", n);
    while (TRUE) {
        printf("City: ");
        key = GetLine();
        if (StringLength(key) == 0) break;
        index = FindStringInSortedArray(key, cities, n);
        if (index == -1) {
            printf("%s is not in the list.\n", key);
        } else {
            printf("%s is at index %d.\n", key, index);
        }
    }
    return 0;
}

/*
 * Function: FindStringInSortedArray
 * Usage: index = FindStringInSortedArray(key, array, n);
 * ------------------------------------------------------
 * Searches the first n elements of array, which must be sorted
 * in the order defined by StringCompare, and returns the index
 * at which key appears, or -1 if it is not there.
 *
 * The function compares the key with the middle element.  If the
 * key comes earlier, it can only be among the mid elements that
 * precede the middle, which form an array starting at the same
 * address.  If it comes later, it can only be among the
 * n - mid - 1 elements that follow, which form an array starting
 * at address array + mid + 1.  An index found in that upper part
 * is relative to its start, so mid + 1 is added to it before it
 * is returned; a result of -1 is passed back unchanged.
 */

int FindStringInSortedArray(string key, string array[], int n)
{
    int mid, cmp, index;

    if (n <= 0) return (-1);
    mid = n / 2;
    cmp = StringCompare(key, array[mid]);
    if (cmp == 0) return (mid);
    if (cmp < 0) {
        return (FindStringInSortedArray(key, array, mid));
    } else {
        index = FindStringInSortedArray(key, array + mid + 1, n - mid - 1);
        return ((index == -1) ? -1 : index + mid + 1);
    }
}
