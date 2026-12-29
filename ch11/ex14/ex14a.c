/*
 * File: ex14a.c
 * ------------
 * Chapter 11, exercise 14, first part.  This program defines the
 * function LongestKey, which returns the longest key in a symbol
 * table, using the mapping function MapSymbolTable.  The callback
 * function needs to remember the best key found so far from one
 * call to the next; it does so through the clientData pointer,
 * which holds the address of a string variable of LongestKey.
 *
 * The symbol table package is the one in ../lib.
 */

#include <stdio.h>
#include "genlib.h"
#include "strlib.h"
#include "symtab.h"

/* Private function prototypes */

string LongestKey(symtabADT table);
static void CheckKeyLength(string key, void *value, void *clientData);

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
 * Returns the longest key in the table.  If several keys have the
 * greatest length, the function returns the first of them that the
 * mapping function delivers.  The result is the string stored
 * inside the table, which must not be changed or freed.  If the
 * table is empty, the function returns NULL.
 */

string LongestKey(symtabADT table)
{
    string longest;

    longest = NULL;
    MapSymbolTable(CheckKeyLength, table, &longest);
    return (longest);
}

/*
 * Function: CheckKeyLength
 * Usage: MapSymbolTable(CheckKeyLength, table, &longest);
 * -------------------------------------------------------
 * Callback function for LongestKey.  The clientData argument is
 * the address of the string variable that holds the longest key
 * seen so far (NULL before the first call); the function replaces
 * it if the current key is longer.
 */

static void CheckKeyLength(string key, void *value, void *clientData)
{
    string *pLongest = clientData;

    if (*pLongest == NULL || StringLength(key) > StringLength(*pLongest)) {
        *pLongest = key;
    }
}
