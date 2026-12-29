/*
 * File: symtab.c
 * --------------
 * Chapter 11, exercise 13.  Hash table implementation of the
 * generalized symtab.h interface of this folder: an array of
 * buckets, each a singly linked chain of the entries whose keys
 * have the same hash code (the strategy and the string hash
 * arithmetic of Chapter 11 of the book; the code was written for
 * this repository).  Each table records the comparison function
 * and the hash function that apply to its keys; they are initially
 * the private functions StringKeyCmp and StringKeyHash, which
 * treat the keys as strings.
 */

#include <stdio.h>
#include <string.h>
#include "genlib.h"
#include "strlib.h"
#include "symtab.h"

/*
 * Constants
 * ---------
 * NBuckets       -- Number of chains in the table (a prime)
 * HashMultiplier -- Factor applied to the running hash code before
 *                   each character of a string key is added to it
 */

#define NBuckets 101
#define HashMultiplier -1664117991L

/*
 * Type: entryT
 * ------------
 * One key with its value, and the entry that follows it in the
 * same chain (NULL for the last one).
 */

typedef struct entryT {
    struct entryT *next;
    void *name;
    void *datum;
} entryT;

/*
 * Type: symtabCDT
 * ---------------
 * chains[h] is the first entry of the chain for hash code h (a new
 * key always goes to the front of its chain).  The other fields
 * are the two functions that define the behavior of the keys, the
 * number of entries and a flag that tells whether the table owns
 * copies of its keys (TRUE only as long as the default string
 * functions are in use).
 */

struct symtabCDT {
    entryT *chains[NBuckets];
    cmpFnT cmpFn;
    hashFnT hashFn;
    int nEntries;
    bool copyKeys;
};

/* Private function prototypes */

static entryT **ChainFor(symtabADT table, void *key);
static entryT **Locate(symtabADT table, entryT **link, void *key);
static int StringKeyCmp(const void *p1, const void *p2);
static int StringKeyHash(const void *key, int nBuckets);

/* Exported entries */

symtabADT NewSymbolTable(void)
{
    symtabADT table;
    entryT **head;

    table = New(symtabADT);
    for (head = table->chains; head < table->chains + NBuckets; head++) {
        *head = NULL;
    }
    table->cmpFn = StringKeyCmp;
    table->hashFn = StringKeyHash;
    table->nEntries = 0;
    table->copyKeys = TRUE;
    return (table);
}

void FreeSymbolTable(symtabADT table)
{
    entryT **head, *ep;

    for (head = table->chains; head < table->chains + NBuckets; head++) {
        while ((ep = *head) != NULL) {
            *head = ep->next;
            if (table->copyKeys) FreeBlock(ep->name);
            FreeBlock(ep);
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
    entryT **head, *ep;

    head = ChainFor(table, key);
    ep = *Locate(table, head, key);
    if (ep == NULL) {
        ep = New(entryT *);
        ep->name = (table->copyKeys) ? CopyString(key) : key;
        ep->next = *head;
        *head = ep;
        table->nEntries++;
    }
    ep->datum = value;
}

void *Lookup(symtabADT table, void *key)
{
    entryT *ep;

    ep = *Locate(table, ChainFor(table, key), key);
    if (ep != NULL) return (ep->datum);
    return (UNDEFINED);
}

void MapSymbolTable(symtabFnT fn, symtabADT table, void *clientData)
{
    entryT **head, *ep;

    for (head = table->chains; head < table->chains + NBuckets; head++) {
        for (ep = *head; ep != NULL; ep = ep->next) {
            fn(ep->name, ep->datum, clientData);
        }
    }
}

/* Private functions */

/*
 * Function: ChainFor
 * Usage: head = ChainFor(table, key);
 * -----------------------------------
 * Applies the hash function of the table to key and returns the
 * address of the element of table->chains that heads the chain in
 * which key belongs.  The function makes sure that the hash code
 * is a legal chain number, so that a faulty client function cannot
 * make the package index outside its array.
 */

static entryT **ChainFor(symtabADT table, void *key)
{
    int bucket;

    bucket = table->hashFn(key, NBuckets);
    if (bucket < 0 || bucket >= NBuckets) {
        Error("Hash function returned %d, outside the range 0 to %d",
              bucket, NBuckets - 1);
    }
    return (&table->chains[bucket]);
}

/*
 * Function: Locate
 * Usage: link = Locate(table, head, key);
 * ---------------------------------------
 * Follows a chain, starting from the pointer variable at address
 * link, and returns the address of the pointer that leads to the
 * first entry whose key is equal to key according to the comparison
 * function of the table.  If the chain has no such entry the result
 * is the address of the NULL pointer that ends the chain, so that
 * *Locate(...) is NULL exactly when the key is absent.
 */

static entryT **Locate(symtabADT table, entryT **link, void *key)
{
    for (; *link != NULL; link = &(*link)->next) {
        if (table->cmpFn((*link)->name, key) == 0) break;
    }
    return (link);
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
 * Default hash function: the key is a string.  For each character
 * the running code is multiplied by HashMultiplier and the
 * character is added to it, letting the arithmetic overflow; the
 * result is the remainder of the division by nBuckets.
 */

static int StringKeyHash(const void *key, int nBuckets)
{
    unsigned long code;
    const char *p;

    code = 0;
    for (p = key; *p != '\0'; p++) {
        code = code * HashMultiplier + *p;
    }
    return (code % nBuckets);
}
