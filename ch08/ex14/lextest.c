/*
 * File: lextest.c
 * ---------------
 * Chapter 8, programming exercise 14 (test program).
 *
 * The solution of the exercise is in lexicon.h and lexicon.c,
 * which add the functions IsPrefix and GetWordFromPrefix to the
 * lexicon of exercise 12.  This program first checks the two
 * functions on a small lexicon; then it loads the word file named
 * by the user (words.txt if the user just presses Return) and,
 * for each string the user types, says whether it is a prefix and
 * shows a word that begins with it.  A blank line ends the
 * program.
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
static bool WordFromPrefixIs(lexiconADT lexicon, string prefix,
                             string expected);
static void Check(string name, bool ok);

/* Main program */

int main(void)
{
    lexiconADT lexicon;
    string filename, prefix, word;

    SelfTest();
    printf("Word file [%s]: ", DefaultWordFile);
    filename = GetLine();
    if (StringLength(filename) == 0) filename = DefaultWordFile;
    lexicon = NewLexicon();
    ReadLexiconFile(lexicon, filename);
    printf("The lexicon contains %ld words.\n", WordsInLexicon(lexicon));
    printf("Enter prefixes to look up (blank line to stop).\n");
    while (TRUE) {
        printf("> ");
        prefix = GetLine();
        if (StringLength(prefix) == 0) break;
        if (IsPrefix(lexicon, prefix)) {
            word = GetWordFromPrefix(lexicon, prefix);
            printf("%s is a prefix, for example of %s.\n", prefix, word);
            FreeBlock(word);
        } else {
            printf("%s is not a prefix of any word.\n", prefix);
        }
        FreeBlock(prefix);
    }
    FreeLexicon(lexicon);
    return (nFailures == 0 ? 0 : 1);
}

/*
 * Function: SelfTest
 * Usage: SelfTest();
 * ------------------
 * Checks IsPrefix and GetWordFromPrefix on a lexicon of five words.
 */

static void SelfTest(void)
{
    lexiconADT lexicon;

    lexicon = NewLexicon();
    Check("empty lexicon has no prefixes",
          !IsPrefix(lexicon, "") && !IsPrefix(lexicon, "a")
          && GetWordFromPrefix(lexicon, "a") == NULL);
    AddWordToLexicon(lexicon, "hello");
    AddWordToLexicon(lexicon, "help");
    AddWordToLexicon(lexicon, "helicopter");
    AddWordToLexicon(lexicon, "apple");
    AddWordToLexicon(lexicon, "zoo");
    Check("proper prefixes", IsPrefix(lexicon, "hel") && IsPrefix(lexicon, "h")
                             && IsPrefix(lexicon, "a") && IsPrefix(lexicon, "zo")
                             && IsPrefix(lexicon, "HELIC"));
    Check("a word is a prefix", IsPrefix(lexicon, "help")
                                && IsPrefix(lexicon, "zoo"));
    Check("empty prefix", IsPrefix(lexicon, ""));
    Check("strings that are not prefixes",
          !IsPrefix(lexicon, "helps") && !IsPrefix(lexicon, "hex")
          && !IsPrefix(lexicon, "b") && !IsPrefix(lexicon, "zoom")
          && !IsPrefix(lexicon, "zz") && !IsPrefix(lexicon, "elp"));
    Check("word from prefix",
          WordFromPrefixIs(lexicon, "hel", "helicopter")
          && WordFromPrefixIs(lexicon, "hell", "hello")
          && WordFromPrefixIs(lexicon, "help", "help")
          && WordFromPrefixIs(lexicon, "z", "zoo")
          && WordFromPrefixIs(lexicon, "", "apple"));
    Check("no word from prefix",
          GetWordFromPrefix(lexicon, "hex") == NULL
          && GetWordFromPrefix(lexicon, "zoos") == NULL);
    Check("the other operations still work",
          IsWord(lexicon, "help") && !IsWord(lexicon, "hel")
          && WordsInLexicon(lexicon) == 5);
    FreeLexicon(lexicon);
    if (nFailures == 0) {
        printf("Self-test passed.\n");
    } else {
        printf("Self-test: %d check(s) failed.\n", nFailures);
    }
}

/*
 * Function: WordFromPrefixIs
 * Usage: if (WordFromPrefixIs(lexicon, prefix, expected)) . . .
 * -------------------------------------------------------------
 * Returns TRUE if GetWordFromPrefix returns the expected word.
 */

static bool WordFromPrefixIs(lexiconADT lexicon, string prefix,
                             string expected)
{
    string word;
    bool ok;

    word = GetWordFromPrefix(lexicon, prefix);
    ok = (word != NULL && StringEqual(word, expected));
    if (word != NULL) FreeBlock(word);
    return (ok);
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
