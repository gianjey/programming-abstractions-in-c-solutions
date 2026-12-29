/*
 * File: ex05.c
 * ------------
 * Chapter 3, programming exercise 5.
 * This file implements the function Capitalize on top of the
 * strlib.h string model and a test program that reads strings
 * from the user and displays their capitalized form.
 */

#include <stdio.h>
#include <ctype.h>
#include "genlib.h"
#include "simpio.h"
#include "strlib.h"

/* Private function prototypes */

static string Capitalize(string str);

/* Main program */

int main(void)
{
    string line;

    printf("This program capitalizes strings.\n");
    printf("Enter a blank line to stop.\n");
    while (TRUE) {
        printf("String: ");
        line = GetLine();
        if (line == NULL || StringLength(line) == 0) break;
        printf("Capitalize(\"%s\") = \"%s\"\n", line, Capitalize(line));
    }
    return 0;
}

/*
 * Function: Capitalize
 * Usage: s = Capitalize(str);
 * ---------------------------
 * Returns a new string in which the first character of str is in
 * upper case (if it is a letter) and every other letter is in
 * lower case.  Nonletters are copied unchanged and str itself is
 * not modified.
 */

static string Capitalize(string str)
{
    string lower;
    int len;

    len = StringLength(str);
    if (len == 0) return (CopyString(str));
    lower = ConvertToLowerCase(str);
    return (Concat(CharToString(toupper(IthChar(lower, 0))),
                   SubString(lower, 1, len - 1)));
}
