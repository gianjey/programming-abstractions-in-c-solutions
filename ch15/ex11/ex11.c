/*
 * File: ex11.c
 * ------------
 * Chapter 15, exercise 11.
 * This program tests the simplified ctype.h of this folder,
 * which classifies characters by looking up a table of property
 * bits.  For every character code from 0 to 255, and for EOF,
 * it compares the five functions with definitions written
 * directly in terms of character ranges; it then lists the
 * characters that each function accepts.
 */

#include <stdio.h>
#include "genlib.h"
#include "ctype.h"

/* Private function prototypes */

static bool InRange(int ch, int low, int high);
static void ListCharacters(string name, bool (*fn)(int ch));

/* Main program */

int main(void)
{
    int ch, errors;
    bool digit, lower, upper;

    errors = 0;
    for (ch = EOF; ch <= 255; ch++) {
        digit = InRange(ch, '0', '9');
        lower = InRange(ch, 'a', 'z');
        upper = InRange(ch, 'A', 'Z');
        if (isdigit(ch) != digit) errors++;
        if (islower(ch) != lower) errors++;
        if (isupper(ch) != upper) errors++;
        if (isalpha(ch) != (lower || upper)) errors++;
        if (isalnum(ch) != (lower || upper || digit)) errors++;
    }
    printf("Codes -1 (EOF) to 255, five functions each: %d errors\n\n",
           errors);
    ListCharacters("isdigit", isdigit);
    ListCharacters("islower", islower);
    ListCharacters("isupper", isupper);
    ListCharacters("isalpha", isalpha);
    ListCharacters("isalnum", isalnum);
    return ((errors == 0) ? 0 : 1);
}

/*
 * Function: InRange
 * Usage: if (InRange(ch, low, high)) . . .
 * ----------------------------------------
 * This function returns TRUE if ch lies between low and high,
 * inclusive.
 */

static bool InRange(int ch, int low, int high)
{
    return (ch >= low && ch <= high);
}

/*
 * Function: ListCharacters
 * Usage: ListCharacters(name, fn);
 * --------------------------------
 * This function displays the name of a classification function
 * followed by all the characters for which it returns TRUE.
 */

static void ListCharacters(string name, bool (*fn)(int ch))
{
    int ch, count;

    printf("%s: ", name);
    count = 0;
    for (ch = 0; ch <= 255; ch++) {
        if (fn(ch)) {
            printf("%c", ch);
            count++;
        }
    }
    printf("  (%d)\n", count);
}
