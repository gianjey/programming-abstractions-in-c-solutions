/*
 * File: ex03.c
 * ------------
 * Chapter 5, exercise 3.  This program lists all the permutations
 * of a string.  RecursivePermute is redesigned to take two
 * strings: a prefix that is already fixed and a suffix whose
 * characters are still to be arranged.  All string manipulation
 * goes through the strlib.h interface; no array notation is used
 * to select or change characters.
 */

#include <stdio.h>
#include "genlib.h"
#include "simpio.h"
#include "strlib.h"

/* Private function prototypes */

static void ListPermutations(string str);
static void RecursivePermute(string prefix, string suffix);

/* Main program */

int main(void)
{
    string str;

    printf("This program lists all permutations of a string.\n");
    printf("Enter a string: ");
    str = GetLine();
    ListPermutations(str);
    return (0);
}

/*
 * Function: ListPermutations
 * Usage: ListPermutations(str);
 * -----------------------------
 * This function displays every permutation of the characters in
 * str, one per line.  It is a wrapper that starts the recursion
 * with an empty prefix.
 */

static void ListPermutations(string str)
{
    RecursivePermute("", str);
}

/*
 * Function: RecursivePermute
 * Usage: RecursivePermute(prefix, suffix);
 * ----------------------------------------
 * This function displays every string that consists of prefix
 * followed by some permutation of the characters in suffix.  If
 * the suffix is empty, the prefix is a complete permutation and
 * is printed.  Otherwise each character of the suffix in turn is
 * moved to the end of the prefix, and the remaining characters
 * are permuted recursively.
 */

static void RecursivePermute(string prefix, string suffix)
{
    int i, n;
    string rest;

    n = StringLength(suffix);
    if (n == 0) {
        printf("%s\n", prefix);
    } else {
        for (i = 0; i < n; i++) {
            rest = Concat(SubString(suffix, 0, i - 1),
                          SubString(suffix, i + 1, n - 1));
            RecursivePermute(Concat(prefix,
                                    CharToString(IthChar(suffix, i))),
                             rest);
        }
    }
}
