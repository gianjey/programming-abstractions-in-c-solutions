/*
 * File: ex04.c
 * ------------
 * Chapter 5, exercise 4.  This program lists the distinct
 * permutations of a string that may contain repeated letters.
 * It builds on the prefix/suffix design of exercise 3 and never
 * generates a duplicate in the first place: no list of the
 * permutations already produced is kept.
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
 * This function displays each distinct permutation of the
 * characters in str exactly once, even if some characters occur
 * more than once.
 */

static void ListPermutations(string str)
{
    RecursivePermute("", str);
}

/*
 * Function: RecursivePermute
 * Usage: RecursivePermute(prefix, suffix);
 * ----------------------------------------
 * This function displays every distinct string that consists of
 * prefix followed by a permutation of the characters in suffix.
 * Two permutations with the same prefix are identical only if
 * they continue with the same character, so duplicates arise
 * exactly when the same letter is chosen twice as the next
 * character.  The loop therefore uses a character of the suffix
 * only at its first occurrence: FindChar returns the index of the
 * first occurrence, and any later copy of the letter is skipped.
 */

static void RecursivePermute(string prefix, string suffix)
{
    int i, n;
    char ch;
    string rest;

    n = StringLength(suffix);
    if (n == 0) {
        printf("%s\n", prefix);
    } else {
        for (i = 0; i < n; i++) {
            ch = IthChar(suffix, i);
            if (FindChar(ch, suffix, 0) == i) {
                rest = Concat(SubString(suffix, 0, i - 1),
                              SubString(suffix, i + 1, n - 1));
                RecursivePermute(Concat(prefix, CharToString(ch)), rest);
            }
        }
    }
}
