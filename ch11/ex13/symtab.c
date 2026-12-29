/*
 * File: symtab.c
 * --------------
 * Chapter 11, exercise 13.  Hash table implementation (buckets
 * with chains, as in Chapter 11 of the book) of the generalized
 * symtab.h interface of this folder.  Each table records the
 * comparison function and the hash function that apply to its
 * keys; they are initially the private functions StringKeyCmp and
 * StringKeyHash, which treat the keys as strings.
 */

#include <stdio.h>
#include <string.h>
#include "genlib.h"
#include "strlib.h"
#include "symtab.h"

/*
 * Constants
 * ---------
 * NBuckets   -- Number of buckets in the hash table (a prime)
 * Multiplier -- Multiplier of the linear congruence used for strings
 */

#define NBuckets 101
#define Multiplier -1664117991L

/*
 * Type: cellT
 * -----------
 * One entry of a bucket chain.
 */

typedef struct cellT {
    void *key;
    void *value;
    struct cellT *link;
} cellT;

/*
 * Type: symtabCDT
 * ---------------
 * The concrete table: the array of chain heads, the two functions
 * that define the behavior of the keys, the number of entries and a
 * flag that tells whether the table owns copies of its keys (TRUE
 * only as long as the default string functions are in use).
 */

struct symtabCDT {
    cellT *buckets[NBuckets];
    cmpFnT cmpFn;
    hashFnT hashFn;
    int nEntries;
    bool copyKeys;
};

/* Private function prototypes */

static cellT *FindCell(symtabADT table, cellT *cp, void *key);
static int HashKey(symtabADT table, void *key);
static int StringKeyCmp(const void *p1, const void *p2);
static int StringKeyHash(const void *key, int nBuckets);

/* Exported entries */

symtabADT NewSymbolTable(void)
{
    symtabADT table;
    int i;

    table = New(symtabADT);
    for (i = 0; i < NBuckets; i++) {
        table->buckets[i] = NULL;
    }
    table->cmpFn = StringKeyCmp;
    table->hashFn = StringKeyHash;
    table->nEntries = 0;
    table->copyKeys = TRUE;
    return (table);
}

void FreeSymbolTable(symtabADT table)
{
    cellT *cp, *next;
    int i;

    for (i = 0; i < NBuckets; i++) {
        for (cp = table->buckets[i]; cp != NULL; cp = next) {
            next = cp->link;
            if (table->copyKeys) FreeBlock(cp->key);
            FreeBlock(cp);
        }
    }
    FreeBlock(table);
}

void SetCompareAndHashFunctions(symtabADT table,
                                cmpFnT cmpFn, hashFnT hashFn)
{
    if (cmpFn == NULL || hashFn == NULL) {
        Error("SetCompareAndHashFunctions: NULL function");
    }
    if (table->nEntries != 0) {
        Error("SetCompareAndHashFunctions: table is not empty");
    }
    table->cmpFn = cmpFn;
    table->hashFn = hashFn;
    table->copyKeys = FALSE;
}

void Enter(symtabADT table, void *key, void *value)
{
    int bucket;
    cellT *cp;

    bucket = HashKey(table, key);
    cp = FindCell(table, table->buckets[bucket], key);
    if (cp == NULL) {
        cp = New(cellT *);
        cp->key = (table->copyKeys) ? CopyString(key) : key;
        cp->link = table->buckets[bucket];
        table->buckets[bucket] = cp;
        table->nEntries++;
    }
    cp->value = value;
}

void *Lookup(symtabADT table, void *key)
{
    cellT *cp;

    cp = FindCell(table, table->buckets[HashKey(table, key)], key);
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
 * Usage: cp = FindCell(table, cp, key);
 * -------------------------------------
 * Walks down the chain that starts at cp and returns the first cell
 * whose key is equal to key according to the comparison function of
 * the table, or NULL if the chain has no such cell.
 */

static cellT *FindCell(symtabADT table, cellT *cp, void *key)
{
    while (cp != NULL && table->cmpFn(cp->key, key) != 0) {
        cp = cp->link;
    }
    return (cp);
}

/*
 * Function: HashKey
 * Usage: bucket = HashKey(table, key);
 * ------------------------------------
 * Applies the hash function of the table to key and makes sure
 * that the result is a legal bucket number, so that a faulty
 * client function cannot make the package index outside its array.
 */

static int HashKey(symtabADT table, void *key)
{
    int bucket;

    bucket = table->hashFn(key, NBuckets);
    if (bucket < 0 || bucket >= NBuckets) {
        Error("Hash function returned %d, outside the range 0 to %d",
              bucket, NBuckets - 1);
    }
    return (bucket);
}

/*
 * Function: StringKeyCmp
 * ----------------------
 * Default comparison function: the two keys are strings.
 */

static int StringKeyCmp(const void *p1, const void *p2)
{
    return (strcmp(p1, p2));
}

/*
 * Function: StringKeyHash
 * -----------------------
 * Default hash function: the key is a string, which is hashed by a
 * linear congruence over its characters.
 */

static int StringKeyHash(const void *key, int nBuckets)
{
    const char *s = key;
    unsigned long hashcode;
    int i;

    hashcode = 0;
    for (i = 0; s[i] != '\0'; i++) {
        hashcode = hashcode * Multiplier + s[i];
    }
    return (hashcode % nBuckets);
}
