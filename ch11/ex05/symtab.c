/*
 * File: symtab.c
 * --------------
 * Chapter 11, exercise 5.  Hash table implementation of the
 * symtab.h interface (buckets with chains, as in Chapter 11 of the
 * book) with the addition of InsertSymbol and DeleteSymbol.
 * InsertSymbol always puts a new cell at the front of its chain;
 * since every search stops at the first cell with a matching key,
 * the new definition hides the older ones, and since DeleteSymbol
 * removes the first match, it uncovers the previous definition.
 * MapSymbolTable calls its function for hidden definitions too.
 */

#include <stdio.h>
#include "genlib.h"
#include "strlib.h"
#include "symtab.h"

/*
 * Constants
 * ---------
 * NBuckets   -- Number of buckets in the hash table (a prime)
 * Multiplier -- Multiplier of the linear congruence used by Hash
 */

#define NBuckets 101
#define Multiplier -1664117991L

/*
 * Type: cellT
 * -----------
 * One entry of a bucket chain.
 */

typedef struct cellT {
    string key;
    void *value;
    struct cellT *link;
} cellT;

/*
 * Type: symtabCDT
 * ---------------
 * The concrete table: an array of chain heads.
 */

struct symtabCDT {
    cellT *buckets[NBuckets];
};

/* Private function prototypes */

static cellT *FindCell(cellT *cp, string key);
static int Hash(string s, int nBuckets);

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
    int bucket;
    cellT *cp;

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

void InsertSymbol(symtabADT table, string key, void *value)
{
    int bucket;
    cellT *cp;

    bucket = Hash(key, NBuckets);
    cp = New(cellT *);
    cp->key = CopyString(key);
    cp->value = value;
    cp->link = table->buckets[bucket];
    table->buckets[bucket] = cp;
}

void DeleteSymbol(symtabADT table, string key)
{
    cellT **cpp, *cp;

    cpp = &table->buckets[Hash(key, NBuckets)];
    while (*cpp != NULL && !StringEqual((*cpp)->key, key)) {
        cpp = &(*cpp)->link;
    }
    if (*cpp == NULL) return;
    cp = *cpp;
    *cpp = cp->link;
    FreeBlock(cp->key);
    FreeBlock(cp);
}

/* Private functions */

/*
 * Function: FindCell
 * Usage: cp = FindCell(cp, key);
 * ------------------------------
 * Walks down the chain that starts at cp and returns the first cell
 * whose key equals key, or NULL if the chain has no such cell.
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
 * Converts a key into a bucket number between 0 and nBuckets - 1
 * by a linear congruence over the characters of the key.
 */

static int Hash(string s, int nBuckets)
{
    unsigned long hashcode;
    int i;

    hashcode = 0;
    for (i = 0; s[i] != '\0'; i++) {
        hashcode = hashcode * Multiplier + s[i];
    }
    return (hashcode % nBuckets);
}
