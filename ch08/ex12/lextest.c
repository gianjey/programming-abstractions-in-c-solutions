/*
 * File: lextest.c
 * ---------------
 * Chapter 8, programming exercise 12 (test program).
 *
 * The solution of the exercise is lexicon.c, which implements the
 * lexicon.h interface.  This program tests it in two steps.  First
 * it checks the operations on a small lexicon built with
 * AddWordToLexicon.  Then it loads the word file named by the user
 * (words.txt if the user just presses Return), displays the number
 * of words and looks up the words the user types, until a blank
 * line is entered.
 */

#include <stdio.h>
#include "genlib.h"
#include "simpio.h"
#include "strlib.h"
#include "lexicon.h"

/*
 * Constant: DefaultWordFile
 * -------------------------
 * File loaded when the user does not give a file name.
 */

#define DefaultWordFile "words.txt"

/* Private state: number of failed checks */

static int nFailures = 0;

/* Private function prototypes */

static void SelfTest(void);
static void Check(string name, bool ok);

/* Main program */

int main(void)
{
    lexiconADT lexicon;
    string filename, word;

    SelfTest();
    printf("Word file [%s]: ", DefaultWordFile);
    filename = GetLine();
    if (StringLength(filename) == 0) filename = DefaultWordFile;
    lexicon = NewLexicon();
    ReadLexiconFile(lexicon, filename);
    printf("The lexicon contains %ld words.\n", WordsInLexicon(lexicon));
    printf("Enter words to look up (blank line to stop).\n");
    while (TRUE) {
        printf("> ");
        word = GetLine();
        if (StringLength(word) == 0) break;
        printf("%s %s a word.\n", word,
               IsWord(lexicon, word) ? "is" : "is not");
        FreeBlock(word);
    }
    FreeLexicon(lexicon);
    return (nFailures == 0 ? 0 : 1);
}

/*
 * Function: SelfTest
 * Usage: SelfTest();
 * ------------------
 * Checks the lexicon operations on a few words added in an order
 * that is not alphabetical, in enough number to force the internal
 * array to grow.
 */

static void SelfTest(void)
{
    lexiconADT lexicon;
    string word;
    int i;

    lexicon = NewLexicon();
    Check("new lexicon is empty", WordsInLexicon(lexicon) == 0);
    Check("lookup in empty lexicon", !IsWord(lexicon, "stack"));
    AddWordToLexicon(lexicon, "stack");
    AddWordToLexicon(lexicon, "queue");
    AddWordToLexicon(lexicon, "Abstract");
    AddWordToLexicon(lexicon, "zebra");
    AddWordToLexicon(lexicon, "queue");
    Check("count ignores repeated words", WordsInLexicon(lexicon) == 4);
    Check("first, middle and last word",
          IsWord(lexicon, "abstract") && IsWord(lexicon, "queue")
          && IsWord(lexicon, "stack") && IsWord(lexicon, "zebra"));
    Check("case is ignored", IsWord(lexicon, "STACK"));
    Check("absent words", !IsWord(lexicon, "stac") && !IsWord(lexicon, "stacks")
                          && !IsWord(lexicon, "") && !IsWord(lexicon, "zzz")
                          && !IsWord(lexicon, "a"));
    for (i = 999; i >= 0; i--) {
        word = Concat("w", IntegerToString(i));
        AddWordToLexicon(lexicon, word);
    }
    Check("1000 more words", WordsInLexicon(lexicon) == 1004
                             && IsWord(lexicon, "w0") && IsWord(lexicon, "w500")
                             && IsWord(lexicon, "w999") && !IsWord(lexicon, "w1000")
                             && IsWord(lexicon, "zebra"));
    ClearLexicon(lexicon);
    Check("clear", WordsInLexicon(lexicon) == 0 && !IsWord(lexicon, "stack"));
    AddWordToLexicon(lexicon, "again");
    Check("add after clear", WordsInLexicon(lexicon) == 1
                             && IsWord(lexicon, "again"));
    FreeLexicon(lexicon);
    if (nFailures == 0) {
        printf("Self-test passed.\n");
    } else {
        printf("Self-test: %d check(s) failed.\n", nFailures);
    }
}

/*
 * Function: Check
 * Usage: Check(name, ok);
 * -----------------------
 * Counts a failed check and reports it.
 */

static void Check(string name, bool ok)
{
    if (!ok) {
        printf("FAILED: %s\n", name);
        nFailures++;
    }
}
