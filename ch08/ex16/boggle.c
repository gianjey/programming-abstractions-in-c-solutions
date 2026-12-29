/*
 * File: boggle.c
 * --------------
 * Chapter 8, programming exercise 16.
 *
 * This program fills a 4 x 4 board with random letters and lists
 * all the words that can be found in it according to the rules of
 * the game described in the exercise:
 *
 *   - a word has at least four letters;
 *   - each letter after the first is on a square adjacent to the
 *     previous one horizontally, vertically or diagonally;
 *   - no square is used more than once in a word.
 *
 * The search is a recursive backtracking algorithm that tries to
 * extend a path of squares in all eight directions.  It relies on
 * the extended lexicon of exercise 14: a path is abandoned as soon
 * as its letters are not a prefix of any word, which keeps the
 * search short, and a second lexicon records the words already
 * listed so that a word that can be formed in several ways is
 * displayed only once.
 *
 * To make the program testable, the user may type the sixteen
 * letters of the board, row by row, instead of accepting a random
 * board.  Random letters are drawn with the frequencies they have
 * in English text, which gives boards with a reasonable number of
 * vowels.  Each square holds a single letter (Q is just Q).  The
 * words are read from the file words.txt in the current directory.
 */

#include <stdio.h>
#include <ctype.h>
#include "genlib.h"
#include "simpio.h"
#include "strlib.h"
#include "random.h"
#include "lexicon.h"

/*
 * Constants
 * ---------
 * WordFile       -- File that contains the English words
 * BoardSize      -- Number of rows and of columns of the board
 * MinWordLength  -- Length of the shortest word that counts
 * WordsPerLine   -- Number of words displayed on an output line
 */

#define WordFile "words.txt"
#define BoardSize 4
#define MinWordLength 4
#define WordsPerLine 6

/*
 * Type: boardT
 * ------------
 * The state of the search: the letters on the board, in lower
 * case, and a flag for each square that tells whether the square
 * belongs to the path being explored.
 */

typedef struct {
    char letters[BoardSize][BoardSize];
    bool used[BoardSize][BoardSize];
} boardT;

/* Private function prototypes */

static bool ReadBoard(boardT *bp);
static void RandomBoard(boardT *bp);
static char RandomLetter(void);
static void DisplayBoard(boardT *bp);
static int FindAllWords(boardT *bp, lexiconADT lexicon);
static void ExtendPath(boardT *bp, int row, int col, string path, int len,
                       lexiconADT lexicon, lexiconADT found);

/* Main program */

int main(void)
{
    lexiconADT lexicon;
    boardT board;
    int n;

    Randomize();
    lexicon = NewLexicon();
    ReadLexiconFile(lexicon, WordFile);
    if (!ReadBoard(&board)) RandomBoard(&board);
    DisplayBoard(&board);
    n = FindAllWords(&board, lexicon);
    printf("The board contains %d word%s of %d or more letters.\n",
           n, (n == 1) ? "" : "s", MinWordLength);
    FreeLexicon(lexicon);
    return (0);
}

/*
 * Function: ReadBoard
 * Usage: if (!ReadBoard(&board)) . . .
 * ------------------------------------
 * Asks the user for the letters of the board.  If the user enters
 * a blank line the function returns FALSE and the caller generates
 * a random board.  Otherwise the line must contain exactly sixteen
 * letters, which fill the board row by row (spaces are ignored);
 * the question is repeated until that is the case.
 */

static bool ReadBoard(boardT *bp)
{
    string line;
    int i, n;
    bool ok;

    while (TRUE) {
        printf("Enter the %d letters of the board, row by row,\n",
               BoardSize * BoardSize);
        printf("or press Return for a random board: ");
        line = GetLine();
        if (StringLength(line) == 0) return (FALSE);
        n = 0;
        ok = TRUE;
        for (i = 0; line[i] != '\0' && ok; i++) {
            if (isalpha((unsigned char) line[i])) {
                if (n < BoardSize * BoardSize) {
                    bp->letters[n / BoardSize][n % BoardSize] =
                        tolower((unsigned char) line[i]);
                }
                n++;
            } else if (!isspace((unsigned char) line[i])) {
                ok = FALSE;
            }
        }
        FreeBlock(line);
        if (ok && n == BoardSize * BoardSize) return (TRUE);
        printf("A board consists of exactly %d letters.\n",
               BoardSize * BoardSize);
    }
}

/*
 * Function: RandomBoard
 * Usage: RandomBoard(&board);
 * ---------------------------
 * Fills the board with random letters.
 */

static void RandomBoard(boardT *bp)
{
    int row, col;

    for (row = 0; row < BoardSize; row++) {
        for (col = 0; col < BoardSize; col++) {
            bp->letters[row][col] = RandomLetter();
        }
    }
}

/*
 * Function: RandomLetter
 * Usage: ch = RandomLetter();
 * ---------------------------
 * Returns a random lower-case letter.  The probability of each
 * letter is proportional to its approximate frequency in English
 * text, expressed in the table as occurrences per thousand
 * letters.
 */

static char RandomLetter(void)
{
    static int frequency[26] = {
        82, 15, 28, 43, 127, 22, 20, 61, 70, 2, 8, 40, 24,
        67, 75, 19, 1, 60, 63, 91, 28, 10, 24, 2, 20, 1
    };
    int i, total, k;

    total = 0;
    for (i = 0; i < 26; i++) {
        total += frequency[i];
    }
    k = RandomInteger(1, total);
    for (i = 0; k > frequency[i]; i++) {
        k -= frequency[i];
    }
    return ('a' + i);
}

/*
 * Function: DisplayBoard
 * Usage: DisplayBoard(&board);
 * ----------------------------
 * Displays the board with its letters in upper case.
 */

static void DisplayBoard(boardT *bp)
{
    int row, col;

    printf("\n");
    for (row = 0; row < BoardSize; row++) {
        printf("   ");
        for (col = 0; col < BoardSize; col++) {
            printf(" %c", toupper((unsigned char) bp->letters[row][col]));
        }
        printf("\n");
    }
    printf("\n");
}

/*
 * Function: FindAllWords
 * Usage: n = FindAllWords(&board, lexicon);
 * -----------------------------------------
 * Displays every word of the lexicon that can be traced on the
 * board and returns the number of words found.  The function
 * starts a path from each square in turn; ExtendPath does the rest.
 * The path buffer has room for a word that uses every square.
 */

static int FindAllWords(boardT *bp, lexiconADT lexicon)
{
    lexiconADT found;
    char path[BoardSize * BoardSize + 1];
    int row, col, n;

    for (row = 0; row < BoardSize; row++) {
        for (col = 0; col < BoardSize; col++) {
            bp->used[row][col] = FALSE;
        }
    }
    found = NewLexicon();
    for (row = 0; row < BoardSize; row++) {
        for (col = 0; col < BoardSize; col++) {
            ExtendPath(bp, row, col, path, 0, lexicon, found);
        }
    }
    n = WordsInLexicon(found);
    if (n % WordsPerLine != 0) printf("\n");
    FreeLexicon(found);
    return (n);
}

/*
 * Function: ExtendPath
 * Usage: ExtendPath(&board, row, col, path, len, lexicon, found);
 * ---------------------------------------------------------------
 * Tries to add the square at (row, col) to a path whose len
 * letters are stored in path, and then explores recursively all
 * the paths that continue from there.  Nothing happens if the
 * square is off the board or already on the path (the simple
 * cases).  Otherwise the letter is appended; if the new string is
 * not a prefix of any word, no extension of it can be a word and
 * the search backtracks at once.  If it is a word that is long
 * enough and has not been seen before, it is displayed and
 * recorded in the lexicon of found words.  In any case the square
 * is marked as used while its eight neighbors are tried, and
 * unmarked on the way back so that other paths can use it.
 */

static void ExtendPath(boardT *bp, int row, int col, string path, int len,
                       lexiconADT lexicon, lexiconADT found)
{
    int dRow, dCol, i;

    if (row < 0 || row >= BoardSize || col < 0 || col >= BoardSize) return;
    if (bp->used[row][col]) return;
    path[len++] = bp->letters[row][col];
    path[len] = '\0';
    if (!IsPrefix(lexicon, path)) return;
    if (len >= MinWordLength && IsWord(lexicon, path)
                             && !IsWord(found, path)) {
        AddWordToLexicon(found, path);
        for (i = 0; i < len; i++) {
            printf("%c", toupper((unsigned char) path[i]));
        }
        printf((WordsInLexicon(found) % WordsPerLine == 0) ? "\n" : "  ");
    }
    bp->used[row][col] = TRUE;
    for (dRow = -1; dRow <= 1; dRow++) {
        for (dCol = -1; dCol <= 1; dCol++) {
            if (dRow != 0 || dCol != 0) {
                ExtendPath(bp, row + dRow, col + dCol, path, len,
                           lexicon, found);
            }
        }
    }
    bp->used[row][col] = FALSE;
}
