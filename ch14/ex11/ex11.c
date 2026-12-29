/*
 * File: ex11.c
 * ------------
 * Exercise 14.11: test program for the implementation of the
 * sexp.h interface (sexp.c).  It builds by hand the nested list
 *
 *     ((1 2) (buckle my shoe))
 *
 * used as the example in the book, walks through it with Car and
 * Cdr, and checks the type of every part, the uniqueness of atoms
 * and the errors raised by the selectors.  It prints one line per
 * check and a final count of the failures.
 */

#include <stdio.h>
#include "genlib.h"
#include "strlib.h"
#include "exception.h"
#include "sexp.h"

/* Private variable: number of checks that failed */

static int failures = 0;

/* Private function prototypes */

static void Check(string description, bool condition);
static bool RaisesError(int which, sexpADT sx);
static int ListLength(sexpADT list);

/* Main program */

int main(void)
{
    sexpADT numbers, words, list, atom;

    numbers = Cons(NumberToSexp(1), Cons(NumberToSexp(2), NIL));
    words = Cons(StringToAtom("buckle"),
                 Cons(StringToAtom("my"),
                      Cons(StringToAtom("shoe"), NIL)));
    list = Cons(numbers, Cons(words, NIL));

    Check("NIL has type NilType", SexpType(NIL) == NilType);
    Check("a number has type NumberType",
          SexpType(NumberToSexp(7)) == NumberType);
    Check("an atom has type AtomType",
          SexpType(StringToAtom("shoe")) == AtomType);
    Check("a pair has type DtprType", SexpType(list) == DtprType);
    Check("the list has 2 elements", ListLength(list) == 2);
    Check("its first element has 2 elements", ListLength(Car(list)) == 2);
    Check("its second element has 3 elements",
          ListLength(Car(Cdr(list))) == 3);
    Check("the list ends with NIL", Cdr(Cdr(list)) == NIL);
    Check("first number is 1", SexpToNumber(Car(Car(list))) == 1);
    Check("second number is 2", SexpToNumber(Car(Cdr(Car(list)))) == 2);
    Check("negative numbers are kept",
          SexpToNumber(NumberToSexp(-45)) == -45);
    atom = Car(Car(Cdr(list)));
    Check("first word is buckle",
          StringEqual(AtomToString(atom), "buckle"));
    Check("third word is shoe",
          StringEqual(AtomToString(Car(Cdr(Cdr(Car(Cdr(list)))))), "shoe"));
    Check("atoms are unique: same name, same pointer",
          StringToAtom("buckle") == atom);
    Check("the name is copied: a different string object still matches",
          StringToAtom(Concat("buc", "kle")) == atom);
    Check("atoms with different names are different",
          StringToAtom("my") != StringToAtom("shoe"));
    Check("numbers are not unique",
          NumberToSexp(3) != NumberToSexp(3));
    Check("Cons keeps its arguments",
          Car(Cons(atom, list)) == atom && Cdr(Cons(atom, list)) == list);
    Check("a dotted pair need not be a list",
          SexpToNumber(Cdr(Cons(atom, NumberToSexp(9)))) == 9);
    Check("Car of NIL is an error", RaisesError(0, NIL));
    Check("Cdr of an atom is an error", RaisesError(1, atom));
    Check("AtomToString of a number is an error",
          RaisesError(2, NumberToSexp(1)));
    Check("SexpToNumber of a pair is an error", RaisesError(3, list));

    if (failures == 0) {
        printf("All checks passed.\n");
    } else {
        printf("%d checks FAILED.\n", failures);
    }
    return (failures == 0 ? 0 : 1);
}

/*
 * Function: Check
 * Usage: Check(description, condition);
 * -------------------------------------
 * This function reports whether the condition holds and counts
 * the failures.
 */

static void Check(string description, bool condition)
{
    printf("%s  %s\n", condition ? "ok  " : "FAIL", description);
    if (!condition) failures++;
}

/*
 * Function: RaisesError
 * Usage: if (RaisesError(which, sx)) . . .
 * ----------------------------------------
 * This function applies one of the selectors to sx (0 = Car,
 * 1 = Cdr, 2 = AtomToString, 3 = SexpToNumber) and returns TRUE if
 * the selector calls Error.
 */

static bool RaisesError(int which, sexpADT sx)
{
    bool raised;

    raised = FALSE;
    try {
        switch (which) {
          case 0: Car(sx); break;
          case 1: Cdr(sx); break;
          case 2: AtomToString(sx); break;
          case 3: SexpToNumber(sx); break;
        }
      except(ErrorException)
        raised = TRUE;
    } endtry
    return (raised);
}

/*
 * Function: ListLength
 * Usage: n = ListLength(list);
 * ----------------------------
 * This function returns the number of elements in a list, that
 * is, the number of dotted pairs linked through their cdr fields.
 */

static int ListLength(sexpADT list)
{
    if (list == NIL) return (0);
    return (1 + ListLength(Cdr(list)));
}
