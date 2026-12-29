/*
 * File: ex14.c
 * ------------
 * Exercise 14.14: Flatten, a function that collects all the atomic
 * values of an s-expression into a single list, in the order in
 * which they are printed.  It is written as a client of sexp.h
 * (the implementation is in ex11).
 *
 * The test program reads s-expressions with ReadSexp (ex12) and
 * prints the flattened lists with PrintSexp (ex13).  Enter "quit"
 * to stop.
 */

#include <stdio.h>
#include "genlib.h"
#include "strlib.h"
#include "simpio.h"
#include "exception.h"
#include "scanadt.h"
#include "sexp.h"
#include "readsexp.h"
#include "printsexp.h"

/* Function prototypes */

sexpADT Flatten(sexpADT sx);
static sexpADT FlattenOnto(sexpADT sx, sexpADT tail);

/* Main program */

int main(void)
{
    scannerADT scanner;
    string line;

    printf("This program flattens s-expressions.\n");
    scanner = NewScanner();
    SetScannerSpaceOption(scanner, IgnoreSpaces);
    while (TRUE) {
        printf("=> ");
        line = GetLine();
        if (line == NULL || StringEqual(line, "quit")) break;
        try {
            SetScannerString(scanner, line);
            while (MoreTokensExist(scanner)) {
                PrintSexp(Flatten(ReadSexp(scanner)));
                printf("\n");
            }
          except(ErrorException)
            printf("Error: %s\n", (string) GetExceptionValue());
        } endtry
    }
    return (0);
}

/*
 * Function: Flatten
 * Usage: list = Flatten(sx);
 * --------------------------
 * This function returns a new list of all the numeric and
 * symbolic atoms contained in sx at any depth, in the order of
 * its printed form and without the inner parentheses.  Empty
 * lists inside sx contain no atoms and leave no trace; if sx
 * contains no atoms at all, the result is NIL.  The argument is
 * not changed.
 */

sexpADT Flatten(sexpADT sx)
{
    return (FlattenOnto(sx, NIL));
}

/*
 * Function: FlattenOnto
 * Usage: list = FlattenOnto(sx, tail);
 * ------------------------------------
 * This function returns the list of the atoms of sx followed by
 * the elements of the list tail, which is already flat.  Passing
 * along the list that must come after makes it unnecessary to
 * append lists:
 *
 * - NIL contributes nothing, so the result is tail;
 * - an atom or a number goes in front of tail;
 * - for a dotted pair, the atoms of the cdr are put in front of
 *   tail first, and the atoms of the car in front of that.
 */

static sexpADT FlattenOnto(sexpADT sx, sexpADT tail)
{
    switch (SexpType(sx)) {
      case NilType:
        return (tail);
      case NumberType:
      case AtomType:
        return (Cons(sx, tail));
      case DtprType:
        return (FlattenOnto(Car(sx), FlattenOnto(Cdr(sx), tail)));
    }
    Error("Illegal s-expression type");
    return (NIL);
}
