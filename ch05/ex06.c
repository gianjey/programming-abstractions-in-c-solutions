/*
 * File: ex06.c
 * ------------
 * Chapter 5, exercise 6.  This program defines ListSubsets, which
 * displays all the subsets of a set of characters represented as
 * a string of letters.
 */

#include <stdio.h>
#include "genlib.h"
#include "simpio.h"
#include "strlib.h"

/* Private function prototypes */

static void ListSubsets(string set);
static void RecursiveSubsets(string chosen, string rest);

/* Main program */

int main(void)
{
    string set;

    printf("This program lists all subsets of a set.\n");
    printf("Enter a string representing a set: ");
    set = GetLine();
    ListSubsets(set);
    return (0);
}

/*
 * Function: ListSubsets
 * Usage: ListSubsets(set);
 * ------------------------
 * This function displays every subset of the characters in set,
 * one per line, enclosed in curly braces.  A set of N characters
 * produces 2^N lines; the last one is the empty set.
 */

static void ListSubsets(string set)
{
    RecursiveSubsets("", set);
}

/*
 * Function: RecursiveSubsets
 * Usage: RecursiveSubsets(chosen, rest);
 * --------------------------------------
 * This function displays every subset that contains all the
 * characters in chosen together with some subset of the characters
 * in rest.  If rest is empty there is only one such subset.
 * Otherwise the subsets divide into those that include the first
 * character of rest, which are listed first, and those that leave
 * it out.
 */

static void RecursiveSubsets(string chosen, string rest)
{
    string tail;

    if (StringLength(rest) == 0) {
        printf("{%s}\n", chosen);
    } else {
        tail = SubString(rest, 1, StringLength(rest) - 1);
        RecursiveSubsets(Concat(chosen, CharToString(IthChar(rest, 0))),
                         tail);
        RecursiveSubsets(chosen, tail);
    }
}
