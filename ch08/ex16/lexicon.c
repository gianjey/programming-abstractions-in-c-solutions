/*
 * File: lexicon.c
 * ---------------
 * Implementation of the lexicon.h interface, including the
 * prefix functions of exercise 14.
 *
 * The words are kept in a dynamic array of strings sorted in
 * alphabetical order, which is searched with the binary search
 * algorithm.  IsWord therefore runs in O(log N) time, and no
 * memory is needed beyond the words themselves and one pointer per
 * word.  The price is paid by AddWordToLexicon, which has to shift
 * the words that follow the new one and so runs in O(N) time.
 * That is the trade-off suggested by the exercise: a lexicon is
 * built once and then consulted a great many times.
 *
 * ReadLexiconFile does not add the words one at a time, which
 * would take O(N^2) time for a file that is not sorted.  It
 * appends all the words to the array, sorts the array once and
 * then removes the duplicates, for a total of O(N log N).
 *
 * Keeping the words sorted also makes the prefix operations of
 * exercise 14 easy: all the words that begin with a given prefix
 * are adjacent in the array and the first of them is at the
 * position where the prefix itself would be inserted.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "genlib.h"
#include "simpio.h"
#include "strlib.h"
#include "lexicon.h"

/*
 * Constant: InitialLexiconSize
 * ----------------------------
 * Number of words for which a new lexicon has room; the array is
 * doubled whenever it fills up.
 */

#define InitialLexiconSize 256

/*
 * Type: lexiconCDT
 * ----------------
 * Concrete representation of a lexicon: the sorted array of words
 * (in lower case), the number of words and the allocated capacity.
 */

struct lexiconCDT {
    string *words;
    long count;
    long capacity;
};

/* Private function prototypes */

static string NormalizeWord(string word);
static long FindPosition(lexiconADT lexicon, string key);
static void MakeRoomForWord(lexiconADT lexicon);
static void RemoveDuplicates(lexiconADT lexicon);
static int CompareWords(const void *p1, const void *p2);

/* Exported entries */

lexiconADT NewLexicon(void)
{
    lexiconADT lexicon;

    lexicon = New(lexiconADT);
    lexicon->words = NewArray(InitialLexiconSize, string);
    lexicon->count = 0;
    lexicon->capacity = InitialLexiconSize;
    return (lexicon);
}

void FreeLexicon(lexiconADT lexicon)
{
    long i;

    for (i = 0; i < lexicon->count; i++) {
        FreeBlock(lexicon->words[i]);
    }
    FreeBlock(lexicon->words);
    FreeBlock(lexicon);
}

void ClearLexicon(lexiconADT lexicon)
{
    long i;

    for (i = 0; i < lexicon->count; i++) {
        FreeBlock(lexicon->words[i]);
    }
    FreeBlock(lexicon->words);
    lexicon->words = NewArray(InitialLexiconSize, string);
    lexicon->count = 0;
    lexicon->capacity = InitialLexiconSize;
}

void ReadLexiconFile(lexiconADT lexicon, string filename)
{
    FILE *infile;
    string line, word;

    infile = fopen(filename, "r");
    if (infile == NULL) Error("Can't open the lexicon file %s", filename);
    ClearLexicon(lexicon);
    while ((line = ReadLine(infile)) != NULL) {
        word = NormalizeWord(line);
        FreeBlock(line);
        if (word[0] == '\0') {
            FreeBlock(word);
        } else {
            MakeRoomForWord(lexicon);
            lexicon->words[lexicon->count++] = word;
        }
    }
    fclose(infile);
    qsort(lexicon->words, lexicon->count, sizeof(string), CompareWords);
    RemoveDuplicates(lexicon);
}

void AddWordToLexicon(lexiconADT lexicon, string word)
{
    string key;
    long pos, i;

    key = NormalizeWord(word);
    pos = FindPosition(lexicon, key);
    if (key[0] == '\0' || (pos < lexicon->count
                           && StringEqual(lexicon->words[pos], key))) {
        FreeBlock(key);
        return;
    }
    MakeRoomForWord(lexicon);
    for (i = lexicon->count; i > pos; i--) {
        lexicon->words[i] = lexicon->words[i - 1];
    }
    lexicon->words[pos] = key;
    lexicon->count++;
}

long WordsInLexicon(lexiconADT lexicon)
{
    return (lexicon->count);
}

bool IsWord(lexiconADT lexicon, string word)
{
    string key;
    long pos;
    bool found;

    key = NormalizeWord(word);
    pos = FindPosition(lexicon, key);
    found = (pos < lexicon->count && StringEqual(lexicon->words[pos], key));
    FreeBlock(key);
    return (found);
}

bool IsPrefix(lexiconADT lexicon, string prefix)
{
    string word;

    word = GetWordFromPrefix(lexicon, prefix);
    if (word == NULL) return (FALSE);
    FreeBlock(word);
    return (TRUE);
}

string GetWordFromPrefix(lexiconADT lexicon, string prefix)
{
    string key, result;
    long pos;

    key = NormalizeWord(prefix);
    pos = FindPosition(lexicon, key);
    result = NULL;
    if (pos < lexicon->count
        && strncmp(lexicon->words[pos], key, strlen(key)) == 0) {
        result = CopyString(lexicon->words[pos]);
    }
    FreeBlock(key);
    return (result);
}

/* Private functions */

/*
 * Function: NormalizeWord
 * Usage: key = NormalizeWord(word);
 * ---------------------------------
 * Returns a new string with the form in which a word is stored and
 * looked up: lower case, without whitespace at either end (a line
 * read from a file created on another system can end with a
 * carriage return).
 */

static string NormalizeWord(string word)
{
    string key;
    int start, finish, i;

    if (word == NULL) Error("NULL word passed to the lexicon package");
    start = 0;
    finish = StringLength(word) - 1;
    while (start <= finish && isspace((unsigned char) word[start])) start++;
    while (finish >= start && isspace((unsigned char) word[finish])) finish--;
    key = NewArray(finish - start + 2, char);
    for (i = start; i <= finish; i++) {
        key[i - start] = tolower((unsigned char) word[i]);
    }
    key[finish - start + 1] = '\0';
    return (key);
}

/*
 * Function: FindPosition
 * Usage: pos = FindPosition(lexicon, key);
 * ----------------------------------------
 * Uses binary search to find the index of the first word that is
 * not alphabetically less than key.  If key is in the lexicon,
 * that is its index; otherwise it is the index at which key would
 * have to be inserted to keep the array sorted (the number of
 * words, if key follows all of them).
 */

static long FindPosition(lexiconADT lexicon, string key)
{
    long low, high, middle;

    low = 0;
    high = lexicon->count;
    while (low < high) {
        middle = low + (high - low) / 2;
        if (strcmp(lexicon->words[middle], key) < 0) {
            low = middle + 1;
        } else {
            high = middle;
        }
    }
    return (low);
}

/*
 * Function: MakeRoomForWord
 * Usage: MakeRoomForWord(lexicon);
 * --------------------------------
 * Guarantees that the array can take one more word.  When every
 * element is in use, the words move to an array with twice the
 * capacity and the old array is released.
 */

static void MakeRoomForWord(lexiconADT lexicon)
{
    string *larger;

    if (lexicon->count < lexicon->capacity) return;
    larger = NewArray(2 * lexicon->capacity, string);
    memcpy(larger, lexicon->words, lexicon->count * sizeof(string));
    FreeBlock(lexicon->words);
    lexicon->words = larger;
    lexicon->capacity *= 2;
}

/*
 * Function: RemoveDuplicates
 * Usage: RemoveDuplicates(lexicon);
 * ---------------------------------
 * Removes the repeated words from the array, which must already be
 * sorted so that equal words are adjacent.
 */

static void RemoveDuplicates(lexiconADT lexicon)
{
    long i, n;

    n = 0;
    for (i = 0; i < lexicon->count; i++) {
        if (n > 0 && StringEqual(lexicon->words[i], lexicon->words[n - 1])) {
            FreeBlock(lexicon->words[i]);
        } else {
            lexicon->words[n++] = lexicon->words[i];
        }
    }
    lexicon->count = n;
}

/*
 * Function: CompareWords
 * Usage: qsort(array, n, sizeof(string), CompareWords);
 * -----------------------------------------------------
 * Comparison function for qsort: compares two elements of the
 * array of words.
 */

static int CompareWords(const void *p1, const void *p2)
{
    return (strcmp(*((string *) p1), *((string *) p2)));
}
