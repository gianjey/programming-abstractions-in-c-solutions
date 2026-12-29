/*
 * File: ex12.c
 * ------------
 * Chapter 10, exercise 12.
 *
 * Test of the vector.h interface of exercise 11.  The program
 * reads a list of strings, one per line, ending with a blank
 * line (or the end of the input), and inserts each of them
 * into a vector with InsertSorted, which keeps the vector in
 * alphabetical order at all times.  It reports the position at
 * which each string was inserted and finally lists the vector.
 *
 * The program uses only the interface, so it can be linked
 * with either implementation from the ex11 folder.
 */

#include <stdio.h>
#include <ctype.h>
#include "genlib.h"
#include "simpio.h"
#include "strlib.h"
#include "vector.h"

/* Private function prototypes */

static int InsertSorted(vectorADT vec, string str);
static int CompareAlphabetically(string s1, string s2);
static void DisplayVector(vectorADT vec);

/* Main program */

int main(void)
{
    vectorADT vec;
    string line;
    int pos;

    vec = NewVector();
    printf("Enter strings, one per line; a blank line ends the list.\n");
    while (TRUE) {
        printf("> ");
        line = GetLine();
        if (line == NULL || StringLength(line) == 0) break;
        pos = InsertSorted(vec, line);
        printf("  inserted at position %d\n", pos);
    }
    printf("\nStrings in alphabetical order (%d):\n", VectorLength(vec));
    DisplayVector(vec);
    FreeVector(vec);
    return (0);
}

/*
 * Function: InsertSorted
 * Usage: pos = InsertSorted(vec, str);
 * ------------------------------------
 * Inserts str into the vector vec, whose elements must be
 * strings in alphabetical order, at the position that keeps
 * the order, and returns that position.  A string equal to
 * elements already present is placed after them.
 *
 * The position is found by binary search.  At every step the
 * elements before lh are known to be less than or equal to str
 * and those from rh on to be greater; when lh meets rh, that
 * index is the first element greater than str, which is where
 * the new string belongs (the length of the vector if there is
 * no such element).
 */

static int InsertSorted(vectorADT vec, string str)
{
    int lh, rh, mid;

    lh = 0;
    rh = VectorLength(vec);
    while (lh < rh) {
        mid = (lh + rh) / 2;
        if (CompareAlphabetically(str, NthElement(vec, mid)) < 0) {
            rh = mid;
        } else {
            lh = mid + 1;
        }
    }
    InsertElement(vec, str, lh);
    return (lh);
}

/*
 * Function: CompareAlphabetically
 * Usage: sign = CompareAlphabetically(s1, s2);
 * --------------------------------------------
 * Compares two strings as a dictionary would, without regard
 * to the case of the letters, and returns a negative number,
 * zero or a positive number according to whether s1 comes
 * before, with or after s2.  Strings that differ only in case
 * are then put in order by their character codes, so that the
 * result is zero only for identical strings.
 */

static int CompareAlphabetically(string s1, string s2)
{
    int i, c1, c2;

    for (i = 0; s1[i] != '\0' && s2[i] != '\0'; i++) {
        c1 = tolower((unsigned char) s1[i]);
        c2 = tolower((unsigned char) s2[i]);
        if (c1 != c2) return (c1 - c2);
    }
    if (s1[i] != s2[i]) {
        return ((unsigned char) s1[i] - (unsigned char) s2[i]);
    }
    return (StringCompare(s1, s2));
}

/*
 * Function: DisplayVector
 * Usage: DisplayVector(vec);
 * --------------------------
 * Displays the strings in the vector, one per line.
 */

static void DisplayVector(vectorADT vec)
{
    int i;

    for (i = 0; i < VectorLength(vec); i++) {
        printf("%3d. %s\n", i, (string) NthElement(vec, i));
    }
}
