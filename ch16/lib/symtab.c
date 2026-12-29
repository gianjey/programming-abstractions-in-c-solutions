/*
 * File: symtab.c
 * --------------
 * Implementation of the symtab.h interface as a hash table with
 * separate chaining and a fixed number of buckets.
 */

#include <stdio.h>
#include <string.h>
#include "genlib.h"
#include "strlib.h"
#include "cmpfn.h"
#include "iterator.h"
#include "itertype.h"
#include "symtab.h"

#define NBuckets 101

/*
 * Type: cellT
 * -----------
 * One key/value pair in a bucket chain.
 */

typedef struct cellT {
    string key;
    void *value;
    struct cellT *link;
} cellT;

/*
 * Type: symtabCDT
 * ---------------
 * The header makes the table a collection type.
 */

struct symtabCDT {
    iteratorHeaderT header;
    cellT *buckets[NBuckets];
};

/* Private function prototypes */

static int Hash(string s);
static cellT *FindCell(cellT *cp, string key);
static iteratorADT NewSymtabIterator(void *collection);

/* Exported entries */

symtabADT NewSymbolTable(void)
{
    symtabADT table;
    int i;

    table = New(symtabADT);
    EnableIteration(table, NewSymtabIterator);
    for (i = 0; i < NBuckets; i++) table->buckets[i] = NULL;
    return (table);
}

void FreeSymbolTable(symtabADT table)
{
    cellT *cp, *next;
    int i;

    for (i = 0; i < NBuckets; i++) {
        for (cp = table->buckets[i]; cp != NULL; cp = next) {
            next = cp->link;
            FreeBlock(cp->key);
            FreeBlock(cp);
        }
    }
    FreeBlock(table);
}

void Enter(symtabADT table, string key, void *value)
{
    cellT *cp;
    int bucket;

    bucket = Hash(key);
    cp = FindCell(table->buckets[bucket], key);
    if (cp == NULL) {
        cp = New(cellT *);
        cp->key = CopyString(key);
        cp->link = table->buckets[bucket];
        table->buckets[bucket] = cp;
    }
    cp->value = value;
}

void *Lookup(symtabADT table, string key)
{
    cellT *cp;

    cp = FindCell(table->buckets[Hash(key)], key);
    return ((cp == NULL) ? UNDEFINED : cp->value);
}

void MapSymbolTable(symtabFnT fn, symtabADT table, void *clientData)
{
    cellT *cp;
    int i;

    for (i = 0; i < NBuckets; i++) {
        for (cp = table->buckets[i]; cp != NULL; cp = cp->link) {
            fn(cp->key, cp->value, clientData);
        }
    }
}

/* Private functions */

/*
 * Function: Hash
 * --------------
 * Returns the bucket number for the string s.
 */

static int Hash(string s)
{
    unsigned long hashcode;
    int i;

    hashcode = 0;
    for (i = 0; s[i] != '\0'; i++) {
        hashcode = hashcode * 31 + (unsigned char) s[i];
    }
    return ((int) (hashcode % NBuckets));
}

static cellT *FindCell(cellT *cp, string key)
{
    while (cp != NULL && strcmp(cp->key, key) != 0) {
        cp = cp->link;
    }
    return (cp);
}

static iteratorADT NewSymtabIterator(void *collection)
{
    symtabADT table = collection;
    iteratorADT iterator;
    cellT *cp;
    int i;

    iterator = NewIteratorList(sizeof (string), StringCmpFn);
    for (i = 0; i < NBuckets; i++) {
        for (cp = table->buckets[i]; cp != NULL; cp = cp->link) {
            AddToIteratorList(iterator, &cp->key);
        }
    }
    return (iterator);
}
