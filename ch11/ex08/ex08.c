/*
 * File: ex08.c
 * -----------
 * Chapter 11, exercise 8.  Test program for CopySymbolTable.  It
 * takes a snapshot of a table of variables, changes the table and
 * then restores it from the snapshot, in the way described in the
 * exercise.  Each check is reported as it is made.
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
    symtabADT varTable, saveTable, emptyCopy;
    static int numbers[NKeys];
    char buffer[10];
    int i;
    bool ok;

    varTable = NewSymbolTable();
    emptyCopy = CopySymbolTable(varTable);
    Check("The copy of an empty table is empty",
          CountEntries(emptyCopy) == 0);
    FreeSymbolTable(emptyCopy);

    sprintf(buffer, "alpha");
    Enter(varTable, buffer, "one");
    Enter(varTable, "beta", "two");
    Enter(varTable, "gamma", NULL);
    for (i = 0; i < NKeys; i++) {
        numbers[i] = i;
        Enter(varTable, Concat("key", IntegerToString(i)), &numbers[i]);
    }
    saveTable = CopySymbolTable(varTable);
    Check("The copy has as many entries as the original",
          CountEntries(saveTable) == NKeys + 3);
    ok = TRUE;
    for (i = 0; i < NKeys; i++) {
        if (Lookup(saveTable, Concat("key", IntegerToString(i)))
                != &numbers[i]) {
            ok = FALSE;
        }
    }
    Check("The copy maps every key to the same value", ok);
    Check("A NULL value is copied as NULL",
          Lookup(saveTable, "gamma") == NULL);

    Enter(varTable, "alpha", "changed");
    Enter(varTable, "delta", "new");
    Check("Changing the original does not change the copy",
          StringEqual(Lookup(saveTable, "alpha"), "one")
          && Lookup(saveTable, "delta") == UNDEFINED);
    Enter(saveTable, "epsilon", "only in the copy");
    Check("Changing the copy does not change the original",
          Lookup(varTable, "epsilon") == UNDEFINED);

    FreeSymbolTable(varTable);
    Check("The copy survives the freeing of the original",
          StringEqual(Lookup(saveTable, "beta"), "two")
          && Lookup(saveTable, "key999") == &numbers[999]);
    varTable = CopySymbolTable(saveTable);
    Check("The restored table has the saved contents",
          StringEqual(Lookup(varTable, "alpha"), "one")
          && Lookup(varTable, "delta") == UNDEFINED
          && Lookup(varTable, "key500") == &numbers[500]
          && CountEntries(varTable) == NKeys + 4);
    FreeSymbolTable(saveTable);
    FreeSymbolTable(varTable);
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
