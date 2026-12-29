/*
 * File: readsexp.c
 * ----------------
 * Exercise 14.12: this file implements ReadSexp as a recursive-
 * descent parser.  It is a client of sexp.h: s-expressions are
 * built only with NumberToSexp, StringToAtom and Cons.
 *
 * One addition to the grammar of the exercise: a punctuation
 * character other than a parenthesis, such as + or =, is accepted
 * as a symbolic atom with a one-character name.  This makes it
 * possible to read lists like (= y (* 3 (+ x 1))), the form that
 * exercise 15 uses for expressions.
 */

#include <stdio.h>
#include <ctype.h>
#include "genlib.h"
#include "strlib.h"
#include "scanadt.h"
#include "sexp.h"
#include "readsexp.h"

/* Private function prototypes */

static sexpADT ReadList(scannerADT scanner);
static bool IsInteger(string token);

/* Exported entries */

/*
 * Implementation notes: ReadSexp
 * ------------------------------
 * The first token selects the rule for S.  An open parenthesis
 * starts a list, whose elements and closing parenthesis are read
 * by ReadList; this also covers the rule S -> ( ), because
 * ReadList returns NIL when it finds the closing parenthesis at
 * once.
 */

sexpADT ReadSexp(scannerADT scanner)
{
    string token;

    token = ReadToken(scanner);
    if (StringEqual(token, "")) {
        Error("ReadSexp: unexpected end of input");
    } else if (StringEqual(token, "(")) {
        return (ReadList(scanner));
    } else if (StringEqual(token, ")")) {
        Error("ReadSexp: unexpected )");
    } else if (isdigit((unsigned char) token[0])) {
        if (!IsInteger(token)) Error("ReadSexp: illegal number %s", token);
        return (NumberToSexp(StringToInteger(token)));
    }
    return (StringToAtom(token));
}

/* Private functions */

/*
 * Function: ReadList
 * Usage: list = ReadList(scanner);
 * --------------------------------
 * This function reads the rest of a list whose open parenthesis
 * has already been consumed, up to and including the matching
 * close parenthesis.  It implements the rules for L: a list of
 * s-expressions is one s-expression (the car of a new dotted pair)
 * followed by the list of the remaining ones (its cdr), and the
 * chain ends with NIL at the close parenthesis.
 */

static sexpADT ReadList(scannerADT scanner)
{
    sexpADT car, cdr;
    string token;

    token = ReadToken(scanner);
    if (StringEqual(token, ")")) return (NIL);
    if (StringEqual(token, "")) Error("ReadSexp: missing )");
    SaveToken(scanner, token);
    car = ReadSexp(scanner);
    cdr = ReadList(scanner);
    return (Cons(car, cdr));
}

/*
 * Function: IsInteger
 * Usage: if (IsInteger(token)) . . .
 * ----------------------------------
 * This function returns TRUE if token consists only of digits.
 */

static bool IsInteger(string token)
{
    int i;

    for (i = 0; token[i] != '\0'; i++) {
        if (!isdigit((unsigned char) token[i])) return (FALSE);
    }
    return (i > 0);
}
