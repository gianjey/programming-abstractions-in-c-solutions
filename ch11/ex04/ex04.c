/*
 * File: ex04.c
 * -----------
 * Chapter 11, exercise 4.  Test program for DeleteSymbol, the
 * function added to the symtab.h interface in this folder.  Each
 * check is reported as it is made.
 */

#include <stdio.h>
#include "genlib.h"
#include "strlib.h"
#include "symtab.h"

/* Constants */

#define NKeys 1000

/* Private function prototypes */

static void Check(string what, bool ok);
static void CountEntry(string key, void *value, void *clientData);
static int CountEntries(symtabADT table);

/* Private variable: number of failed checks */

static int nFailures = 0;

/* Main program */

int main(void)
{
    symtabADT table;
    static int numbers[NKeys];
    int i;
    bool ok;

    table = NewSymbolTable();
    DeleteSymbol(table, "ghost");
    Check("Deleting from an empty table does nothing",
          CountEntries(table) == 0);
    Enter(table, "one", "uno");
    Enter(table, "two", "due");
    Enter(table, "three", "tre");
    DeleteSymbol(table, "two");
    Check("A deleted key becomes UNDEFINED",
          Lookup(table, "two") == UNDEFINED);
    Check("The other keys are untouched",
          StringEqual(Lookup(table, "one"), "uno")
          && StringEqual(Lookup(table, "three"), "tre"));
    Check("The table has one entry less", CountEntries(table) == 2);
    DeleteSymbol(table, "two");
    DeleteSymbol(table, "four");
    Check("Deleting a missing key does nothing", CountEntries(table) == 2);
    Enter(table, "two", "deux");
    Check("A deleted key can be entered again",
          StringEqual(Lookup(table, "two"), "deux"));
    DeleteSymbol(table, "one");
    DeleteSymbol(table, "two");
    DeleteSymbol(table, "three");
    Check("The table can be emptied", CountEntries(table) == 0);

    /* With 1000 keys in 101 buckets every chain holds several entries, */
    /* so the deletions hit the first, middle and last entries of chains. */

    for (i = 0; i < NKeys; i++) {
        numbers[i] = i;
        Enter(table, Concat("key", IntegerToString(i)), &numbers[i]);
    }
    for (i = 0; i < NKeys; i += 3) {
        DeleteSymbol(table, Concat("key", IntegerToString(i)));
    }
    Check("334 of 1000 keys deleted, 666 left", CountEntries(table) == 666);
    ok = TRUE;
    for (i = 0; i < NKeys; i++) {
        if (Lookup(table, Concat("key", IntegerToString(i)))
                != ((i % 3 == 0) ? UNDEFINED : (void *) &numbers[i])) {
            ok = FALSE;
        }
    }
    Check("Exactly the deleted keys are UNDEFINED", ok);
    for (i = 0; i < NKeys; i++) {
        DeleteSymbol(table, Concat("key", IntegerToString(i)));
    }
    Check("All keys deleted", CountEntries(table) == 0);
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
 * Function: CountEntries
 * Usage: n = CountEntries(table);
 * -------------------------------
 * Returns the number of entries in the table.
 */

static int CountEntries(symtabADT table)
{
    int count;

    count = 0;
    MapSymbolTable(CountEntry, table, &count);
    return (count);
}

/*
 * Function: CountEntry
 * --------------------
 * Callback that adds one to the integer addressed by clientData.
 */

static void CountEntry(string key, void *value, void *clientData)
{
    (*(int *) clientData)++;
}
