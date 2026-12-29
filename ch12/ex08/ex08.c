/*
 * File: ex08.c
 * ------------
 * Chapter 12, programming exercise 8.
 * This file defines the function CListAcronym, which takes a string
 * represented as a list of characters and returns the string formed
 * by the first letter of each of its words.  The function is a
 * client of the clstring.h interface of exercise 7 (found in the
 * folder ../ex07) and calls only the functions exported by it; it
 * makes no direct use of list.h.  The test program converts the
 * lines typed by the user.
 */

#include <stdio.h>
#include "genlib.h"
#include "simpio.h"
#include "strlib.h"
#include "clstring.h"

/* Private function prototypes */

static listADT CListAcronym(listADT s);
static int CListFindSpace(listADT s, int start);

/* Main program */

int main(void)
{
    string line;

    printf("This program builds acronyms; a blank line stops it.\n");
    while (TRUE) {
        printf("Enter a phrase: ");
        line = GetLine();
        if (StringEqual(line, "")) break;
        printf("Acronym: %s\n",
               CListToString(CListAcronym(StringToCList(line))));
    }
    return (0);
}

/*
 * Function: CListAcronym
 * Usage: acronym = CListAcronym(s);
 * ---------------------------------
 * Returns the string consisting of the first character of each
 * word in s, where the words are assumed to be separated by exactly
 * one space, with no other spaces or punctuation.  The recursive
 * formulation is the following:
 *
 *   1. The acronym of the empty string is the empty string.
 *   2. The acronym of a single word is its first character.
 *   3. The acronym of several words is the first character of s
 *      followed by the acronym of what comes after the first space.
 */

static listADT CListAcronym(listADT s)
{
    int len, sp;
    listADT first;

    len = CListLength(s);
    if (len == 0) return (StringToCList(""));
    first = CharToCList(CListIthChar(s, 0));
    sp = CListFindSpace(s, 0);
    if (sp == -1) return (first);
    return (CListConcat(first,
                        CListAcronym(CListSubString(s, sp + 1, len - 1))));
}

/*
 * Function: CListFindSpace
 * Usage: index = CListFindSpace(s, start);
 * ----------------------------------------
 * Returns the index of the first space in s at or after position
 * start, or -1 if there is none.
 */

static int CListFindSpace(listADT s, int start)
{
    if (start >= CListLength(s)) return (-1);
    if (CListIthChar(s, start) == ' ') return (start);
    return (CListFindSpace(s, start + 1));
}
