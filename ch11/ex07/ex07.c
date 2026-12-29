/*
 * File: ex07.c
 * -----------
 * Chapter 11, exercise 7.  Test program for the open-addressing
 * implementation of the symtab.h interface.  It fills the table
 * completely, checks lookups and replacements in the full table,
 * runs a long random sequence of Enter and DeleteSymbol calls that
 * it verifies against a plain array, and finally shows that
 * entering one key too many is reported as an error (so the
 * program is expected to end with an error message).
 */

#include <stdio.h>
#include "genlib.h"
#include "strlib.h"
#include "random.h"
#include "symtab.h"

/* Constants */

#define NNames 150
#define NSteps 200000

/* Private function prototypes */

static void Check(string what, bool ok);
static void CountEntry(string key, void *value, void *clientData);
static int CountEntries(symtabADT table);
static bool TableMatches(symtabADT table, string names[], void *expected[]);

/* Private variable: number of failed checks */

static int nFailures = 0;

/* Main program */

int main(void)
{
    symtabADT table;
    string names[NNames];
    void *expected[NNames];
    static int numbers[NSteps];
    int i, k, nDefined, step;
    bool ok;

    for (i = 0; i < NNames; i++) {
        names[i] = Concat("key", IntegerToString(i));
        expected[i] = UNDEFINED;
    }
    table = NewSymbolTable();
    Check("Lookup in an empty table returns UNDEFINED",
          Lookup(table, "key0") == UNDEFINED);
    for (i = 0; i < MaxSymbols; i++) {
        expected[i] = names[i];
        Enter(table, names[i], expected[i]);
    }
    Check("The table accepts MaxSymbols keys",
          CountEntries(table) == MaxSymbols);
    Check("Every key is found in the full table",
          TableMatches(table, names, expected));
    Check("A missing key is UNDEFINED even when the table is full",
          Lookup(table, "missing") == UNDEFINED);
    expected[7] = NULL;
    Enter(table, names[7], NULL);
    Check("An existing key can be reentered in a full table",
          Lookup(table, names[7]) == NULL
          && CountEntries(table) == MaxSymbols);
    DeleteSymbol(table, "missing");
    Check("Deleting a missing key does nothing",
          CountEntries(table) == MaxSymbols);
    DeleteSymbol(table, names[50]);
    expected[50] = UNDEFINED;
    Check("Deleting from a full table keeps the other 100 keys",
          TableMatches(table, names, expected)
          && CountEntries(table) == MaxSymbols - 1);
    expected[120] = names[120];
    Enter(table, names[120], expected[120]);
    Check("The freed element can be used by a new key",
          TableMatches(table, names, expected));

    /* Random insertions and deletions, compared with expected[] */

    nDefined = MaxSymbols;
    ok = TRUE;
    for (step = 0; step < NSteps; step++) {
        k = RandomInteger(0, NNames - 1);
        if (expected[k] != UNDEFINED && RandomChance(0.3)) {
            DeleteSymbol(table, names[k]);
            expected[k] = UNDEFINED;
            nDefined--;
        } else if (expected[k] != UNDEFINED || nDefined < MaxSymbols) {
            if (expected[k] == UNDEFINED) nDefined++;
            expected[k] = &numbers[step];
            Enter(table, names[k], expected[k]);
        }
        if (step % 100 == 0 && !TableMatches(table, names, expected)) {
            ok = FALSE;
        }
    }
    Check("200000 random Enter/DeleteSymbol calls agree with the model",
          ok && TableMatches(table, names, expected)
          && CountEntries(table) == nDefined);
    for (i = 0; i < NNames; i++) {
        DeleteSymbol(table, names[i]);
    }
    Check("The table can be emptied", CountEntries(table) == 0);
    printf("%d check(s) failed.\n", nFailures);

    for (i = 0; i < MaxSymbols; i++) {
        Enter(table, names[i], NULL);
    }
    printf("The table is full again; entering one more key:\n");
    fflush(stdout);
    Enter(table, "one too many", NULL);
    printf("FAILED: Enter did not report the error\n");
    return (1);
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
 * Function: TableMatches
 * Usage: ok = TableMatches(table, names, expected);
 * -------------------------------------------------
 * Returns TRUE if looking up each of the NNames names gives the
 * corresponding element of expected.
 */

static bool TableMatches(symtabADT table, string names[], void *expected[])
{
    int i;

    for (i = 0; i < NNames; i++) {
        if (Lookup(table, names[i]) != expected[i]) return (FALSE);
    }
    return (TRUE);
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
