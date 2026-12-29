/*
 * File: ex13.c
 * ------------
 * Exercise 14.13: test program for PrintSexp (printsexp.c).  First
 * it prints a few s-expressions built directly with the functions
 * of sexp.h; then it reads s-expressions with ReadSexp (exercise
 * 12) and prints them back, which should reproduce the input in a
 * uniform spacing.  Enter "quit" to stop.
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

/* Private function prototypes */

static void PrintBuiltExamples(void);

/* Main program */

int main(void)
{
    scannerADT scanner;
    string line;

    PrintBuiltExamples();
    printf("Enter s-expressions to print them back.\n");
    scanner = NewScanner();
    SetScannerSpaceOption(scanner, IgnoreSpaces);
    while (TRUE) {
        printf("=> ");
        line = GetLine();
        if (line == NULL || StringEqual(line, "quit")) break;
        try {
            SetScannerString(scanner, line);
            while (MoreTokensExist(scanner)) {
                PrintSexp(ReadSexp(scanner));
                printf("\n");
            }
          except(ErrorException)
            printf("Error: %s\n", (string) GetExceptionValue());
        } endtry
    }
    return (0);
}

/*
 * Function: PrintBuiltExamples
 * Usage: PrintBuiltExamples();
 * ----------------------------
 * This function prints s-expressions created without the reader:
 * the nested list used as the example in the book, the single
 * values, and a pair whose cdr is not a list.
 */

static void PrintBuiltExamples(void)
{
    sexpADT numbers, words;

    numbers = Cons(NumberToSexp(1), Cons(NumberToSexp(2), NIL));
    words = Cons(StringToAtom("buckle"),
                 Cons(StringToAtom("my"),
                      Cons(StringToAtom("shoe"), NIL)));
    PrintSexp(Cons(numbers, Cons(words, NIL)));
    printf("\n");
    PrintSexp(NIL);
    printf("\n");
    PrintSexp(NumberToSexp(-17));
    printf("\n");
    PrintSexp(StringToAtom("shoe"));
    printf("\n");
    PrintSexp(Cons(NIL, Cons(Cons(NIL, NIL), NIL)));
    printf("\n");
    PrintSexp(Cons(StringToAtom("a"),
                   Cons(StringToAtom("b"), StringToAtom("c"))));
    printf("\n");
}
