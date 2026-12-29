/*
 * File: ex06.c
 * ------------
 * Chapter 3, programming exercise 6.
 * This file defines the predicate IsPalindrome and a test program
 * for it.  The test first runs a fixed table of cases whose
 * answers are known and then lets the user try other words.
 * The comparison looks at the characters exactly as they are, so
 * "Level" is not a palindrome while "level" is.
 */

#include <stdio.h>
#include "genlib.h"
#include "simpio.h"
#include "strlib.h"

/* Private function prototypes */

static bool IsPalindrome(string str);
static void RunFixedTests(void);

/* Main program */

int main(void)
{
    string word;

    RunFixedTests();
    printf("Now try your own words (blank line to stop).\n");
    while (TRUE) {
        printf("Word: ");
        word = GetLine();
        if (word == NULL || StringLength(word) == 0) break;
        printf("\"%s\" is%s a palindrome.\n", word,
               IsPalindrome(word) ? "" : " not");
    }
    return 0;
}

/*
 * Function: IsPalindrome
 * Usage: if (IsPalindrome(str)) . . .
 * -----------------------------------
 * Returns TRUE if str reads the same in both directions.  The
 * empty string and one-character strings are palindromes.
 */

static bool IsPalindrome(string str)
{
    int i, len;

    len = StringLength(str);
    for (i = 0; i < len / 2; i++) {
        if (IthChar(str, i) != IthChar(str, len - i - 1)) return (FALSE);
    }
    return (TRUE);
}

/*
 * Function: RunFixedTests
 * Usage: RunFixedTests();
 * -----------------------
 * Calls IsPalindrome on a table of strings and checks each result
 * against the expected one.  The table covers even and odd
 * lengths, the empty string, a single character, and words that
 * fail at the ends and in the middle.
 */

static void RunFixedTests(void)
{
    static struct {
        string word;
        bool expected;
    } tests[] = {
        { "level", TRUE }, { "noon", TRUE }, { "", TRUE }, { "x", TRUE },
        { "aa", TRUE }, { "ab", FALSE }, { "racecar", TRUE },
        { "palindrome", FALSE }, { "abca", FALSE }, { "abcda", FALSE },
        { "Level", FALSE }, { "redivider", TRUE }, { "abccbx", FALSE },
    };
    int i, n, nErrors;
    bool result;

    n = sizeof tests / sizeof tests[0];
    nErrors = 0;
    for (i = 0; i < n; i++) {
        result = IsPalindrome(tests[i].word);
        printf("IsPalindrome(\"%s\") = %s", tests[i].word,
               result ? "TRUE" : "FALSE");
        if (result != tests[i].expected) {
            printf("   <-- WRONG");
            nErrors++;
        }
        printf("\n");
    }
    printf("%d of %d fixed tests failed.\n", nErrors, n);
}
