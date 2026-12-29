/*
 * File: ex07.c
 * ------------
 * Chapter 12, programming exercise 7.
 * Test program for the clstring.h interface, which simulates
 * strings by means of lists of characters.  The program reads two
 * strings and two index positions and shows, for every function of
 * the interface, the value it returns next to the value returned
 * by the corresponding function of strlib.h (when there is one).
 * The input ends with a blank line in place of the first string.
 */

#include <stdio.h>
#include "genlib.h"
#include "simpio.h"
#include "strlib.h"
#include "list.h"
#include "clstring.h"

/* Private function prototypes */

static int Sign(int n);

/* Main program */

int main(void)
{
    string str1, str2;
    listADT s1, s2;
    int n1, n2;

    while (TRUE) {
        printf("First string (blank line to stop): ");
        str1 = GetLine();
        if (StringEqual(str1, "")) break;
        printf("Second string: ");
        str2 = GetLine();
        printf("First index: ");
        n1 = GetInteger();
        printf("Second index: ");
        n2 = GetInteger();
        s1 = StringToCList(str1);
        s2 = StringToCList(str2);
        printf("CListToString(s1)            = \"%s\"\n",
               CListToString(s1));
        printf("CListToString(s2)            = \"%s\"\n",
               CListToString(s2));
        printf("CListLength(s1)              = %d   (strlib: %d)\n",
               CListLength(s1), StringLength(str1));
        printf("CListLength(s2)              = %d   (strlib: %d)\n",
               CListLength(s2), StringLength(str2));
        printf("CListConcat(s1, s2)          = \"%s\"   (strlib: \"%s\")\n",
               CListToString(CListConcat(s1, s2)), Concat(str1, str2));
        printf("CListSubString(s1, %d, %d)     = \"%s\"   (strlib: \"%s\")\n",
               n1, n2, CListToString(CListSubString(s1, n1, n2)),
               SubString(str1, n1, n2));
        if (n1 >= 0 && n1 < StringLength(str1)) {
            printf("CListIthChar(s1, %d)          = '%c'   (strlib: '%c')\n",
                   n1, CListIthChar(s1, n1), IthChar(str1, n1));
            printf("CharToCList of that char     = \"%s\"\n",
                   CListToString(CharToCList(CListIthChar(s1, n1))));
        } else {
            printf("CListIthChar(s1, %d): index out of range, not called\n",
                   n1);
        }
        printf("sign of CListCompare(s1, s2) = %d   (strlib: %d)\n",
               Sign(CListCompare(s1, s2)),
               Sign(StringCompare(str1, str2)));
        printf("s1 after all the calls       = \"%s\"\n",
               CListToString(s1));
    }
    return (0);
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
