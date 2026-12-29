/*
 * File: randword.c
 * ----------------
 * Chapter 3, programming exercise 13.
 * This file implements the randword.h interface.
 */

#include <stdio.h>
#include "genlib.h"
#include "simpio.h"
#include "strlib.h"
#include "random.h"
#include "randword.h"

/*
 * Constant: MaxWords
 * ------------------
 * The maximum number of words in the dictionary.
 */

#define MaxWords 1000

/*
 * Private variables
 * -----------------
 * dictionary -- The array holding the words
 * nWords     -- The number of words actually stored
 */

static string dictionary[MaxWords];
static int nWords = 0;

/* Exported entries */

void InitDictionary(string filename)
{
    FILE *infile;
    string line;

    infile = fopen(filename, "r");
    if (infile == NULL) Error("Can't open the dictionary %s", filename);
    nWords = 0;
    while ((line = ReadLine(infile)) != NULL) {
        if (StringLength(line) == 0) {
            FreeBlock(line);
        } else {
            if (nWords == MaxWords) Error("Too many words in %s", filename);
            dictionary[nWords++] = line;
        }
    }
    fclose(infile);
    if (nWords == 0) Error("The dictionary %s is empty", filename);
}

string ChooseRandomWord(void)
{
    if (nWords == 0) Error("InitDictionary has not been called");
    return (dictionary[RandomInteger(0, nWords - 1)]);
}
