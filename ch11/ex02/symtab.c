/*
 * File: symtab.c
 * --------------
 * Chapter 11, exercise 2.  This file implements the symtab.h
 * interface with a dynamic array of key/value pairs that Enter
 * always keeps sorted by key.  Both Lookup and Enter locate a key
 * by binary search, in O(log N) time; Enter still needs O(N) time
 * when it has to shift pairs to make room for a new key.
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
 * use and are in ascending order of key.
 */

struct symtabCDT {
    pairT *array;
    int nPairs;
    int size;
};

/* Private function prototypes */

static bool FindKey(symtabADT table, string key, int *pIndex);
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
    int index, i;

    if (!FindKey(table, key, &index)) {
        if (table->nPairs == table->size) ExpandTable(table);
        for (i = table->nPairs; i > index; i--) {
            table->array[i] = table->array[i - 1];
        }
        table->array[index].key = CopyString(key);
        table->nPairs++;
    }
    table->array[index].value = value;
}

void *Lookup(symtabADT table, string key)
{
    int index;

    if (!FindKey(table, key, &index)) return (UNDEFINED);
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
 * Usage: found = FindKey(table, key, &index);
 * -------------------------------------------
 * Looks for key by binary search, narrowing down a range of count
 * pairs that begins at index first.  If the key is in the table, the
 * function stores its index in *pIndex and returns TRUE.  If not,
 * it stores the index at which the key must be inserted to keep
 * the array sorted and returns FALSE.
 */

static bool FindKey(symtabADT table, string key, int *pIndex)
{
    int first, count, half, sign;

    first = 0;
    count = table->nPairs;
    while (count > 0) {
        half = count / 2;
        sign = StringCompare(key, table->array[first + half].key);
        if (sign == 0) {
            *pIndex = first + half;
            return (TRUE);
        }
        if (sign > 0) {
            first += half + 1;
            count -= half + 1;
        } else {
            count = half;
        }
    }
    *pIndex = first;
    return (FALSE);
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
