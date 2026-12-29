/*
 * File: symtab.c
 * --------------
 * Symbol table behind the symtab.h interface, written for this
 * repository.  The entries are kept in an array sorted by key,
 * which is searched by bisection and grows when it is full.
 */

#include <stdio.h>
#include <string.h>
#include "genlib.h"
#include "strlib.h"
#include "symtab.h"

/*
 * Constant: FirstCapacity
 * -----------------------
 * The number of entries for which a new table has room.  The room
 * doubles every time it runs out.
 */

#define FirstCapacity 16

/*
 * Types: entryT, symtabCDT
 * ------------------------
 * An entry is a key (a private copy of the client's string) and
 * its value.  The table has room for capacity entries, of which
 * the first count are in use, in increasing order of key.
 */

typedef struct {
    string key;
    void *value;
} entryT;

struct symtabCDT {
    entryT *entries;
    int count;
    int capacity;
};

/* Private function prototypes */

static bool Locate(symtabADT table, string key, int *position);
static void OpenGap(symtabADT table, int position);

/* Exported entries */

symtabADT NewSymbolTable(void)
{
    symtabADT table;

    table = New(symtabADT);
    table->count = 0;
    table->capacity = FirstCapacity;
    table->entries = NewArray(FirstCapacity, entryT);
    return (table);
}

void FreeSymbolTable(symtabADT table)
{
    while (table->count > 0) {
        FreeBlock(table->entries[--table->count].key);
    }
    FreeBlock(table->entries);
    FreeBlock(table);
}

void Enter(symtabADT table, string key, void *value)
{
    int position;

    if (!Locate(table, key, &position)) {
        OpenGap(table, position);
        table->entries[position].key = CopyString(key);
    }
    table->entries[position].value = value;
}

void *Lookup(symtabADT table, string key)
{
    int position;

    if (!Locate(table, key, &position)) return (UNDEFINED);
    return (table->entries[position].value);
}

void MapSymbolTable(symtabFnT fn, symtabADT table, void *clientData)
{
    int i;

    for (i = 0; i < table->count; i++) {
        fn(table->entries[i].key, table->entries[i].value, clientData);
    }
}

/* Private functions */

/*
 * Function: Locate
 * Usage: if (Locate(table, key, &position)) . . .
 * -----------------------------------------------
 * This function searches the table for key by bisection.  If the
 * key is there, the function stores its index in position and
 * returns TRUE.  If not, it returns FALSE and position is the
 * index at which the key has to be inserted to keep the order.
 */

static bool Locate(symtabADT table, string key, int *position)
{
    int low, high, middle, order;

    low = 0;
    high = table->count;
    while (low < high) {
        middle = low + (high - low) / 2;
        order = strcmp(key, table->entries[middle].key);
        if (order == 0) {
            *position = middle;
            return (TRUE);
        }
        if (order < 0) {
            high = middle;
        } else {
            low = middle + 1;
        }
    }
    *position = low;
    return (FALSE);
}

/*
 * Function: OpenGap
 * Usage: OpenGap(table, position);
 * --------------------------------
 * This function makes room for one more entry at the given index
 * by moving the entries from there on up by one place.  If the
 * array is full, they are moved to an array twice as large.
 */

static void OpenGap(symtabADT table, int position)
{
    entryT *larger;
    int i;

    if (table->count == table->capacity) {
        larger = NewArray(2 * table->capacity, entryT);
        for (i = 0; i < table->count; i++) {
            larger[i] = table->entries[i];
        }
        FreeBlock(table->entries);
        table->entries = larger;
        table->capacity *= 2;
    }
    for (i = table->count; i > position; i--) {
        table->entries[i] = table->entries[i - 1];
    }
    table->count++;
}
