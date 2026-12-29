/*
 * File: iterator.c
 * ----------------
 * Implementation of the iterator.h interface.  NewIterator collects
 * all the keys in an array by means of MapSymbolTable and sorts the
 * array; StepIterator then hands the keys out one at a time.
 */

#include <stdio.h>
#include <string.h>
#include "genlib.h"
#include "strlib.h"
#include "symtab.h"
#include "iterator.h"

/*
 * Type: iteratorCDT
 * -----------------
 * keys holds the nKeys keys of the snapshot in sorted order and
 * next is the index of the key the next step will deliver.
 */

struct iteratorCDT {
    string *keys;
    int nKeys;
    int size;
    int next;
};

#define InitialSize 16

/* Private function prototypes */

static void AddKey(string key, void *value, void *clientData);
static int KeyCmp(const void *p1, const void *p2);

/* Exported entries */

iteratorADT NewIterator(symtabADT table)
{
    iteratorADT iterator;

    iterator = New(iteratorADT);
    iterator->size = InitialSize;
    iterator->keys = NewArray(iterator->size, string);
    iterator->nKeys = 0;
    iterator->next = 0;
    MapSymbolTable(AddKey, table, iterator);
    qsort(iterator->keys, iterator->nKeys, sizeof(string), KeyCmp);
    return (iterator);
}

bool StepIterator(iteratorADT iterator, string *pKey)
{
    if (iterator->next >= iterator->nKeys) return (FALSE);
    *pKey = iterator->keys[iterator->next++];
    return (TRUE);
}

void FreeIterator(iteratorADT iterator)
{
    FreeBlock(iterator->keys);
    FreeBlock(iterator);
}

/* Private functions */

/*
 * Function: AddKey
 * ----------------
 * Callback for MapSymbolTable: appends key to the array of the
 * iterator passed as clientData, doubling the array when full.
 */

static void AddKey(string key, void *value, void *clientData)
{
    iteratorADT iterator = clientData;
    string *array;
    int i;

    if (iterator->nKeys == iterator->size) {
        iterator->size *= 2;
        array = NewArray(iterator->size, string);
        for (i = 0; i < iterator->nKeys; i++) {
            array[i] = iterator->keys[i];
        }
        FreeBlock(iterator->keys);
        iterator->keys = array;
    }
    iterator->keys[iterator->nKeys++] = key;
}

/*
 * Function: KeyCmp
 * ----------------
 * Comparison function for qsort on an array of strings.
 */

static int KeyCmp(const void *p1, const void *p2)
{
    return (strcmp(*(string *) p1, *(string *) p2));
}
