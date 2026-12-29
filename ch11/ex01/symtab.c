/*
 * File: symtab.c
 * --------------
 * Chapter 11, exercise 1.  This file implements the symtab.h
 * interface with a dynamic array of key/value pairs kept in the
 * order in which the keys were first entered.  Lookup and Enter
 * search the array linearly, so both take O(N) time.  When the
 * array is full, Enter doubles its capacity.
 */

#include <stdio.h>
#include "genlib.h"
#include "strlib.h"
#include "symtab.h"

/*
 * Constant: InitialSize
 * ---------------------
 * Number of pairs for which room is allocated at the beginning.
 */

#define InitialSize 10

/*
 * Type: pairT
 * -----------
 * One key/value pair.
 */

typedef struct {
    string key;
    void *value;
} pairT;

/*
 * Type: symtabCDT
 * ---------------
 * array has room for size pairs, of which the first nPairs are in
 * use.
 */

struct symtabCDT {
    pairT *array;
    int nPairs;
    int size;
};

/* Private function prototypes */

static int FindKey(symtabADT table, string key);
static void ExpandTable(symtabADT table);

/* Exported entries */

symtabADT NewSymbolTable(void)
{
    symtabADT table;

    table = New(symtabADT);
    table->array = NewArray(InitialSize, pairT);
    table->nPairs = 0;
    table->size = InitialSize;
    return (table);
}

void FreeSymbolTable(symtabADT table)
{
    int i;

    for (i = 0; i < table->nPairs; i++) {
        FreeBlock(table->array[i].key);
    }
    FreeBlock(table->array);
    FreeBlock(table);
}

void Enter(symtabADT table, string key, void *value)
{
    int index;

    index = FindKey(table, key);
    if (index == -1) {
        if (table->nPairs == table->size) ExpandTable(table);
        index = table->nPairs++;
        table->array[index].key = CopyString(key);
    }
    table->array[index].value = value;
}

void *Lookup(symtabADT table, string key)
{
    int index;

    index = FindKey(table, key);
    if (index == -1) return (UNDEFINED);
    return (table->array[index].value);
}

void MapSymbolTable(symtabFnT fn, symtabADT table, void *clientData)
{
    int i;

    for (i = 0; i < table->nPairs; i++) {
        fn(table->array[i].key, table->array[i].value, clientData);
    }
}

/* Private functions */

/*
 * Function: FindKey
 * Usage: index = FindKey(table, key);
 * -----------------------------------
 * Returns the index of the pair whose key equals key, or -1 if the
 * key is not in the table.
 */

static int FindKey(symtabADT table, string key)
{
    int i;

    for (i = 0; i < table->nPairs; i++) {
        if (StringEqual(table->array[i].key, key)) return (i);
    }
    return (-1);
}

/*
 * Function: ExpandTable
 * Usage: ExpandTable(table);
 * --------------------------
 * Doubles the capacity of the array, copying the existing pairs
 * into the new storage.
 */

static void ExpandTable(symtabADT table)
{
    pairT *array;
    int i;

    array = NewArray(table->size * 2, pairT);
    for (i = 0; i < table->nPairs; i++) {
        array[i] = table->array[i];
    }
    FreeBlock(table->array);
    table->array = array;
    table->size *= 2;
}
