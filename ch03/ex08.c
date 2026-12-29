/*
 * File: ex08.c
 * ------------
 * Chapter 3, programming exercise 8.
 * This file reimplements the strlib function SubString using only
 * functions from the ANSI string.h interface (strlen, strncpy);
 * the storage for the result comes from GetBlock in genlib.h, as
 * it does in the library.  strlib.h is deliberately not included.
 * The test program runs a table of calls and checks the results.
 */

#include <stdio.h>
#include <string.h>
#include "genlib.h"

/* Private function prototypes */

string SubString(string s, int p1, int p2);

/* Main program */

int main(void)
{
    static struct {
        string s;
        int p1, p2;
        string expected;
    } tests[] = {
        { "ABCDE", 0, 3, "ABCD" },
        { "ABCDE", 1, 3, "BCD" },
        { "ABCDE", 3, 3, "D" },
        { "ABCDE", 0, 4, "ABCDE" },
        { "ABCDE", -2, 1, "AB" },      /* rule a */
        { "ABCDE", 3, 9, "DE" },       /* rule b */
        { "ABCDE", -5, 50, "ABCDE" },  /* rules a and b */
        { "ABCDE", 4, 1, "" },         /* rule c */
        { "ABCDE", 5, 9, "" },         /* rule c after rule b */
        { "ABCDE", 12, 20, "" },       /* rule c after rule b */
        { "ABCDE", -3, -1, "" },       /* rule c after rule a */
        { "", 0, 0, "" },
    };
    int i, n, nErrors;
    string result;

    n = sizeof tests / sizeof tests[0];
    nErrors = 0;
    for (i = 0; i < n; i++) {
        result = SubString(tests[i].s, tests[i].p1, tests[i].p2);
        printf("SubString(\"%s\", %d, %d) = \"%s\"", tests[i].s,
               tests[i].p1, tests[i].p2, result);
        if (strcmp(result, tests[i].expected) != 0) {
            printf("   <-- WRONG, expected \"%s\"", tests[i].expected);
            nErrors++;
        }
        printf("\n");
    }
    printf("%d of %d tests failed.\n", nErrors, n);
    return 0;
}

/*
 * Function: SubString
 * Usage: t = SubString(s, p1, p2);
 * --------------------------------
 * Returns a newly allocated copy of the characters of s that lie
 * between positions p1 and p2, inclusive.  A negative p1 is taken
 * as 0, a p2 past the end as the index of the last character, and
 * if after these adjustments p1 is greater than p2 the result is
 * the empty string.
 */

string SubString(string s, int p1, int p2)
{
    int len;
    string result;

    if (s == NULL) Error("NULL string passed to SubString");
    len = strlen(s);
    if (p1 < 0) p1 = 0;
    if (p2 > len - 1) p2 = len - 1;
    if (p1 > p2) {
        result = GetBlock(1);
        result[0] = '\0';
        return (result);
    }
    len = p2 - p1 + 1;
    result = GetBlock(len + 1);
    strncpy(result, s + p1, len);
    result[len] = '\0';
    return (result);
}
