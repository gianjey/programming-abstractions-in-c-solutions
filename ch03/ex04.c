/*
 * File: ex04.c
 * ------------
 * Chapter 3, programming exercise 4.
 * This file contains two implementations of the ANSI function
 * strcmp that work on the internal representation of strings and
 * call no library function: StrcmpArray treats its arguments as
 * arrays of characters, StrcmpPointer as pointers to characters.
 * The test program compares the sign of their results with the
 * sign returned by the library strcmp.
 */

#include <stdio.h>
#include <string.h>
#include "genlib.h"

/* Private function prototypes */

static int StrcmpArray(char s1[], char s2[]);
static int StrcmpPointer(char *s1, char *s2);
static int Sign(int n);

/* Test data */

static string testData[][2] = {
    { "", "" },
    { "", "a" },
    { "a", "" },
    { "abc", "abc" },
    { "abc", "abd" },
    { "abd", "abc" },
    { "abc", "abcd" },
    { "abcd", "abc" },
    { "ABC", "abc" },
    { "apple", "banana" },
    { "hello, world", "hello, world" },
    { "caf\xE9", "cafe" },
};

/* Main program */

int main(void)
{
    int i, n, expected, r1, r2, nErrors;

    n = sizeof testData / sizeof testData[0];
    nErrors = 0;
    printf("%-16s%-16s%8s%8s%8s\n", "s1", "s2", "strcmp", "array",
           "pointer");
    for (i = 0; i < n; i++) {
        expected = Sign(strcmp(testData[i][0], testData[i][1]));
        r1 = Sign(StrcmpArray(testData[i][0], testData[i][1]));
        r2 = Sign(StrcmpPointer(testData[i][0], testData[i][1]));
        printf("%-16s%-16s%8d%8d%8d\n", testData[i][0], testData[i][1],
               expected, r1, r2);
        if (r1 != expected || r2 != expected) nErrors++;
    }
    printf("%d test%s failed.\n", nErrors, (nErrors == 1) ? "" : "s");
    return 0;
}

/*
 * Function: StrcmpArray
 * Usage: sign = StrcmpArray(s1, s2);
 * ----------------------------------
 * Compares two strings using array selection.  The result is
 * negative, zero or positive as s1 comes before, is equal to, or
 * comes after s2 in lexicographic order.  As in the ANSI library,
 * characters are compared as unsigned values.
 */

static int StrcmpArray(char s1[], char s2[])
{
    int i;

    for (i = 0; s1[i] == s2[i]; i++) {
        if (s1[i] == '\0') return (0);
    }
    return ((unsigned char) s1[i] - (unsigned char) s2[i]);
}

/*
 * Function: StrcmpPointer
 * Usage: sign = StrcmpPointer(s1, s2);
 * ------------------------------------
 * Same as StrcmpArray, but the strings are walked with pointers.
 */

static int StrcmpPointer(char *s1, char *s2)
{
    while (*s1 == *s2) {
        if (*s1 == '\0') return (0);
        s1++;
        s2++;
    }
    return (*(unsigned char *) s1 - *(unsigned char *) s2);
}

/*
 * Function: Sign
 * Usage: s = Sign(n);
 * -------------------
 * Returns -1, 0 or +1 according to the sign of n.
 */

static int Sign(int n)
{
    return ((n > 0) - (n < 0));
}
