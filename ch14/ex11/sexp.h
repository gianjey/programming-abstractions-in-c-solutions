/*
 * File: sexp.h
 * ------------
 * Exercise 14.11: interface for s-expressions, the general list
 * structure of the language LISP.  The names and prototypes are
 * those of the sexp.h interface given in the book for this
 * exercise (Figure 14-10); the exercise is to implement it, which
 * is done in sexp.c.
 */

#ifndef _sexp_h
#define _sexp_h

#include "genlib.h"

/*
 * Constant: NIL
 * -------------
 * The empty list, which also marks the end of every list.  It is
 * the same as NULL.
 */

#define NIL NULL

/*
 * Type: sexpADT
 * -------------
 * An s-expression is one of the following:
 *
 * 1. The constant NIL
 * 2. A number, defined by its value
 * 3. An atom, defined uniquely by its name
 * 4. A dotted pair of two s-expressions
 */

typedef struct sexpCDT *sexpADT;

/*
 * Type: sexpTypeT
 * ---------------
 * The possible types of an s-expression.
 */

typedef enum { NilType, NumberType, AtomType, DtprType } sexpTypeT;

/*
 * Function: SexpType
 * Usage: type = SexpType(sx);
 * ---------------------------
 * This function returns the type of the s-expression sx.
 */

sexpTypeT SexpType(sexpADT sx);

/*
 * Functions: Car, Cdr
 * Usage: car = Car(sx);
 *        cdr = Cdr(sx);
 * ---------------------
 * These functions return the first and the second component of
 * sx, which must be a dotted pair.
 */

sexpADT Car(sexpADT sx);
sexpADT Cdr(sexpADT sx);

/*
 * Function: Cons
 * Usage: sx = Cons(car, cdr);
 * ---------------------------
 * This function creates a new dotted pair with the given
 * components.
 */

sexpADT Cons(sexpADT car, sexpADT cdr);

/*
 * Function: StringToAtom
 * Usage: atom = StringToAtom(str);
 * --------------------------------
 * This function returns the atom whose name is str.  Atoms are
 * unique: calling the function again with an equal string returns
 * the very same s-expression, so atoms can be compared with ==.
 */

sexpADT StringToAtom(string name);

/*
 * Function: AtomToString
 * Usage: str = AtomToString(atom);
 * --------------------------------
 * This function returns the name of an atom.
 */

string AtomToString(sexpADT atom);

/*
 * Functions: NumberToSexp, SexpToNumber
 * Usage: sx = NumberToSexp(n);
 *        n = SexpToNumber(sx);
 * -------------------------------------
 * NumberToSexp creates a new s-expression of type NumberType with
 * the value n; SexpToNumber returns the value of a numeric
 * s-expression.
 */

sexpADT NumberToSexp(int n);
int SexpToNumber(sexpADT sx);

#endif
