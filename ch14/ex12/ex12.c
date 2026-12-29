/*
 * File: ex12.c
 * ------------
 * Exercise 14.12: test program for ReadSexp (readsexp.c).  It reads
 * lines, each holding one or more s-expressions, and shows the
 * structure that ReadSexp built for each of them.  To make every
 * dotted pair visible, and to keep this test independent of the
 * PrintSexp function of exercise 13, the structure is displayed
 * in full dotted-pair notation: the list (a b) appears as
 * (a . (b . NIL)).  Numbers are preceded by # to tell them from
 * atoms.  Enter "quit" to stop.
 */

#include <stdio.h>
#include "genlib.h"
#include "strlib.h"
#include "simpio.h"
#include "exception.h"
#include "scanadt.h"
#include "sexp.h"
#include "readsexp.h"

/* Private function prototypes */

static void DisplayStructure(sexpADT sx);

/* Main program */

int main(void)
{
    scannerADT scanner;
    sexpADT sx;
    string line;

    printf("This program reads s-expressions.\n");
    scanner = NewScanner();
    SetScannerSpaceOption(scanner, IgnoreSpaces);
    while (TRUE) {
        printf("=> ");
        line = GetLine();
        if (line == NULL || StringEqual(line, "quit")) break;
        try {
            SetScannerString(scanner, line);
            while (MoreTokensExist(scanner)) {
                sx = ReadSexp(scanner);
                DisplayStructure(sx);
                printf("\n");
            }
          except(ErrorException)
            printf("Error: %s\n", (string) GetExceptionValue());
        } endtry
    }
    return (0);
}

/*
 * Function: DisplayStructure
 * Usage: DisplayStructure(sx);
 * ----------------------------
 * This function displays sx with every dotted pair written out
 * as (car . cdr).
 */

static void DisplayStructure(sexpADT sx)
{
    switch (SexpType(sx)) {
      case NilType:
        printf("NIL");
        break;
      case NumberType:
        printf("#%d", SexpToNumber(sx));
        break;
      case AtomType:
        printf("%s", AtomToString(sx));
        break;
      case DtprType:
        printf("(");
        DisplayStructure(Car(sx));
        printf(" . ");
        DisplayStructure(Cdr(sx));
        printf(")");
        break;
    }
}
