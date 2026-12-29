/*
 * File: ex09.c
 * ------------
 * Chapter 4, programming exercise 9.
 * This program tests Reverse, a recursive function that returns
 * its argument with the characters in the opposite order.  The
 * function contains no iterative constructs.
 */

#include <stdio.h>
#include "genlib.h"
#include "simpio.h"
#include "strlib.h"

/* Function prototypes */

string Reverse(string str);

/* Main program */

int main(void)
{
    string line;

    printf("%s\n", Reverse("program"));
    printf("Enter a string: ");
    line = GetLine();
    printf("Reversed: \"%s\"\n", Reverse(line));
    return 0;
}

/*
 * Function: Reverse
 * Usage: rev = Reverse(str);
 * --------------------------
 * Returns a new string with the characters of str in reverse
 * order.  The empty string is its own reverse.  For any other
 * string, the result is the reverse of everything after the
 * first character, followed by the first character.  The rest of
 * the string is the string that starts at address str + 1, so no
 * copy of it is needed.
 */

string Reverse(string str)
{
    if (str[0] == '\0') {
        return (CopyString(""));
    } else {
        return (Concat(Reverse(str + 1), CharToString(str[0])));
    }
}
