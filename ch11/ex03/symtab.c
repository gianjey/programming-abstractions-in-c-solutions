/*
 * File: symtab.c
 * --------------
 * Chapter 11, exercise 3.  Hash table implementation of the
 * symtab.h interface: an array of buckets, each a singly linked
 * chain of the entries whose keys have the same hash code (the
 * strategy and the hash arithmetic of Chapter 11 of the book; the
 * code was written for this repository), with the addition of
 * DisplayHashTableStatistics, which measures how evenly the hash
 * function spreads the keys.
 */

#include <stdio.h>
#include <math.h>
#include "genlib.h"
#include "strlib.h"
#include "symtab.h"

/*
 * Constants
 * ---------
 * NBuckets       -- Number of chains in the table (a prime)
 * HashMultiplier -- Factor applied to the running hash code before
 *                   each character of the key is added to it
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
    string name;
    void *datum;
} entryT;

/*
 * Type: symtabCDT
 * ---------------
 * chains[h] is the first entry of the chain for hash code h.  A
 * new key always goes to the front of its chain.
 */

struct symtabCDT {
    entryT *chains[NBuckets];
};

/* Private function prototypes */

static entryT **ChainFor(symtabADT table, string key);
static entryT **Locate(entryT **link, string key);
static entryT *PushEntry(entryT **head, string key);
static unsigned long StringCode(string key);
static int ChainLength(entryT *ep);

/* Exported entries */

symtabADT NewSymbolTable(void)
{
    symtabADT table;
    entryT **head;

    table = New(symtabADT);
    for (head = table->chains; head < table->chains + NBuckets; head++) {
        *head = NULL;
    }
    return (table);
}

void FreeSymbolTable(symtabADT table)
{
    entryT **head, *ep;

    for (head = table->chains; head < table->chains + NBuckets; head++) {
        while ((ep = *head) != NULL) {
            *head = ep->next;
            FreeBlock(ep->name);
            FreeBlock(ep);
        }
    }
    FreeBlock(table);
}

void Enter(symtabADT table, string key, void *value)
{
    entryT **head, *ep;

    head = ChainFor(table, key);
    ep = *Locate(head, key);
    if (ep == NULL) ep = PushEntry(head, key);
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

    for (head = table->chains; head < table->chains + NBuckets; head++) {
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
    for (i = 0; i < NBuckets; i++) {
        len = ChainLength(table->chains[i]);
        total += len;
        if (min == -1 || len < min) min = len;
        if (len > max) max = len;
    }
    mean = (double) total / NBuckets;
    sum = 0;
    for (i = 0; i < NBuckets; i++) {
        diff = mean - ChainLength(table->chains[i]);
        sum += diff * diff;
    }
    printf("Buckets:            %d\n", NBuckets);
    printf("Entries:            %d\n", total);
    printf("Mean chain length:  %.3f\n", mean);
    printf("Standard deviation: %.3f\n", sqrt(sum / NBuckets));
    printf("Shortest chain:     %d\n", min);
    printf("Longest chain:      %d\n", max);
}

/* Private functions */

/*
 * Function: ChainFor
 * Usage: head = ChainFor(table, key);
 * -----------------------------------
 * Returns the address of the element of table->chains that heads
 * the chain in which key belongs.
 */

static entryT **ChainFor(symtabADT table, string key)
{
    return (&table->chains[StringCode(key) % NBuckets]);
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
 * absent.  Returning the address of the pointer rather than the
 * entry lets a caller unlink the entry without a second search.
 */

static entryT **Locate(entryT **link, string key)
{
    for (; *link != NULL; link = &(*link)->next) {
        if (StringEqual((*link)->name, key)) break;
    }
    return (link);
}

/*
 * Function: PushEntry
 * Usage: ep = PushEntry(head, key);
 * ---------------------------------
 * Allocates an entry holding a private copy of key, makes it the
 * first entry of the chain headed by *head and returns it.  The
 * value of the new entry is left for the caller to set.
 */

static entryT *PushEntry(entryT **head, string key)
{
    entryT *ep;

    ep = New(entryT *);
    ep->name = CopyString(key);
    ep->next = *head;
    *head = ep;
    return (ep);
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
