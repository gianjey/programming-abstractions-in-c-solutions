/*
 * File: ex02.c
 * -----------
 * Chapter 11, exercise 2.  Test program for the sorted-array
 * implementation of the symtab.h interface in this folder.  It
 * enters enough keys to force the array to expand several times,
 * checks every operation (including the fact that the keys stay in
 * sorted order) and reports each check as it goes.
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
static void ListEntry(string key, void *value, void *clientData);
static void CheckOrder(string key, void *value, void *clientData);

/*
 * Type: orderT
 * ------------
 * State used by CheckOrder: the previous key and whether all the
 * keys seen so far were in ascending order.
 */

typedef struct {
    string previous;
    bool sorted;
} orderT;

/* Private variable: number of failed checks */

static int nFailures = 0;

/* Main program */

int main(void)
{
    symtabADT table;
    static int numbers[NKeys];
    orderT order;
    int i, count;
    bool ok;

    table = NewSymbolTable();
    Check("Lookup in an empty table returns UNDEFINED",
          Lookup(table, "anything") == UNDEFINED);
    Enter(table, "pear", "green");
    Enter(table, "cherry", "red");
    Enter(table, "banana", "yellow");
    Enter(table, "apple", "red");
    Enter(table, "nothing", NULL);
    printf("Entries in the order used by MapSymbolTable:\n");
    MapSymbolTable(ListEntry, table, NULL);
    Check("Lookup finds an entered key",
          StringEqual(Lookup(table, "banana"), "yellow"));
    Check("A NULL value is distinct from UNDEFINED",
          Lookup(table, "nothing") == NULL);
    Check("Keys are case sensitive", Lookup(table, "Banana") == UNDEFINED);
    Enter(table, "banana", "brown");
    Check("Enter supersedes the previous value",
          StringEqual(Lookup(table, "banana"), "brown"));
    count = 0;
    MapSymbolTable(CountEntry, table, &count);
    Check("Reentering a key does not add an entry", count == 5);
    for (i = NKeys - 1; i >= 0; i--) {
        numbers[i] = i * i;
        Enter(table, Concat("key", IntegerToString(i)), &numbers[i]);
    }
    count = 0;
    MapSymbolTable(CountEntry, table, &count);
    Check("The table holds 1005 entries after expansion", count == 1005);
    order.previous = NULL;
    order.sorted = TRUE;
    MapSymbolTable(CheckOrder, table, &order);
    Check("The 1005 keys are stored in ascending order", order.sorted);
    ok = TRUE;
    for (i = 0; i < NKeys; i++) {
        if (Lookup(table, Concat("key", IntegerToString(i))) != &numbers[i]) {
            ok = FALSE;
        }
    }
    Check("Every one of the 1000 keys has its own value", ok);
    Check("The first entries survive the expansion",
          StringEqual(Lookup(table, "apple"), "red"));
    Check("A missing key is still UNDEFINED",
          Lookup(table, "key1000") == UNDEFINED);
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
 * Function: CountEntry
 * --------------------
 * Callback that adds one to the integer addressed by clientData.
 */

static void CountEntry(string key, void *value, void *clientData)
{
    (*(int *) clientData)++;
}

/*
 * Function: ListEntry
 * -------------------
 * Callback that displays one entry whose value is a string.
 */

static void ListEntry(string key, void *value, void *clientData)
{
    printf("  %-8s -> %s\n", key, (value == NULL) ? "(NULL)" : (string) value);
}

/*
 * Function: CheckOrder
 * --------------------
 * Callback that verifies that each key is greater than the one
 * delivered before it; clientData points to an orderT.
 */

static void CheckOrder(string key, void *value, void *clientData)
{
    orderT *op = clientData;

    if (op->previous != NULL && StringCompare(op->previous, key) >= 0) {
        op->sorted = FALSE;
    }
    op->previous = key;
}
