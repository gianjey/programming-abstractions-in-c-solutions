/*
 * File: symtab.c
 * --------------
 * Implementation of the symtab.h interface, written for this
 * repository.  The book uses a hash table; this version keeps the
 * entries in a dynamic array sorted by key.  Lookup is a binary
 * search, O(log N); entering a new key moves the entries that follow
 * it, O(N); and the keys are always available in alphabetical order,
 * which is the order the iterator must deliver.  The tables of this
 * chapter hold the names of the nodes of small graphs, for which
 * this is entirely adequate.
 */

#include <stdio.h>
#include <string.h>
#include "genlib.h"
#include "strlib.h"
#include "cmpfn.h"
#include "iterator.h"
#include "itertype.h"
#include "symtab.h"

/*
 * Constant: StartingRoom
 * ----------------------
 * The number of entries for which a new table has room.
 */

#define StartingRoom 16

/*
 * Type: entryT
 * ------------
 * One association: a private copy of the key, and the value.
 */

typedef struct {
    string name;
    void *value;
} entryT;

/*
 * Type: symtabCDT
 * ---------------
 * The array entries has room for room associations; the first used
 * of them are in use, in increasing order of name.  The header makes
 * the table a collection type and must come first.
 */

struct symtabCDT {
    iteratorHeaderT header;
    entryT *entries;
    int used, room;
};

/* Private function prototypes */

static int Position(symtabADT table, string key, bool *present);
static void MakeRoomAt(symtabADT table, int index);
static iteratorADT KeyIterator(void *collection);

/* Exported entries */

symtabADT NewSymbolTable(void)
{
    symtabADT table;

    table = New(symtabADT);
    EnableIteration(table, KeyIterator);
    table->room = StartingRoom;
    table->entries = NewArray(table->room, entryT);
    table->used = 0;
    return (table);
}

void FreeSymbolTable(symtabADT table)
{
    int i;

    for (i = 0; i < table->used; i++) {
        FreeBlock(table->entries[i].name);
    }
    FreeBlock(table->entries);
    FreeBlock(table);
}

void Enter(symtabADT table, string key, void *value)
{
    int index;
    bool present;

    index = Position(table, key, &present);
    if (!present) {
        MakeRoomAt(table, index);
        table->entries[index].name = CopyString(key);
    }
    table->entries[index].value = value;
}

void *Lookup(symtabADT table, string key)
{
    int index;
    bool present;

    index = Position(table, key, &present);
    return (present ? table->entries[index].value : UNDEFINED);
}

void MapSymbolTable(symtabFnT fn, symtabADT table, void *clientData)
{
    int i;

    for (i = 0; i < table->used; i++) {
        fn(table->entries[i].name, table->entries[i].value, clientData);
    }
}

/* Private functions */

/*
 * Function: Position
 * Usage: index = Position(table, key, &present);
 * ----------------------------------------------
 * Binary search for the key.  If the table contains it, present
 * becomes TRUE and the result is the index of its entry; otherwise
 * present becomes FALSE and the result is the index at which an
 * entry for the key belongs.
 */

static int Position(symtabADT table, string key, bool *present)
{
    int low, high, middle, sign;

    low = 0;
    high = table->used;
    *present = FALSE;
    while (low < high && !*present) {
        middle = low + (high - low) / 2;
        sign = strcmp(key, table->entries[middle].name);
        if (sign == 0) {
            *present = TRUE;
            low = middle;
        } else if (sign < 0) {
            high = middle;
        } else {
            low = middle + 1;
        }
    }
    return (low);
}

/*
 * Function: MakeRoomAt
 * Usage: MakeRoomAt(table, index);
 * --------------------------------
 * Opens a free entry at the given index by moving the entries from
 * there on one place up, after doubling the array if it is full.
 */

static void MakeRoomAt(symtabADT table, int index)
{
    entryT *larger;
    int i;

    if (table->used == table->room) {
        larger = NewArray(2 * table->room, entryT);
        for (i = 0; i < table->used; i++) {
            larger[i] = table->entries[i];
        }
        FreeBlock(table->entries);
        table->entries = larger;
        table->room *= 2;
    }
    for (i = table->used; i > index; i--) {
        table->entries[i] = table->entries[i - 1];
    }
    table->used++;
}

/*
 * Function: KeyIterator
 * ---------------------
 * The function NewIterator calls for a symbol table.  The iterator
 * delivers the keys; they are already in alphabetical order.
 */

static iteratorADT KeyIterator(void *collection)
{
    symtabADT table = collection;
    iteratorADT iterator;
    int i;

    iterator = NewIteratorList(sizeof (string), UnsortedFn);
    for (i = 0; i < table->used; i++) {
        AddToIteratorList(iterator, &table->entries[i].name);
    }
    return (iterator);
}
