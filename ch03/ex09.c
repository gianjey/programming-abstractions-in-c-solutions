/*
 * File: ex09.c
 * ------------
 * Chapter 3, programming exercise 9 (the program the book calls
 * wc.c).  This program asks for the name of a text file and
 * reports the number of lines, words and characters it contains.
 * A word is any maximal sequence of characters that contains no
 * whitespace.  The newline that ends a line counts as one
 * character; a last line without a final newline still counts
 * as a line.
 */

#include <stdio.h>
#include <ctype.h>
#include "genlib.h"
#include "simpio.h"

/* Private function prototypes */

static void CountFile(FILE *infile, int *pLines, int *pWords, int *pChars);

/* Main program */

int main(void)
{
    string filename;
    FILE *infile;
    int nLines, nWords, nChars;

    printf("File: ");
    filename = GetLine();
    if (filename == NULL) Error("No file name given");
    infile = fopen(filename, "r");
    if (infile == NULL) Error("Can't open %s", filename);
    CountFile(infile, &nLines, &nWords, &nChars);
    fclose(infile);
    printf("Lines: %5d\n", nLines);
    printf("Words: %5d\n", nWords);
    printf("Chars: %5d\n", nChars);
    return 0;
}

/*
 * Function: CountFile
 * Usage: CountFile(infile, &nLines, &nWords, &nChars);
 * ----------------------------------------------------
 * Reads infile to the end, one character at a time, and stores
 * the three counts in the variables the pointers refer to.  The
 * flag inWord remembers whether the previous character was part
 * of a word, so a word is counted once, when it begins.
 */

static void CountFile(FILE *infile, int *pLines, int *pWords, int *pChars)
{
    int ch, last;
    bool inWord;

    *pLines = *pWords = *pChars = 0;
    inWord = FALSE;
    last = '\n';
    while ((ch = getc(infile)) != EOF) {
        (*pChars)++;
        if (ch == '\n') (*pLines)++;
        if (isspace(ch)) {
            inWord = FALSE;
        } else if (!inWord) {
            inWord = TRUE;
            (*pWords)++;
        }
        last = ch;
    }
    if (last != '\n') (*pLines)++;
}
