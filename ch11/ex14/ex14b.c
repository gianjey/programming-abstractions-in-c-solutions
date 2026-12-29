/*
 * File: ex14b.c
 * ------------
 * Chapter 11, exercise 14, second part.  This program defines the
 * function LongestKey, which returns the longest key in a symbol
 * table, using the iterator.h interface.  Since the loop is part
 * of LongestKey itself, the best key found so far is kept in an
 * ordinary local variable and no callback function is needed.
 *
 * The symbol table and iterator packages are the ones in ../lib.
 */

#include <stdio.h>
#include "genlib.h"
#include "strlib.h"
#include "symtab.h"
#include "iterator.h"

/* Private function prototypes */

string LongestKey(symtabADT table);

/* Main program */

int main(void)
{
    static string words[] = {
        "in", "to", "day", "and", "this", "day", "pace", "petty", "from",
        "creeps", "and", "tomorrow", "tomorrow"
    };
    symtabADT table;
    string key;
    int i, nWords;

    table = NewSymbolTable();
    key = LongestKey(table);
    printf("Empty table: %s\n", (key == NULL) ? "no longest key" : key);
    Enter(table, "", NULL);
    key = LongestKey(table);
    printf("Only the empty key: \"%s\"\n", (key == NULL) ? "(NULL)" : key);
    nWords = sizeof words / sizeof words[0];
    for (i = 0; i < nWords; i++) {
        Enter(table, words[i], NULL);
        printf("After entering %-8s the longest key is \"%s\"\n",
               words[i], LongestKey(table));
    }
    Enter(table, "recorded", NULL);
    Enter(table, "syllable", NULL);
    printf("Three keys of eight letters: \"%s\"\n", LongestKey(table));
    Enter(table, "yesterday", NULL);
    printf("After entering yesterday: \"%s\"\n", LongestKey(table));
    FreeSymbolTable(table);
    return (0);
}

/*
 * Function: LongestKey
 * Usage: key = LongestKey(table);
 * -------------------------------
 * Returns the longest key in the table.  The iterator delivers the
 * keys in ASCII order, so if several keys have the greatest length
 * the function returns the one that comes first in that order.
 * The result is the string stored inside the table, which must not
 * be changed or freed.  If the table is empty, the function
 * returns NULL.
 */

string LongestKey(symtabADT table)
{
    iteratorADT iterator;
    string key, longest;

    longest = NULL;
    iterator = NewIterator(table);
    while (StepIterator(iterator, &key)) {
        if (longest == NULL || StringLength(key) > StringLength(longest)) {
            longest = key;
        }
    }
    FreeIterator(iterator);
    return (longest);
}
