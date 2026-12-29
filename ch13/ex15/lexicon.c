/*
 * File: lexicon.c
 * ---------------
 * Chapter 13, programming exercise 15.
 *
 * This file implements the lexicon.h interface using a trie.
 * Each node of the trie stands for a string of letters: the root
 * for the empty string, and the node reached from a node through
 * link number i for that node's string followed by the letter
 * 'A' + i.  A flag in the node says whether its string is a
 * word.  The words themselves are not stored anywhere; a word is
 * the sequence of links that leads from the root to its node.
 *
 * Looking up a word follows one link per letter, so the time
 * depends only on the length of the word and not on the number
 * of words in the lexicon.  The price is space: every node has
 * 26 pointers, most of which are NULL.
 */

#include <stdio.h>
#include <ctype.h>
#include "genlib.h"
#include "simpio.h"
#include "strlib.h"
#include "lexicon.h"

/*
 * Constant: NLetters
 * ------------------
 * The number of letters in the alphabet, which is the number of
 * links in a node.
 */

#define NLetters 26

/*
 * Type: trieT
 * -----------
 * A trie is a pointer to its root node.  The field isWord is
 * TRUE if the string that leads to the node is a word; links[i]
 * points to the subtrie of the strings that continue with the
 * letter 'A' + i, or is NULL if the lexicon has no such strings.
 */

typedef struct trieNodeT {
    bool isWord;
    struct trieNodeT *links[NLetters];
} trieNodeT, *trieT;

/*
 * Type: lexiconCDT
 * ----------------
 * The concrete lexicon holds the root of the trie, which always
 * exists, and the number of words.
 */

struct lexiconCDT {
    trieT root;
    long nWords;
};

/* Private function prototypes */

static trieT NewTrieNode(void);
static void FreeTrie(trieT t);
static int LetterIndex(char ch);

/* Exported entries */

lexiconADT NewLexicon(void)
{
    lexiconADT lexicon;

    lexicon = New(lexiconADT);
    lexicon->root = NewTrieNode();
    lexicon->nWords = 0;
    return (lexicon);
}

void FreeLexicon(lexiconADT lexicon)
{
    FreeTrie(lexicon->root);
    FreeBlock(lexicon);
}

void ClearLexicon(lexiconADT lexicon)
{
    FreeTrie(lexicon->root);
    lexicon->root = NewTrieNode();
    lexicon->nWords = 0;
}

void ReadLexiconFile(lexiconADT lexicon, string filename)
{
    FILE *infile;
    string line;

    infile = fopen(filename, "r");
    if (infile == NULL) Error("Can't open %s", filename);
    ClearLexicon(lexicon);
    while ((line = ReadLine(infile)) != NULL) {
        if (StringLength(line) > 0) AddWordToLexicon(lexicon, line);
        FreeBlock(line);
    }
    fclose(infile);
}

/*
 * Implementation notes: AddWordToLexicon
 * --------------------------------------
 * The function walks down the trie one letter at a time and
 * creates the nodes that do not exist yet.  The node at which it
 * arrives represents the word and is marked as such.  The word
 * is checked before the trie is changed, so an illegal word
 * leaves no trace.
 */

void AddWordToLexicon(lexiconADT lexicon, string word)
{
    trieT t;
    int i, index;

    if (word[0] == '\0') Error("AddWordToLexicon: empty word");
    for (i = 0; word[i] != '\0'; i++) {
        if (LetterIndex(word[i]) == -1) {
            Error("AddWordToLexicon: illegal character in \"%s\"", word);
        }
    }
    t = lexicon->root;
    for (i = 0; word[i] != '\0'; i++) {
        index = LetterIndex(word[i]);
        if (t->links[index] == NULL) t->links[index] = NewTrieNode();
        t = t->links[index];
    }
    if (!t->isWord) {
        t->isWord = TRUE;
        lexicon->nWords++;
    }
}

long WordsInLexicon(lexiconADT lexicon)
{
    return (lexicon->nWords);
}

/*
 * Implementation notes: IsWord
 * ----------------------------
 * The function follows the links for the letters of the word.
 * A NULL link means that no word begins with the letters seen so
 * far, so the search can stop at once.  If all the letters are
 * consumed, the answer is the flag of the node that was reached.
 * The root's flag is never set, which takes care of the empty
 * string.
 */

bool IsWord(lexiconADT lexicon, string word)
{
    trieT t;
    int i, index;

    t = lexicon->root;
    for (i = 0; word[i] != '\0'; i++) {
        index = LetterIndex(word[i]);
        if (index == -1) return (FALSE);
        t = t->links[index];
        if (t == NULL) return (FALSE);
    }
    return (t->isWord);
}

/* Private functions */

/*
 * Function: NewTrieNode
 * Usage: t = NewTrieNode();
 * -------------------------
 * This function allocates a node that is not a word and has no
 * links.
 */

static trieT NewTrieNode(void)
{
    trieT t;
    int i;

    t = New(trieT);
    t->isWord = FALSE;
    for (i = 0; i < NLetters; i++) {
        t->links[i] = NULL;
    }
    return (t);
}

/*
 * Function: FreeTrie
 * Usage: FreeTrie(t);
 * -------------------
 * This function frees every node of the trie t.
 */

static void FreeTrie(trieT t)
{
    int i;

    if (t == NULL) return;
    for (i = 0; i < NLetters; i++) {
        FreeTrie(t->links[i]);
    }
    FreeBlock(t);
}

/*
 * Function: LetterIndex
 * Usage: index = LetterIndex(ch);
 * -------------------------------
 * This function returns the position of the letter ch in the
 * alphabet, from 0 for 'A' or 'a' to 25 for 'Z' or 'z', or -1 if
 * ch is not one of the 26 letters.  The comparisons with the
 * string of letters avoid any assumption about character codes.
 */

static int LetterIndex(char ch)
{
    static char alphabet[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
    int i;

    ch = toupper((unsigned char) ch);
    for (i = 0; i < NLetters; i++) {
        if (ch == alphabet[i]) return (i);
    }
    return (-1);
}
