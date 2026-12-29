/*
 * File: symtab.c
 * --------------
 * Chapter 11, exercise 6.  Hash table implementation of the
 * symtab.h interface (buckets with chains, as in Chapter 11 of the
 * book) in which the array of buckets is allocated dynamically and
 * grows with the table.  Enter keeps the number of entries; when
 * adding a key would push the load factor (entries / buckets) above
 * RehashThreshold, the table is rehashed into a larger array.
 */

#include <stdio.h>
#include <math.h>
#include "genlib.h"
#include "strlib.h"
#include "symtab.h"

/*
 * Constants
 * ---------
 * InitialBuckets  -- Number of buckets of a new table (a prime)
 * RehashThreshold -- Largest load factor allowed before rehashing
 * Multiplier      -- Multiplier of the linear congruence used by Hash
 */

#define InitialBuckets 11
#define RehashThreshold 2.0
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
 * The concrete table: a dynamic array of nBuckets chain heads and
 * the number of entries stored in the chains.
 */

struct symtabCDT {
    cellT **buckets;
    int nBuckets;
    int nEntries;
};

/* Private function prototypes */

static cellT *FindCell(cellT *cp, string key);
static int Hash(string s, int nBuckets);
static int ChainLength(cellT *cp);
static void Rehash(symtabADT table);
static int NextPrime(int n);
static bool IsPrime(int n);

/* Exported entries */

symtabADT NewSymbolTable(void)
{
    symtabADT table;
    int i;

    table = New(symtabADT);
    table->nBuckets = InitialBuckets;
    table->nEntries = 0;
    table->buckets = NewArray(table->nBuckets, cellT *);
    for (i = 0; i < table->nBuckets; i++) {
        table->buckets[i] = NULL;
    }
    return (table);
}

void FreeSymbolTable(symtabADT table)
{
    cellT *cp, *next;
    int i;

    for (i = 0; i < table->nBuckets; i++) {
        for (cp = table->buckets[i]; cp != NULL; cp = next) {
            next = cp->link;
            FreeBlock(cp->key);
            FreeBlock(cp);
        }
    }
    FreeBlock(table->buckets);
    FreeBlock(table);
}

void Enter(symtabADT table, string key, void *value)
{
    int bucket;
    cellT *cp;

    bucket = Hash(key, table->nBuckets);
    cp = FindCell(table->buckets[bucket], key);
    if (cp == NULL) {
        if (table->nEntries + 1 > RehashThreshold * table->nBuckets) {
            Rehash(table);
            bucket = Hash(key, table->nBuckets);
        }
        table->nEntries++;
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

    cp = FindCell(table->buckets[Hash(key, table->nBuckets)], key);
    return ((cp == NULL) ? UNDEFINED : cp->value);
}

void MapSymbolTable(symtabFnT fn, symtabADT table, void *clientData)
{
    cellT *cp;
    int i;

    for (i = 0; i < table->nBuckets; i++) {
        for (cp = table->buckets[i]; cp != NULL; cp = cp->link) {
            fn(cp->key, cp->value, clientData);
        }
    }
}

void DisplayHashTableStatistics(symtabADT table)
{
    double mean, sum, diff;
    int i, len, total, min, max;

    total = 0;
    min = max = -1;
    for (i = 0; i < table->nBuckets; i++) {
        len = ChainLength(table->buckets[i]);
        total += len;
        if (min == -1 || len < min) min = len;
        if (len > max) max = len;
    }
    mean = (double) total / table->nBuckets;
    sum = 0;
    for (i = 0; i < table->nBuckets; i++) {
        diff = mean - ChainLength(table->buckets[i]);
        sum += diff * diff;
    }
    printf("Buckets:            %d\n", table->nBuckets);
    printf("Entries:            %d\n", total);
    printf("Mean chain length:  %.3f\n", mean);
    printf("Standard deviation: %.3f\n", sqrt(sum / table->nBuckets));
    printf("Shortest chain:     %d\n", min);
    printf("Longest chain:      %d\n", max);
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

/*
 * Function: ChainLength
 * Usage: len = ChainLength(cp);
 * -----------------------------
 * Returns the number of cells in the chain that starts at cp.
 */

static int ChainLength(cellT *cp)
{
    int len;

    len = 0;
    while (cp != NULL) {
        len++;
        cp = cp->link;
    }
    return (len);
}

/*
 * Function: Rehash
 * Usage: Rehash(table);
 * ---------------------
 * Replaces the array of buckets with one that is a little more than
 * twice as large and moves every cell into the chain selected by
 * its new hash code.  The cells themselves are reused.
 */

static void Rehash(symtabADT table)
{
    cellT **oldBuckets, *cp, *next;
    int oldNBuckets, i, bucket;

    oldBuckets = table->buckets;
    oldNBuckets = table->nBuckets;
    table->nBuckets = NextPrime(2 * oldNBuckets);
    table->buckets = NewArray(table->nBuckets, cellT *);
    for (i = 0; i < table->nBuckets; i++) {
        table->buckets[i] = NULL;
    }
    for (i = 0; i < oldNBuckets; i++) {
        for (cp = oldBuckets[i]; cp != NULL; cp = next) {
            next = cp->link;
            bucket = Hash(cp->key, table->nBuckets);
            cp->link = table->buckets[bucket];
            table->buckets[bucket] = cp;
        }
    }
    FreeBlock(oldBuckets);
}

/*
 * Function: NextPrime
 * Usage: p = NextPrime(n);
 * ------------------------
 * Returns the smallest prime number greater than n.  The number of
 * buckets is kept prime because the hash function then spreads the
 * keys more evenly.
 */

static int NextPrime(int n)
{
    do {
        n++;
    } while (!IsPrime(n));
    return (n);
}

/*
 * Function: IsPrime
 * Usage: if (IsPrime(n)) . . .
 * ----------------------------
 * Returns TRUE if n is a prime number.
 */

static bool IsPrime(int n)
{
    int d;

    if (n < 2) return (FALSE);
    for (d = 2; d <= n / d; d++) {
        if (n % d == 0) return (FALSE);
    }
    return (TRUE);
}
