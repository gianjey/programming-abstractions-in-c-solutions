/*
 * File: ex03.c
 * -----------
 * Chapter 11, exercise 3.  This program evaluates the hash function
 * of the symbol table package.  It fills tables with different
 * numbers of keys of two kinds (names that differ only in a final
 * number, and random lowercase words) and calls
 * DisplayHashTableStatistics for each table.  For keys spread at
 * random over N buckets the standard deviation is expected to be
 * close to the square root of the mean, so it becomes small in
 * comparison with the mean as the table fills up.
 */

#include <stdio.h>
#include "genlib.h"
#include "strlib.h"
#include "random.h"
#include "symtab.h"

/* Constants */

#define MinWordLength 3
#define MaxWordLength 10

/* Private function prototypes */

static void TestNumberedKeys(int nKeys);
static void TestRandomKeys(int nKeys);
static string RandomWord(void);

/* Main program */

int main(void)
{
    static int sizes[] = { 0, 50, 101, 500, 2000, 10000 };
    int i, nSizes;

    nSizes = sizeof sizes / sizeof sizes[0];
    for (i = 0; i < nSizes; i++) {
        TestNumberedKeys(sizes[i]);
    }
    for (i = 1; i < nSizes; i++) {
        TestRandomKeys(sizes[i]);
    }
    return (0);
}

/*
 * Function: TestNumberedKeys
 * Usage: TestNumberedKeys(nKeys);
 * -------------------------------
 * Enters the keys var0, var1, ... and displays the statistics.
 */

static void TestNumberedKeys(int nKeys)
{
    symtabADT table;
    int i;

    table = NewSymbolTable();
    for (i = 0; i < nKeys; i++) {
        Enter(table, Concat("var", IntegerToString(i)), NULL);
    }
    printf("--- %d keys of the form var<n> ---\n", nKeys);
    DisplayHashTableStatistics(table);
    printf("\n");
    FreeSymbolTable(table);
}

/*
 * Function: TestRandomKeys
 * Usage: TestRandomKeys(nKeys);
 * -----------------------------
 * Enters nKeys distinct random words and displays the statistics.
 */

static void TestRandomKeys(int nKeys)
{
    symtabADT table;
    string word;
    int n;

    table = NewSymbolTable();
    n = 0;
    while (n < nKeys) {
        word = RandomWord();
        if (Lookup(table, word) == UNDEFINED) {
            Enter(table, word, NULL);
            n++;
        }
        FreeBlock(word);
    }
    printf("--- %d random words ---\n", nKeys);
    DisplayHashTableStatistics(table);
    printf("\n");
    FreeSymbolTable(table);
}

/*
 * Function: RandomWord
 * Usage: word = RandomWord();
 * ---------------------------
 * Returns a new string of MinWordLength to MaxWordLength random
 * lowercase letters.  The program does not call Randomize, so every
 * run generates the same words.
 */

static string RandomWord(void)
{
    string word;
    int i, len;

    len = RandomInteger(MinWordLength, MaxWordLength);
    word = GetBlock(len + 1);
    for (i = 0; i < len; i++) {
        word[i] = RandomInteger('a', 'z');
    }
    word[len] = '\0';
    return (word);
}
