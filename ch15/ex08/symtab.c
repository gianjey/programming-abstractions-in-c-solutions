/*
 * File: symtab.c
 * --------------
 * Chapter 15, exercise 8.
 * This file implements the symtab.h interface with a hash
 * table, as Chapter 11 of the book does, and turns the symbol
 * table into a collection type for the polymorphic iterator of
 * this chapter.  Three things are needed for that, and they are
 * the only differences from an ordinary hash table:
 *
 * 1. the concrete record begins with an iteratorHeaderT;
 * 2. NewSymbolTable calls EnableIteration;
 * 3. the function NewSymtabIterator, at the end of the file,
 *    builds an iterator that contains the keys.
 *
 * The package no longer needs an iterator of its own: the
 * functions NewIterator, StepIterator and FreeIterator come
 * from iterator.c.
 */

#include <stdio.h>
#include "genlib.h"
#include "strlib.h"
#include "cmpfn.h"
#include "iterator.h"
#include "itertype.h"
#include "symtab.h"

/*
 * Constant: NBuckets
 * ------------------
 * This is the number of buckets in the hash table.
 */

#define NBuckets 101

/*
 * Type: cellT
 * -----------
 * This is a cell of the linked list of entries that hash to the
 * same bucket.
 */

typedef struct cellT {
    string key;
    void *value;
    struct cellT *link;
} cellT;

/*
 * Type: symtabCDT
 * ---------------
 * This is the concrete type of a symbol table.  The iterator
 * header must be the first field, because NewIterator looks for
 * it at the address of the collection.
 */

struct symtabCDT {
    iteratorHeaderT header;
    cellT *buckets[NBuckets];
};

/* Private function prototypes */

static cellT *FindCell(cellT *cp, string key);
static int Hash(string s, int nBuckets);
static iteratorADT NewSymtabIterator(void *collection);

/* Exported entries */

symtabADT NewSymbolTable(void)
{
    symtabADT table;
    int i;

    table = New(symtabADT);
    EnableIteration(table, NewSymtabIterator);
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

    bucket = Hash(key, NBuckets);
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

    cp = FindCell(table->buckets[Hash(key, NBuckets)], key);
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
 * Function: FindCell
 * Usage: cp = FindCell(cp, key);
 * ------------------------------
 * This function returns the cell of a bucket chain that holds
 * the key, or NULL if there is none.
 */

static cellT *FindCell(cellT *cp, string key)
{
    while (cp != NULL && !StringEqual(cp->key, key)) {
        cp = cp->link;
    }
    return (cp);
}

/*
 * Function: Hash
 * Usage: bucket = Hash(key, nBuckets);
 * ------------------------------------
 * This function converts a key into a bucket number between 0
 * and nBuckets - 1.  The hash code is obtained by multiplying
 * the code accumulated so far by a constant and adding the next
 * character; the arithmetic is unsigned, so overflow is
 * harmless.
 */

#define Multiplier 31UL

static int Hash(string s, int nBuckets)
{
    unsigned long hashcode;
    int i;

    hashcode = 0;
    for (i = 0; s[i] != '\0'; i++) {
        hashcode = hashcode * Multiplier + (unsigned char) s[i];
    }
    return (hashcode % nBuckets);
}

/*
 * Function: NewSymtabIterator
 * Usage: (called by NewIterator through the iterator header)
 * ----------------------------------------------------------
 * This function creates the iterator for a symbol table.  The
 * elements of the iterator are the keys, which are strings, so
 * the element size is the size of a pointer to characters and
 * the variable given to StepIterator must be a string.  The
 * keys are scattered over the buckets in an order that means
 * nothing to the client; passing StringCmpFn to NewIteratorList
 * makes the iterator package deliver them alphabetically.  The
 * iterator holds pointers to the keys stored in the table, not
 * copies of the characters.
 */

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
