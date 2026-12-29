/*
 * File: symtab.c
 * --------------
 * This file implements the symtab.h interface with a hash table
 * whose buckets are linked lists.
 */

#include <stdio.h>
#include "genlib.h"
#include "strlib.h"
#include "symtab.h"

/*
 * Constants
 * ---------
 * NBuckets   -- Number of buckets in the hash table
 * Multiplier -- Multiplier used by the hash function
 */

#define NBuckets 101
#define Multiplier 31

/*
 * Type: cellT
 * -----------
 * One key/value pair in the chain of a bucket.
 */

typedef struct cellT {
    string key;
    void *value;
    struct cellT *link;
} cellT;

struct symtabCDT {
    cellT *buckets[NBuckets];
};

/* Private function prototypes */

static int Hash(string s);
static cellT *FindCell(cellT *cp, string key);

/* Exported entries */

symtabADT NewSymbolTable(void)
{
    symtabADT table;
    int i;

    table = New(symtabADT);
    for (i = 0; i < NBuckets; i++) {
        table->buckets[i] = NULL;
    }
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
    if (cp == NULL) return (UNDEFINED);
    return (cp->value);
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
 * Usage: bucket = Hash(s);
 * ------------------------
 * This function maps the string s to a bucket number.
 */

static int Hash(string s)
{
    unsigned long hashcode;
    int i;

    hashcode = 0;
    for (i = 0; s[i] != '\0'; i++) {
        hashcode = hashcode * Multiplier + (unsigned char) s[i];
    }
    return ((int) (hashcode % NBuckets));
}

/*
 * Function: FindCell
 * Usage: cp = FindCell(cp, key);
 * ------------------------------
 * This function looks for key in the chain that starts at cp and
 * returns its cell, or NULL if the key is not there.
 */

static cellT *FindCell(cellT *cp, string key)
{
    while (cp != NULL && !StringEqual(cp->key, key)) {
        cp = cp->link;
    }
    return (cp);
}
