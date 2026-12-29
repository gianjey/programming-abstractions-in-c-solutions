/*
 * File: ex01.c
 * ------------
 * Chapter 15, exercise 1.
 * This file implements GetIntSet and PrintIntSet, which read
 * and display a set of integers written in the usual notation:
 * the elements between curly braces, separated by commas, and
 * {} for the empty set.  The main program is a small test that
 * reads sets and echoes them until the user enters a blank line.
 *
 * The set, iterator and scanner packages in setlib/ follow the
 * interfaces of the book (set.h, iterator.h, scanadt.h).
 */

#include <stdio.h>
#include <ctype.h>
#include "genlib.h"
#include "simpio.h"
#include "strlib.h"
#include "set.h"
#include "iterator.h"
#include "scanadt.h"

/* Private function prototypes */

static setADT GetIntSet(void);
static void PrintIntSet(setADT set);
static setADT ParseIntSet(string line);
static bool IsNumber(string token);

/* Main program */

int main(void)
{
    setADT set;

    printf("This program reads sets of integers such as {3, 1, 2}.\n");
    printf("Enter a blank line to stop.\n");
    while (TRUE) {
        printf("Enter a set: ");
        set = GetIntSet();
        if (set == NULL) break;
        PrintIntSet(set);
        printf("  (%d element%s)\n", NElements(set),
               (NElements(set) == 1) ? "" : "s");
        FreeSet(set);
    }
    return (0);
}

/*
 * Function: GetIntSet
 * Usage: set = GetIntSet();
 * -------------------------
 * This function reads a line from the user and returns the set
 * of integers written on it.  Spaces are ignored and an element
 * may be preceded by a minus sign.  If the line is not a legal
 * set, the function explains what is wrong and asks again.  As
 * a convenience for the test program, a blank line makes the
 * function return NULL.
 */

static setADT GetIntSet(void)
{
    string line;
    setADT set;
    int i;

    while (TRUE) {
        line = GetLine();
        for (i = 0; isspace((unsigned char) line[i]); i++) {
            /* Empty */
        }
        if (line[i] == '\0') {
            FreeBlock(line);
            return (NULL);
        }
        set = ParseIntSet(line);
        FreeBlock(line);
        if (set != NULL) return (set);
        printf("Retry: ");
    }
}

/*
 * Function: PrintIntSet
 * Usage: PrintIntSet(set);
 * ------------------------
 * This function displays the integer set on the screen, in
 * increasing order, without a newline at the end.
 */

static void PrintIntSet(setADT set)
{
    iteratorADT iterator;
    int element, count;

    if (GetSetClass(set) != IntSet) {
        Error("PrintIntSet: The elements of this set are not integers");
    }
    printf("{");
    count = 0;
    iterator = NewIterator(set);
    while (StepIterator(iterator, &element)) {
        if (count++ > 0) printf(", ");
        printf("%d", element);
    }
    FreeIterator(iterator);
    printf("}");
}

/*
 * Function: ParseIntSet
 * Usage: set = ParseIntSet(line);
 * -------------------------------
 * This function converts the text of a set into a setADT.  The
 * grammar is
 *
 *     set   ->  { }   |   { list }
 *     list  ->  integer   |   integer , list
 *
 * where an integer may have a minus sign in front of it.  If
 * the line does not follow the grammar, the function prints a
 * message and returns NULL.
 */

static setADT ParseIntSet(string line)
{
    scannerADT scanner;
    setADT set;
    string token, problem;
    bool done;

    scanner = NewScanner();
    SetScannerSpaceOption(scanner, IgnoreSpaces);
    SetScannerString(scanner, line);
    set = NewIntSet();
    problem = NULL;
    token = ReadToken(scanner);
    if (!StringEqual(token, "{")) {
        problem = "A set must begin with {";
    } else {
        token = ReadToken(scanner);
        if (!StringEqual(token, "}")) {
            SaveToken(scanner, token);
            done = FALSE;
            while (!done && problem == NULL) {
                token = ReadToken(scanner);
                if (StringEqual(token, "-")) {
                    token = ReadToken(scanner);
                    if (IsNumber(token)) {
                        AddIntElement(set, -StringToInteger(token));
                    } else {
                        problem = "A minus sign must be followed by a number";
                    }
                } else if (IsNumber(token)) {
                    AddIntElement(set, StringToInteger(token));
                } else {
                    problem = "An element must be an integer";
                }
                if (problem == NULL) {
                    token = ReadToken(scanner);
                    if (StringEqual(token, "}")) {
                        done = TRUE;
                    } else if (!StringEqual(token, ",")) {
                        problem = "Elements must be separated by commas "
                                  "and the set must end with }";
                    }
                }
            }
        }
        if (problem == NULL && MoreTokensExist(scanner)) {
            problem = "There is text after the closing }";
        }
    }
    FreeScanner(scanner);
    if (problem != NULL) {
        printf("%s.\n", problem);
        FreeSet(set);
        return (NULL);
    }
    return (set);
}

/*
 * Function: IsNumber
 * Usage: if (IsNumber(token)) . . .
 * ---------------------------------
 * This function returns TRUE if the token consists of digits
 * only and is short enough to fit in an int.
 */

static bool IsNumber(string token)
{
    int i;

    if (token[0] == '\0') return (FALSE);
    for (i = 0; token[i] != '\0'; i++) {
        if (!isdigit((unsigned char) token[i])) return (FALSE);
    }
    return (i <= 9);
}
