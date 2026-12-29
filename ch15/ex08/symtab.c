/*
 * File: symtab.c
 * --------------
 * Chapter 15, exercise 8.
 * This file implements the symtab.h interface of Chapter 11 as
 * a hash table and turns the symbol table into a collection
 * type for the polymorphic iterator of this chapter.  Three
 * things are needed for that, and they are the only things that
 * a hash table would not have otherwise:
 *
 * 1. the concrete record begins with an iteratorHeaderT;
 * 2. NewSymbolTable calls EnableIteration;
 * 3. the function SnapshotOfKeys, at the end of the file,
 *    builds an iterator that contains the keys.
 *
 * The package no longer needs an iterator of its own: the
 * functions NewIterator, StepIterator and FreeIterator come
 * from iterator.c.
 *
 * The hash table itself was written for this repository.  It
 * is an array of chains whose length is a power of two and
 * doubles whenever the table holds more entries than chains, so
 * that the chains stay short however many keys are entered.
 * Every entry remembers the hash code of its key; the code is
 * computed once, makes most unsuccessful comparisons end
 * without looking at the characters, and lets the table be
 * enlarged without hashing the keys again.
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
 * Constant: FirstChains
 * ---------------------
 * This is the number of chains of a new table.  It must be a
 * power of two, because the chain of an entry is selected by
 * the low-order bits of its hash code.
 */

#define FirstChains 32

/*
 * Type: entryT
 * ------------
 * This is one key/value pair, with the hash code of the key and
 * the link to the next entry of the same chain.
 */

typedef struct entryT {
    struct entryT *next;
    unsigned long code;
    string key;
    void *value;
} entryT;

/*
 * Type: symtabCDT
 * ---------------
 * This is the concrete type of a symbol table.  The iterator
 * header must be the first field, because NewIterator looks for
 * it at the address of the collection.
 *
 *   chain    -- dynamic array of the chains
 *   nChains  -- length of that array (a power of two)
 *   nEntries -- number of keys in the table
 */

struct symtabCDT {
    iteratorHeaderT header;
    entryT **chain;
    int nChains;
    int nEntries;
};

/* Private function prototypes */

static unsigned long HashCode(string key);
static entryT **ChainFor(symtabADT table, unsigned long code);
static entryT *Search(symtabADT table, string key, unsigned long code);
static void Enlarge(symtabADT table);
static iteratorADT SnapshotOfKeys(void *collection);

/* Exported entries */

symtabADT NewSymbolTable(void)
{
    symtabADT table;
    int i;

    table = New(symtabADT);
    table->nChains = FirstChains;
    table->nEntries = 0;
    table->chain = NewArray(FirstChains, entryT *);
    for (i = 0; i < FirstChains; i++) {
        table->chain[i] = NULL;
    }
    EnableIteration(table, SnapshotOfKeys);
    return (table);
}

void FreeSymbolTable(symtabADT table)
{
    entryT *ep;
    int i;

    for (i = 0; i < table->nChains; i++) {
        while ((ep = table->chain[i]) != NULL) {
            table->chain[i] = ep->next;
            FreeBlock(ep->key);
            FreeBlock(ep);
        }
    }
    FreeBlock(table->chain);
    FreeBlock(table);
}

void Enter(symtabADT table, string key, void *value)
{
    entryT *ep, **head;
    unsigned long code;

    code = HashCode(key);
    ep = Search(table, key, code);
    if (ep != NULL) {
        ep->value = value;
        return;
    }
    if (table->nEntries >= table->nChains) Enlarge(table);
    ep = New(entryT *);
    ep->code = code;
    ep->key = CopyString(key);
    ep->value = value;
    head = ChainFor(table, code);
    ep->next = *head;
    *head = ep;
    table->nEntries++;
}

void *Lookup(symtabADT table, string key)
{
    entryT *ep;

    ep = Search(table, key, HashCode(key));
    if (ep == NULL) return (UNDEFINED);
    return (ep->value);
}

void MapSymbolTable(symtabFnT fn, symtabADT table, void *clientData)
{
    entryT *ep;
    int i;

    for (i = 0; i < table->nChains; i++) {
        for (ep = table->chain[i]; ep != NULL; ep = ep->next) {
            fn(ep->key, ep->value, clientData);
        }
    }
}

/* Private functions */

/*
 * Function: HashCode
 * Usage: code = HashCode(key);
 * ----------------------------
 * This function computes the hash code of a key.  Each
 * character in turn is mixed into the code with an exclusive
 * OR, and the code is then multiplied by an odd constant, which
 * spreads the effect of the character over the whole word (the
 * scheme known as FNV-1a).  A final shift folds the high-order
 * bits, which are the best mixed, into the low-order ones,
 * which are the ones that select the chain.
 */

static unsigned long HashCode(string key)
{
    unsigned long code;
    const unsigned char *cp;

    code = 2166136261UL;
    for (cp = (const unsigned char *) key; *cp != '\0'; cp++) {
        code = (code ^ *cp) * 16777619UL;
    }
    code &= 0xFFFFFFFFUL;
    return (code ^ (code >> 15));
}

/*
 * Function: ChainFor
 * Usage: head = ChainFor(table, code);
 * ------------------------------------
 * This function returns the address of the head of the chain
 * to which the keys with the given hash code belong.
 */

static entryT **ChainFor(symtabADT table, unsigned long code)
{
    return (&table->chain[code & (unsigned long) (table->nChains - 1)]);
}

/*
 * Function: Search
 * Usage: ep = Search(table, key, code);
 * -------------------------------------
 * This function returns the entry of the key, whose hash code
 * is passed along, or NULL if the table has no such key.
 */

static entryT *Search(symtabADT table, string key, unsigned long code)
{
    entryT *ep;

    for (ep = *ChainFor(table, code); ep != NULL; ep = ep->next) {
        if (ep->code == code && strcmp(ep->key, key) == 0) break;
    }
    return (ep);
}

/*
 * Function: Enlarge
 * Usage: Enlarge(table);
 * ----------------------
 * This function doubles the number of chains.  The entries are
 * not copied: each one is unhooked from its old chain and
 * hooked into the chain that its hash code selects in the
 * larger array.
 */

static void Enlarge(symtabADT table)
{
    entryT **old, **head, *ep;
    int i, oldLength;

    old = table->chain;
    oldLength = table->nChains;
    table->nChains = 2 * oldLength;
    table->chain = NewArray(table->nChains, entryT *);
    for (i = 0; i < table->nChains; i++) {
        table->chain[i] = NULL;
    }
    for (i = 0; i < oldLength; i++) {
        while ((ep = old[i]) != NULL) {
            old[i] = ep->next;
            head = ChainFor(table, ep->code);
            ep->next = *head;
            *head = ep;
        }
    }
    FreeBlock(old);
}

/*
 * Function: SnapshotOfKeys
 * Usage: (called by NewIterator through the iterator header)
 * ----------------------------------------------------------
 * This function creates the iterator for a symbol table.  The
 * elements of the iterator are the keys, which are strings, so
 * the element size is the size of a pointer to characters and
 * the variable given to StepIterator must be a string.  The
 * keys are scattered over the chains in an order that means
 * nothing to the client; passing StringCmpFn to NewIteratorList
 * makes the iterator package deliver them alphabetically.  The
 * iterator holds pointers to the keys stored in the table, not
 * copies of the characters.
 */

static iteratorADT SnapshotOfKeys(void *collection)
{
    symtabADT table;
    iteratorADT snapshot;
    entryT *ep;
    int i;

    table = collection;
    snapshot = NewIteratorList(sizeof (string), StringCmpFn);
    for (i = 0; i < table->nChains; i++) {
        for (ep = table->chain[i]; ep != NULL; ep = ep->next) {
            AddToIteratorList(snapshot, &ep->key);
        }
    }
    return (snapshot);
}
