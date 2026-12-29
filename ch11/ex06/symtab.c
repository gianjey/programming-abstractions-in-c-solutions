/*
 * File: symtab.c
 * --------------
 * Chapter 11, exercise 6.  Hash table implementation of the
 * symtab.h interface: an array of buckets, each a singly linked
 * chain of the entries whose keys have the same hash code (the
 * strategy and the hash arithmetic of Chapter 11 of the book; the
 * code was written for this repository).  Here the array of
 * buckets is allocated dynamically and grows with the table.
 * Enter keeps the number of entries; when adding a key would push
 * the load factor (entries / buckets) above RehashThreshold, the
 * table is rehashed into a larger array.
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
 * HashMultiplier  -- Factor applied to the running hash code before
 *                    each character of the key is added to it
 */

#define InitialBuckets 11
#define RehashThreshold 2.0
#define HashMultiplier -1664117991L

/*
 * Type: entryT
 * ------------
 * One key with its value, and the entry that follows it in the
 * same chain (NULL for the last one).
 */

typedef struct entryT {
    struct entryT *next;
    string name;
    void *datum;
} entryT;

/*
 * Type: symtabCDT
 * ---------------
 * chains is a dynamic array of nChains pointers; chains[h] is the
 * first entry of the chain for hash code h.  A new key always goes
 * to the front of its chain.  nEntries is the number of entries in
 * all the chains together.
 */

struct symtabCDT {
    entryT **chains;
    int nChains;
    int nEntries;
};

/* Private function prototypes */

static entryT **NewChainArray(int nChains);
static entryT **ChainFor(symtabADT table, string key);
static entryT **Locate(entryT **link, string key);
static unsigned long StringCode(string key);
static int ChainLength(entryT *ep);
static void Rehash(symtabADT table);
static int NextPrime(int n);
static bool IsPrime(int n);

/* Exported entries */

symtabADT NewSymbolTable(void)
{
    symtabADT table;

    table = New(symtabADT);
    table->nChains = InitialBuckets;
    table->nEntries = 0;
    table->chains = NewChainArray(table->nChains);
    return (table);
}

void FreeSymbolTable(symtabADT table)
{
    entryT **head, *ep;

    for (head = table->chains; head < table->chains + table->nChains; head++) {
        while ((ep = *head) != NULL) {
            *head = ep->next;
            FreeBlock(ep->name);
            FreeBlock(ep);
        }
    }
    FreeBlock(table->chains);
    FreeBlock(table);
}

void Enter(symtabADT table, string key, void *value)
{
    entryT **head, *ep;

    head = ChainFor(table, key);
    ep = *Locate(head, key);
    if (ep == NULL) {
        if (table->nEntries + 1 > RehashThreshold * table->nChains) {
            Rehash(table);
            head = ChainFor(table, key);
        }
        table->nEntries++;
        ep = New(entryT *);
        ep->name = CopyString(key);
        ep->next = *head;
        *head = ep;
    }
    ep->datum = value;
}

void *Lookup(symtabADT table, string key)
{
    entryT *ep;

    ep = *Locate(ChainFor(table, key), key);
    if (ep != NULL) return (ep->datum);
    return (UNDEFINED);
}

void MapSymbolTable(symtabFnT fn, symtabADT table, void *clientData)
{
    entryT **head, *ep;

    for (head = table->chains; head < table->chains + table->nChains; head++) {
        for (ep = *head; ep != NULL; ep = ep->next) {
            fn(ep->name, ep->datum, clientData);
        }
    }
}

void DisplayHashTableStatistics(symtabADT table)
{
    double mean, sum, diff;
    int i, len, total, min, max;

    total = 0;
    min = max = -1;
    for (i = 0; i < table->nChains; i++) {
        len = ChainLength(table->chains[i]);
        total += len;
        if (min == -1 || len < min) min = len;
        if (len > max) max = len;
    }
    mean = (double) total / table->nChains;
    sum = 0;
    for (i = 0; i < table->nChains; i++) {
        diff = mean - ChainLength(table->chains[i]);
        sum += diff * diff;
    }
    printf("Buckets:            %d\n", table->nChains);
    printf("Entries:            %d\n", total);
    printf("Mean chain length:  %.3f\n", mean);
    printf("Standard deviation: %.3f\n", sqrt(sum / table->nChains));
    printf("Shortest chain:     %d\n", min);
    printf("Longest chain:      %d\n", max);
}

/* Private functions */

/*
 * Function: NewChainArray
 * Usage: chains = NewChainArray(nChains);
 * ---------------------------------------
 * Allocates an array of nChains empty chains.
 */

static entryT **NewChainArray(int nChains)
{
    entryT **chains;
    int i;

    chains = NewArray(nChains, entryT *);
    for (i = 0; i < nChains; i++) {
        chains[i] = NULL;
    }
    return (chains);
}

/*
 * Function: ChainFor
 * Usage: head = ChainFor(table, key);
 * -----------------------------------
 * Returns the address of the element of table->chains that heads
 * the chain in which key belongs, given the present number of
 * chains.
 */

static entryT **ChainFor(symtabADT table, string key)
{
    return (&table->chains[StringCode(key) % table->nChains]);
}

/*
 * Function: Locate
 * Usage: link = Locate(head, key);
 * --------------------------------
 * Follows a chain, starting from the pointer variable at address
 * link, and returns the address of the pointer that leads to the
 * first entry whose key is key.  If the chain has no such entry
 * the result is the address of the NULL pointer that ends the
 * chain, so that *Locate(...) is NULL exactly when the key is
 * absent.
 */

static entryT **Locate(entryT **link, string key)
{
    for (; *link != NULL; link = &(*link)->next) {
        if (StringEqual((*link)->name, key)) break;
    }
    return (link);
}

/*
 * Function: StringCode
 * Usage: code = StringCode(key);
 * ------------------------------
 * Reduces the characters of key to a single unsigned number, the
 * hash code, by the linear congruence method: for each character,
 * the code is multiplied by HashMultiplier and the character is
 * added to it, letting the arithmetic overflow.  The caller turns
 * the code into a chain number by taking the remainder of the
 * division by the number of chains.
 */

static unsigned long StringCode(string key)
{
    unsigned long code;
    char *p;

    code = 0;
    for (p = key; *p != '\0'; p++) {
        code = code * HashMultiplier + *p;
    }
    return (code);
}

/*
 * Function: ChainLength
 * Usage: len = ChainLength(ep);
 * -----------------------------
 * Returns the number of entries in the chain that starts at ep.
 */

static int ChainLength(entryT *ep)
{
    int len;

    len = 0;
    while (ep != NULL) {
        len++;
        ep = ep->next;
    }
    return (len);
}

/*
 * Function: Rehash
 * Usage: Rehash(table);
 * ---------------------
 * Replaces the array of buckets with one that is a little more than
 * twice as large and moves every entry into the chain selected by
 * its hash code and the new size.  The entries themselves are reused.
 */

static void Rehash(symtabADT table)
{
    entryT **oldChains, **head, *ep, *next;
    int oldNChains, i;

    oldChains = table->chains;
    oldNChains = table->nChains;
    table->nChains = NextPrime(2 * oldNChains);
    table->chains = NewChainArray(table->nChains);
    for (i = 0; i < oldNChains; i++) {
        for (ep = oldChains[i]; ep != NULL; ep = next) {
            next = ep->next;
            head = ChainFor(table, ep->name);
            ep->next = *head;
            *head = ep;
        }
    }
    FreeBlock(oldChains);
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
