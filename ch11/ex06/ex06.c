/*
 * File: ex06.c
 * -----------
 * Chapter 11, exercise 6.  Test program for the hash table that
 * rehashes itself when its load factor exceeds RehashThreshold.
 * The program enters 20000 keys, displaying the statistics of the
 * table from time to time: the number of buckets grows, so that
 * the mean chain length never exceeds the threshold (2.0).  It then
 * checks that no entry was lost in the rehashing.
 */

#include <stdio.h>
#include "genlib.h"
#include "strlib.h"
#include "symtab.h"

/* Constants */

#define NKeys 20000

/* Private function prototypes */

static void CountEntry(string key, void *value, void *clientData);

/* Main program */

int main(void)
{
    symtabADT table;
    static int numbers[NKeys];
    int i, next, count, errors;

    table = NewSymbolTable();
    printf("--- empty table ---\n");
    DisplayHashTableStatistics(table);
    next = 20;
    for (i = 0; i < NKeys; i++) {
        numbers[i] = i;
        Enter(table, Concat("key", IntegerToString(i)), &numbers[i]);
        if (i + 1 == next || i + 1 == 22 || i + 1 == 23) {
            printf("--- after %d keys ---\n", i + 1);
            DisplayHashTableStatistics(table);
            if (i + 1 == next) next *= 10;
        }
    }
    for (i = 0; i < NKeys; i += 2) {
        Enter(table, Concat("key", IntegerToString(i)), NULL);
    }
    printf("--- after reentering half of the keys ---\n");
    DisplayHashTableStatistics(table);
    errors = 0;
    for (i = 0; i < NKeys; i++) {
        if (Lookup(table, Concat("key", IntegerToString(i)))
                != ((i % 2 == 0) ? NULL : &numbers[i])) {
            errors++;
        }
    }
    count = 0;
    MapSymbolTable(CountEntry, table, &count);
    printf("Entries seen by MapSymbolTable: %d\n", count);
    printf("Keys with a wrong value: %d\n", errors);
    printf("Lookup of a missing key: %s\n",
           (Lookup(table, "key20000") == UNDEFINED) ? "UNDEFINED" : "wrong");
    FreeSymbolTable(table);
    return ((errors == 0 && count == NKeys) ? 0 : 1);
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
