/*
 * File: ex15.c
 * ------------
 * Chapter 13, programming exercise 15.
 *
 * This program tests the trie-based implementation of the
 * lexicon.h interface (lexicon.c).  It first builds the lexicon
 * of Figure 13-15, which contains the symbols of the first six
 * chemical elements, and checks a list of strings against it.
 * It then reads a list of words from a file and lets the user
 * look words up until a blank line is entered.
 */

#include <stdio.h>
#include "genlib.h"
#include "simpio.h"
#include "strlib.h"
#include "lexicon.h"

/* Private function prototypes */

static void ShowIsWord(lexiconADT lexicon, string word);

/* Main program */

int main(void)
{
    lexiconADT lexicon;
    string filename, word;

    lexicon = NewLexicon();
    printf("New lexicon: %ld words\n", WordsInLexicon(lexicon));
    ShowIsWord(lexicon, "H");
    AddWordToLexicon(lexicon, "H");
    AddWordToLexicon(lexicon, "He");
    AddWordToLexicon(lexicon, "Li");
    AddWordToLexicon(lexicon, "Be");
    AddWordToLexicon(lexicon, "B");
    AddWordToLexicon(lexicon, "C");
    AddWordToLexicon(lexicon, "HE");
    printf("After adding H, He, Li, Be, B, C and HE: %ld words\n",
           WordsInLexicon(lexicon));
    ShowIsWord(lexicon, "H");
    ShowIsWord(lexicon, "he");
    ShowIsWord(lexicon, "LI");
    ShowIsWord(lexicon, "Be");
    ShowIsWord(lexicon, "b");
    ShowIsWord(lexicon, "C");
    ShowIsWord(lexicon, "L");
    ShowIsWord(lexicon, "Hel");
    ShowIsWord(lexicon, "E");
    ShowIsWord(lexicon, "N");
    ShowIsWord(lexicon, "");
    ShowIsWord(lexicon, "B2");
    ClearLexicon(lexicon);
    printf("After ClearLexicon: %ld words\n", WordsInLexicon(lexicon));
    ShowIsWord(lexicon, "H");

    printf("Word file [words.txt]: ");
    filename = GetLine();
    if (filename == NULL || StringLength(filename) == 0) {
        filename = "words.txt";
    }
    ReadLexiconFile(lexicon, filename);
    printf("%ld words read from %s\n", WordsInLexicon(lexicon), filename);
    printf("Enter words to look up, ending with a blank line.\n");
    while (TRUE) {
        printf("Word: ");
        word = GetLine();
        if (word == NULL || StringLength(word) == 0) break;
        ShowIsWord(lexicon, word);
    }
    FreeLexicon(lexicon);
    return (0);
}

/*
 * Function: ShowIsWord
 * Usage: ShowIsWord(lexicon, word);
 * ---------------------------------
 * This function displays the result of IsWord for the word.
 */

static void ShowIsWord(lexiconADT lexicon, string word)
{
    printf("  IsWord(\"%s\") = %s\n", word,
           IsWord(lexicon, word) ? "TRUE" : "FALSE");
}
