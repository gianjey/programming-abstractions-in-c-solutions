/*
 * File: ex02.c
 * ------------
 * Chapter 15, exercise 2.
 * This file implements GetStringSet and PrintStringSet, the
 * counterparts for sets of strings of the functions written for
 * exercise 1, and uses them in a test program that reads two
 * sets of strings and displays their union, their intersection
 * and their difference.
 *
 * The set, iterator and scanner packages in setlib/ follow the
 * interfaces of the book (set.h, iterator.h, scanadt.h).
 */

#include <stdio.h>
#include "genlib.h"
#include "simpio.h"
#include "strlib.h"
#include "set.h"
#include "iterator.h"
#include "scanadt.h"

/* Private function prototypes */

static setADT GetStringSet(void);
static void PrintStringSet(setADT set);
static setADT ParseStringSet(string line);
static bool IsPunctuation(string token);

/* Main program */

int main(void)
{
    setADT s1, s2, result;

    printf("Enter s1: ");
    s1 = GetStringSet();
    printf("Enter s2: ");
    s2 = GetStringSet();
    result = Union(s1, s2);
    printf("Union(s1, s2) = ");
    PrintStringSet(result);
    printf("\n");
    FreeSet(result);
    result = Intersection(s1, s2);
    printf("Intersection(s1, s2) = ");
    PrintStringSet(result);
    printf("\n");
    FreeSet(result);
    result = SetDifference(s1, s2);
    printf("SetDifference(s1, s2) = ");
    PrintStringSet(result);
    printf("\n");
    FreeSet(result);
    FreeSet(s1);
    FreeSet(s2);
    return (0);
}

/*
 * Function: GetStringSet
 * Usage: set = GetStringSet();
 * ----------------------------
 * This function reads a line from the user and returns the set
 * of strings written on it.  Each element is one token of the
 * scanner abstraction, that is, a run of letters and digits or
 * a single character of another kind; spaces are ignored.  If
 * the line is not a legal set, the function explains what is
 * wrong and asks again.  The result is a pointer set ordered by
 * StringCmpFn.
 */

static setADT GetStringSet(void)
{
    string line;
    setADT set;

    while (TRUE) {
        line = GetLine();
        set = ParseStringSet(line);
        FreeBlock(line);
        if (set != NULL) return (set);
        printf("Retry: ");
    }
}

/*
 * Function: PrintStringSet
 * Usage: PrintStringSet(set);
 * ---------------------------
 * This function displays a set of strings on the screen, in
 * the order of its comparison function, without a newline at
 * the end.
 */

static void PrintStringSet(setADT set)
{
    iteratorADT iterator;
    string element;
    int count;

    if (GetSetClass(set) != PtrSet) {
        Error("PrintStringSet: The elements of this set are not pointers");
    }
    printf("{");
    count = 0;
    iterator = NewIterator(set);
    while (StepIterator(iterator, &element)) {
        if (count++ > 0) printf(", ");
        printf("%s", element);
    }
    FreeIterator(iterator);
    printf("}");
}

/*
 * Function: ParseStringSet
 * Usage: set = ParseStringSet(line);
 * ----------------------------------
 * This function converts the text of a set into a setADT.  The
 * grammar is
 *
 *     set   ->  { }   |   { list }
 *     list  ->  token   |   token , list
 *
 * The three characters that give a set its structure (the two
 * braces and the comma) cannot be elements.  If the line does
 * not follow the grammar, the function prints a message and
 * returns NULL.
 */

static setADT ParseStringSet(string line)
{
    scannerADT scanner;
    setADT set;
    string token, problem;
    bool done;

    scanner = NewScanner();
    SetScannerSpaceOption(scanner, IgnoreSpaces);
    SetScannerString(scanner, line);
    set = NewPtrSet(StringCmpFn);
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
                if (StringEqual(token, "") || IsPunctuation(token)) {
                    problem = "An element is missing";
                } else {
                    AddPtrElement(set, token);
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
 * Function: IsPunctuation
 * Usage: if (IsPunctuation(token)) . . .
 * --------------------------------------
 * This function returns TRUE if the token is one of the three
 * that delimit a set and its elements.
 */

static bool IsPunctuation(string token)
{
    return (StringEqual(token, "{") || StringEqual(token, "}")
            || StringEqual(token, ","));
}
