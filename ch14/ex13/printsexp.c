/*
 * File: printsexp.c
 * -----------------
 * Exercise 14.13: this file implements PrintSexp as a client of
 * sexp.h.
 */

#include <stdio.h>
#include "genlib.h"
#include "strlib.h"
#include "sexp.h"
#include "printsexp.h"

/*
 * Implementation notes: PrintSexp
 * -------------------------------
 * Atoms and numbers print as themselves and NIL as an empty pair
 * of parentheses, the form in which ReadSexp reads it.  A dotted
 * pair is the first cell of a list: the function prints the car of
 * each cell of the chain, calling itself for the elements, with
 * one space between elements.
 *
 * The exercise allows assuming that every cdr is a dotted pair or
 * NIL.  If a chain ends with something else, the function still
 * shows it, in the traditional notation (a b . c).
 */

void PrintSexp(sexpADT sx)
{
    sexpADT cell;

    switch (SexpType(sx)) {
      case NilType:
        printf("()");
        break;
      case NumberType:
        printf("%d", SexpToNumber(sx));
        break;
      case AtomType:
        printf("%s", AtomToString(sx));
        break;
      case DtprType:
        printf("(");
        PrintSexp(Car(sx));
        for (cell = Cdr(sx); SexpType(cell) == DtprType; cell = Cdr(cell)) {
            printf(" ");
            PrintSexp(Car(cell));
        }
        if (cell != NIL) {
            printf(" . ");
            PrintSexp(cell);
        }
        printf(")");
        break;
    }
}
