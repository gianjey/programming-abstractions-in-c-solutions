/*
 * File: ex05.c
 * -----------
 * Chapter 11, exercise 5.  Test program for InsertSymbol, which
 * adds a temporary definition of a key that hides the earlier ones
 * until DeleteSymbol removes it.  The program imitates the way a
 * variable named x is redefined by nested function calls and then
 * checks a larger table.  Each check is reported as it is made.
 */

#include <stdio.h>
#include "genlib.h"
#include "strlib.h"
#include "symtab.h"

/* Constants */

#define NKeys 500
#define NLevels 3

/* Private function prototypes */

static void Check(string what, bool ok);
static void ShowX(symtabADT table);

/* Private variable: number of failed checks */

static int nFailures = 0;

/* Main program */

int main(void)
{
    symtabADT table;
    static int numbers[NLevels][NKeys];
    int i, level;
    bool ok;

    table = NewSymbolTable();
    Enter(table, "x", "global x");
    Enter(table, "y", "global y");
    ShowX(table);
    InsertSymbol(table, "x", "x local to f");
    ShowX(table);
    InsertSymbol(table, "x", "x local to g");
    ShowX(table);
    Check("The latest definition hides the others",
          StringEqual(Lookup(table, "x"), "x local to g"));
    Enter(table, "x", "x local to g, assigned");
    ShowX(table);
    Check("Enter changes only the visible definition",
          StringEqual(Lookup(table, "x"), "x local to g, assigned"));
    Check("Other keys are not affected",
          StringEqual(Lookup(table, "y"), "global y"));
    DeleteSymbol(table, "x");
    ShowX(table);
    Check("DeleteSymbol restores the previous definition",
          StringEqual(Lookup(table, "x"), "x local to f"));
    DeleteSymbol(table, "x");
    ShowX(table);
    Check("The original definition comes back unchanged",
          StringEqual(Lookup(table, "x"), "global x"));
    DeleteSymbol(table, "x");
    ShowX(table);
    Check("Deleting the last definition leaves the key undefined",
          Lookup(table, "x") == UNDEFINED);
    InsertSymbol(table, "z", "z");
    Check("InsertSymbol also defines a key that was undefined",
          StringEqual(Lookup(table, "z"), "z"));

    /* Three levels of definitions for 500 keys sharing 101 buckets */

    for (level = 0; level < NLevels; level++) {
        for (i = 0; i < NKeys; i++) {
            InsertSymbol(table, Concat("key", IntegerToString(i)),
                         &numbers[level][i]);
        }
    }
    for (level = NLevels - 1; level >= 0; level--) {
        ok = TRUE;
        for (i = 0; i < NKeys; i++) {
            if (Lookup(table, Concat("key", IntegerToString(i)))
                    != &numbers[level][i]) {
                ok = FALSE;
            }
        }
        printf("Level %d: ", level);
        Check("every key shows the definition of this level", ok);
        for (i = 0; i < NKeys; i++) {
            DeleteSymbol(table, Concat("key", IntegerToString(i)));
        }
    }
    Check("All levels removed: the keys are undefined",
          Lookup(table, "key0") == UNDEFINED
          && Lookup(table, "key499") == UNDEFINED);
    FreeSymbolTable(table);
    printf("%d check(s) failed.\n", nFailures);
    return (nFailures == 0 ? 0 : 1);
}

/*
 * Function: Check
 * Usage: Check(what, ok);
 * -----------------------
 * Reports the outcome of one test and counts the failures.
 */

static void Check(string what, bool ok)
{
    printf("%s: %s\n", ok ? "ok    " : "FAILED", what);
    if (!ok) nFailures++;
}

/*
 * Function: ShowX
 * Usage: ShowX(table);
 * --------------------
 * Displays the current definition of the key x.
 */

static void ShowX(symtabADT table)
{
    void *value;

    value = Lookup(table, "x");
    printf("x = %s\n", (value == UNDEFINED) ? "(undefined)" : (string) value);
}
