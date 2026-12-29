/*
 * File: ex08.c
 * ------------
 * Chapter 15, exercise 8.
 * This program tests the symbol table of this folder, which has
 * been rewritten to work with the polymorphic iterator.  It
 * counts the words of a sentence in a symbol table and lists
 * them with an iterator; it then uses the very same iterator
 * functions on a set, and finally checks that NewIterator
 * refuses a value that is not a collection.
 */

#include <stdio.h>
#include "genlib.h"
#include "strlib.h"
#include "exception.h"
#include "set.h"
#include "iterator.h"
#include "symtab.h"

/* Private function prototypes */

static void CountWord(symtabADT table, string word);
static void SumCounts(string key, void *value, void *clientData);

/* Main program */

int main(void)
{
    string words[] = {
        "the", "quick", "brown", "fox", "jumps", "over", "the", "lazy",
        "dog", "and", "the", "dog", "sleeps", "on", "zebra", "Apple"
    };
    int nWords = sizeof words / sizeof words[0];
    symtabADT table, empty;
    setADT lengths;
    iteratorADT iterator;
    string key, previous;
    int i, length, nKeys, total;
    bool sorted;
    struct { int a, b; } notACollection = { 1, 2 };

    table = NewSymbolTable();
    lengths = NewIntSet();
    for (i = 0; i < nWords; i++) {
        CountWord(table, words[i]);
        AddIntElement(lengths, StringLength(words[i]));
    }

    printf("Keys of the symbol table, with their counts:\n");
    nKeys = 0;
    sorted = TRUE;
    previous = "";
    iterator = NewIterator(table);
    while (StepIterator(iterator, &key)) {
        printf("  %-8s%d\n", key, *((int *) Lookup(table, key)));
        if (StringCompare(previous, key) >= 0) sorted = FALSE;
        previous = key;
        nKeys++;
    }
    FreeIterator(iterator);
    total = 0;
    MapSymbolTable(SumCounts, table, &total);
    printf("%d keys, %s; the counts add up to %d (%d words entered)\n",
           nKeys, sorted ? "in alphabetical order" : "NOT SORTED",
           total, nWords);

    printf("Changing the table inside the loop (the iterator is a"
           " snapshot):\n");
    nKeys = 0;
    iterator = NewIterator(table);
    while (StepIterator(iterator, &key)) {
        Enter(table, Concat(key, "2"), Lookup(table, key));
        nKeys++;
    }
    FreeIterator(iterator);
    printf("  the loop ran %d times;", nKeys);
    nKeys = 0;
    iterator = NewIterator(table);
    while (StepIterator(iterator, &key)) nKeys++;
    FreeIterator(iterator);
    printf(" the table now has %d keys\n", nKeys);

    printf("An empty table: ");
    empty = NewSymbolTable();
    nKeys = 0;
    iterator = NewIterator(empty);
    while (StepIterator(iterator, &key)) nKeys++;
    FreeIterator(iterator);
    printf("%d keys\n", nKeys);
    FreeSymbolTable(empty);

    printf("The same iterator functions applied to a set"
           " (word lengths):\n ");
    iterator = NewIterator(lengths);
    while (StepIterator(iterator, &length)) {
        printf(" %d", length);
    }
    FreeIterator(iterator);
    printf("\n");

    printf("NewIterator on a value that is not a collection:\n");
    try {
        iterator = NewIterator(&notACollection);
        printf("  NOT DETECTED\n");
      except(ErrorException)
        printf("  Error: %s\n", (string) GetExceptionValue());
    } endtry
    FreeSymbolTable(table);
    FreeSet(lengths);
    return (0);
}

/*
 * Function: CountWord
 * Usage: CountWord(table, word);
 * ------------------------------
 * This function adds one to the counter that the table
 * associates with the word, creating the counter the first time
 * the word is seen.
 */

static void CountWord(symtabADT table, string word)
{
    int *countPtr;

    countPtr = Lookup(table, word);
    if (countPtr == UNDEFINED) {
        countPtr = New(int *);
        *countPtr = 0;
        Enter(table, word, countPtr);
    }
    (*countPtr)++;
}

/*
 * Function: SumCounts
 * -------------------
 * This is a callback function for MapSymbolTable.  It adds the
 * count of an entry to the integer whose address is clientData.
 */

static void SumCounts(string key, void *value, void *clientData)
{
    *((int *) clientData) += *((int *) value);
}
