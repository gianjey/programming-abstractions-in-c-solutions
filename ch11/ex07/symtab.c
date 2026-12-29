/*
 * File: symtab.c
 * --------------
 * Chapter 11, exercise 7.  This file implements the symtab.h
 * interface with a hash table that uses open addressing: the
 * key/value pairs are stored directly in the array, with no
 * chains.  Collisions are resolved by linear probing: a key that
 * cannot go into the element selected by its hash code goes into
 * the first free element after it, wrapping around at the end of
 * the array.  The implementation also supports DeleteSymbol.
 */

#include <stdio.h>
#include "genlib.h"
#include "strlib.h"
#include "symtab.h"

/*
 * Constants
 * ---------
 * NBuckets       -- Number of elements in the array (a prime)
 * HashMultiplier -- Factor applied to the running hash code
 *                   before each character of the key is added
 */

#define NBuckets MaxSymbols
#define HashMultiplier -1664117991L

/*
 * Type: entryT
 * ------------
 * One element of the array.  A NULL key marks a free element.
 */

typedef struct {
    string key;
    void *value;
} entryT;

/*
 * Type: symtabCDT
 * ---------------
 * The concrete table: the array of entries and the number of
 * entries in use.
 */

struct symtabCDT {
    entryT array[NBuckets];
    int nEntries;
};

/* Private function prototypes */

static int FindEntry(symtabADT table, string key);
static int HomeIndex(string key);

/* Exported entries */

symtabADT NewSymbolTable(void)
{
    symtabADT table;
    int i;

    table = New(symtabADT);
    for (i = 0; i < NBuckets; i++) {
        table->array[i].key = NULL;
    }
    table->nEntries = 0;
    return (table);
}

void FreeSymbolTable(symtabADT table)
{
    int i;

    for (i = 0; i < NBuckets; i++) {
        if (table->array[i].key != NULL) FreeBlock(table->array[i].key);
    }
    FreeBlock(table);
}

void Enter(symtabADT table, string key, void *value)
{
    int index;

    index = FindEntry(table, key);
    if (index == -1) {
        Error("Enter: symbol table is full (%d keys)", NBuckets);
    }
    if (table->array[index].key == NULL) {
        table->array[index].key = CopyString(key);
        table->nEntries++;
    }
    table->array[index].value = value;
}

void *Lookup(symtabADT table, string key)
{
    int index;

    index = FindEntry(table, key);
    if (index == -1 || table->array[index].key == NULL) return (UNDEFINED);
    return (table->array[index].value);
}

/*
 * Implementation notes: DeleteSymbol
 * ----------------------------------
 * Simply freeing the element would break the probe sequences that
 * pass through it: a key stored further on would no longer be
 * found, because the search stops at the first free element.  The
 * function therefore closes the gap.  It scans the entries that
 * follow the hole, up to the next free element; each of them may
 * stay where it is only if its home position (its hash code) lies
 * cyclically after the hole and at or before its current position.
 * An entry for which this is not true is moved back into the hole,
 * and the element it leaves becomes the new hole.
 */

void DeleteSymbol(symtabADT table, string key)
{
    int hole, i, home;

    hole = FindEntry(table, key);
    if (hole == -1 || table->array[hole].key == NULL) return;
    FreeBlock(table->array[hole].key);
    table->array[hole].key = NULL;
    table->nEntries--;
    i = (hole + 1) % NBuckets;
    while (table->array[i].key != NULL) {
        home = HomeIndex(table->array[i].key);
        if ((i - home + NBuckets) % NBuckets
                >= (i - hole + NBuckets) % NBuckets) {
            table->array[hole] = table->array[i];
            table->array[i].key = NULL;
            hole = i;
        }
        i = (i + 1) % NBuckets;
    }
}

void MapSymbolTable(symtabFnT fn, symtabADT table, void *clientData)
{
    int i;

    for (i = 0; i < NBuckets; i++) {
        if (table->array[i].key != NULL) {
            fn(table->array[i].key, table->array[i].value, clientData);
        }
    }
}

/* Private functions */

/*
 * Function: FindEntry
 * Usage: index = FindEntry(table, key);
 * -------------------------------------
 * Follows the probe sequence of key, which starts at its hash code.
 * The function returns the index of the element that holds the key
 * or, if the key is not in the table, the index of the free element
 * in which it belongs.  If the key is absent and the table has no
 * free element, the function returns -1.
 */

static int FindEntry(symtabADT table, string key)
{
    int index, n;

    index = HomeIndex(key);
    for (n = 0; n < NBuckets; n++) {
        if (table->array[index].key == NULL
                || StringEqual(table->array[index].key, key)) {
            return (index);
        }
        index = (index + 1) % NBuckets;
    }
    return (-1);
}

/*
 * Function: HomeIndex
 * Usage: index = HomeIndex(key);
 * ------------------------------
 * Returns the index of the element in which the probe sequence of
 * key starts (its hash code), a number between 0 and NBuckets - 1.
 * The characters of the key are reduced to one unsigned number by
 * the linear congruence method (for each character, the code is
 * multiplied by HashMultiplier and the character is added to it,
 * letting the arithmetic overflow), of which the function takes
 * the remainder of the division by the size of the array.  The
 * arithmetic is that of the hash function of Chapter 11 of the
 * book.
 */

static int HomeIndex(string key)
{
    unsigned long code;
    char *p;

    code = 0;
    for (p = key; *p != '\0'; p++) {
        code = code * HashMultiplier + *p;
    }
    return (code % NBuckets);
}
