/*
 * File: ghost.c
 * -------------
 * Chapter 8, programming exercise 15.
 *
 * This program plays the word game of ghost against the user.
 * The players take turns adding a letter to the end of a string
 * that starts out empty.  A player loses by
 *
 *   - completing a word of three or more letters, or
 *   - producing a string that is not the beginning of any word.
 *
 * The computer chooses its letters with the minimax strategy that
 * Chapter 6 applies to two-player games, in a form adapted to
 * ghost: a position is just the current string, a move is a
 * letter, and because the game is small enough to be analyzed to
 * the end there are only two possible ratings for a position,
 * winning or losing for the player whose turn it is.  The
 * functions IsPrefix and GetWordFromPrefix of the extended lexicon
 * (exercise 14) are what make the analysis possible: a branch is
 * abandoned as soon as the string stops being a prefix.
 *
 * The words are read from the file words.txt in the current
 * directory.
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
 * MinWordLength  -- Shorter words do not end the game
 * MaxLetters     -- Size of the buffer for the current string
 *                   (no English word comes close to this length)
 */

#define WordFile "words.txt"
#define MinWordLength 3
#define MaxLetters 100

/*
 * Type: playerT
 * -------------
 * The two players of the game.
 */

typedef enum { Human, Computer } playerT;

/* Private function prototypes */

static void GiveInstructions(void);
static bool GetYesOrNo(string prompt);
static playerT PlayGame(lexiconADT lexicon, playerT first);
static char GetUserLetter(void);
static char FindBestMove(lexiconADT lexicon, string letters, int len);
static bool IsWinningPosition(lexiconADT lexicon, string letters, int len);
static bool IsLosingMove(lexiconADT lexicon, string letters, int len);
static bool CompletesWord(lexiconADT lexicon, string letters, int len);
static void DisplayLetters(string letters);
static void ExplainBadPrefix(lexiconADT lexicon, string letters, int len);

/* Main program */

int main(void)
{
    lexiconADT lexicon;
    playerT first, loser;

    Randomize();
    lexicon = NewLexicon();
    ReadLexiconFile(lexicon, WordFile);
    GiveInstructions();
    do {
        first = GetYesOrNo("Do you want to play first? ") ? Human : Computer;
        loser = PlayGame(lexicon, first);
        printf("%s\n", (loser == Human) ? "I win." : "You win.");
    } while (GetYesOrNo("Another game? "));
    FreeLexicon(lexicon);
    return (0);
}

/*
 * Function: GiveInstructions
 * Usage: GiveInstructions();
 * --------------------------
 * Explains the rules of the game to the user.
 */

static void GiveInstructions(void)
{
    printf("Welcome to the game of ghost.\n");
    printf("We take turns adding a letter to a string of letters.\n");
    printf("You lose if you complete a word of %d or more letters,\n",
           MinWordLength);
    printf("or if no word begins with the letters you have made.\n\n");
}

/*
 * Function: GetYesOrNo
 * Usage: if (GetYesOrNo(prompt)) . . .
 * ------------------------------------
 * Asks the question until the user answers yes or no (the first
 * letter is enough) and returns TRUE for yes.
 */

static bool GetYesOrNo(string prompt)
{
    string line;
    char ch;

    while (TRUE) {
        printf("%s", prompt);
        line = GetLine();
        ch = toupper((unsigned char) line[0]);
        FreeBlock(line);
        if (ch == 'Y') return (TRUE);
        if (ch == 'N') return (FALSE);
        printf("Please answer yes or no.\n");
    }
}

/*
 * Function: PlayGame
 * Usage: loser = PlayGame(lexicon, first);
 * ----------------------------------------
 * Plays one game, in which the indicated player moves first, and
 * returns the player who lost.  After each move the function
 * checks the two conditions that end the game; the test for a
 * string that is not a prefix comes first because such a string
 * cannot be a word.
 */

static playerT PlayGame(lexiconADT lexicon, playerT first)
{
    char letters[MaxLetters + 1];
    int len;
    playerT player;

    len = 0;
    letters[0] = '\0';
    player = first;
    while (TRUE) {
        if (len == MaxLetters) Error("Too many letters");
        if (player == Human) {
            letters[len] = GetUserLetter();
        } else {
            letters[len] = FindBestMove(lexicon, letters, len);
            printf("I add the letter %c.\n", toupper(letters[len]));
        }
        letters[++len] = '\0';
        printf("The letters are now ");
        DisplayLetters(letters);
        printf(".\n");
        if (!IsPrefix(lexicon, letters)) {
            ExplainBadPrefix(lexicon, letters, len);
            return (player);
        }
        if (CompletesWord(lexicon, letters, len)) {
            DisplayLetters(letters);
            printf(" is a word.\n");
            return (player);
        }
        player = (player == Human) ? Computer : Human;
    }
}

/*
 * Function: GetUserLetter
 * Usage: ch = GetUserLetter();
 * ----------------------------
 * Reads the user's move, insisting until the line consists of a
 * single letter, and returns it in lower case.
 */

static char GetUserLetter(void)
{
    string line;
    char ch;

    while (TRUE) {
        printf("Your letter: ");
        line = GetLine();
        ch = line[0];
        if (StringLength(line) == 1 && isalpha((unsigned char) ch)) break;
        printf("Please enter a single letter.\n");
        FreeBlock(line);
    }
    FreeBlock(line);
    return (tolower((unsigned char) ch));
}

/*
 * Function: FindBestMove
 * Usage: ch = FindBestMove(lexicon, letters, len);
 * ------------------------------------------------
 * Returns the letter the computer adds to the string letters,
 * whose length is len.  The best move is one that does not lose
 * at once and leaves the opponent in a losing position; if there
 * are several, one is chosen at random so that the games are not
 * always the same.  If every move loses against perfect play, the
 * computer prefers a letter that at least does not lose
 * immediately, hoping for a mistake of the opponent.  The buffer
 * letters is used as working storage and restored before the
 * function returns.
 */

static char FindBestMove(lexiconADT lexicon, string letters, int len)
{
    char winning[26], delaying[26];
    int nWinning, nDelaying;
    char ch, result;

    nWinning = nDelaying = 0;
    letters[len + 1] = '\0';
    for (ch = 'a'; ch <= 'z'; ch++) {
        letters[len] = ch;
        if (!IsLosingMove(lexicon, letters, len + 1)) {
            delaying[nDelaying++] = ch;
            if (!IsWinningPosition(lexicon, letters, len + 1)) {
                winning[nWinning++] = ch;
            }
        }
    }
    if (nWinning > 0) {
        result = winning[RandomInteger(0, nWinning - 1)];
    } else if (nDelaying > 0) {
        result = delaying[RandomInteger(0, nDelaying - 1)];
    } else {
        result = 'a';
        for (ch = 'z'; ch >= 'a'; ch--) {
            letters[len] = ch;
            if (IsPrefix(lexicon, letters)) result = ch;
        }
    }
    letters[len] = '\0';
    return (result);
}

/*
 * Function: IsWinningPosition
 * Usage: if (IsWinningPosition(lexicon, letters, len)) . . .
 * ----------------------------------------------------------
 * Returns TRUE if the player who has to add a letter to the string
 * letters (of length len) can force a win.  This is the recursive
 * heart of the minimax strategy: a position is winning if at least
 * one move neither loses at once nor leads to a position that is
 * winning for the opponent; if there is no such move, the position
 * is losing.  The recursion ends because every branch reaches,
 * after a few letters, strings whose extensions are all words or
 * not prefixes.  The buffer letters must have room for the letters
 * that are added during the search.
 */

static bool IsWinningPosition(lexiconADT lexicon, string letters, int len)
{
    char ch;
    bool win;

    if (len >= MaxLetters) return (FALSE);
    win = FALSE;
    letters[len + 1] = '\0';
    for (ch = 'a'; ch <= 'z' && !win; ch++) {
        letters[len] = ch;
        if (!IsLosingMove(lexicon, letters, len + 1)) {
            win = !IsWinningPosition(lexicon, letters, len + 1);
        }
    }
    letters[len] = '\0';
    return (win);
}

/*
 * Function: IsLosingMove
 * Usage: if (IsLosingMove(lexicon, letters, len)) . . .
 * -----------------------------------------------------
 * Returns TRUE if the player who has just produced the string
 * letters loses immediately, because no word begins with it or
 * because it is a complete word that counts.
 */

static bool IsLosingMove(lexiconADT lexicon, string letters, int len)
{
    return (!IsPrefix(lexicon, letters)
            || CompletesWord(lexicon, letters, len));
}

/*
 * Function: CompletesWord
 * Usage: if (CompletesWord(lexicon, letters, len)) . . .
 * ------------------------------------------------------
 * Returns TRUE if the string letters, of length len, is a word
 * long enough to end the game.
 */

static bool CompletesWord(lexiconADT lexicon, string letters, int len)
{
    return (len >= MinWordLength && IsWord(lexicon, letters));
}

/*
 * Function: DisplayLetters
 * Usage: DisplayLetters(letters);
 * -------------------------------
 * Displays the string in upper case.
 */

static void DisplayLetters(string letters)
{
    int i;

    for (i = 0; letters[i] != '\0'; i++) {
        printf("%c", toupper((unsigned char) letters[i]));
    }
}

/*
 * Function: ExplainBadPrefix
 * Usage: ExplainBadPrefix(lexicon, letters, len);
 * -----------------------------------------------
 * Tells the user that no word begins with the string letters and,
 * as evidence that the game could have continued, shows a longer
 * word that begins with the string as it was before the last
 * letter was added, when there is one.
 */

static void ExplainBadPrefix(lexiconADT lexicon, string letters, int len)
{
    string previous, word;
    char saved, ch;

    printf("No word begins with ");
    DisplayLetters(letters);
    printf(".\n");
    previous = SubString(letters, 0, len - 2);
    word = GetWordFromPrefix(lexicon, previous);
    if (word != NULL && StringLength(word) == len - 1) {
        /*
         * The word found is the old string itself (a word too short
         * to end the game): look for a word that is one or more
         * letters longer by trying each possible next letter.
         */
        FreeBlock(word);
        word = NULL;
        saved = letters[len - 1];
        for (ch = 'a'; ch <= 'z' && word == NULL; ch++) {
            letters[len - 1] = ch;
            word = GetWordFromPrefix(lexicon, letters);
        }
        letters[len - 1] = saved;
    }
    if (word != NULL) {
        printf("A word that begins with ");
        DisplayLetters(previous);
        printf(" is ");
        DisplayLetters(word);
        printf(".\n");
        FreeBlock(word);
    }
    FreeBlock(previous);
}
