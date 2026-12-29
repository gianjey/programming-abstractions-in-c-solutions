/*
 * File: hangman2.c
 * ----------------
 * Chapter 3, programming exercise 13 (version using string.h).
 * This program plays the same game of hangman as hangman.c, but
 * every string is kept in a character array supplied by the
 * program and manipulated with the ANSI string.h functions and
 * direct character access; strlib.h is not used.  The secret
 * word still comes from the randword.h interface, and the name
 * of the word file may be given on the command line (default:
 * words.txt).  Words longer than MaxWordLength are rejected.
 */

#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "genlib.h"
#include "random.h"
#include "randword.h"

/*
 * Constants
 * ---------
 * DefaultDictionary -- Name of the default word file
 * MaxWrongGuesses   -- Number of incorrect guesses allowed
 * MaxWordLength     -- Longest secret word the program accepts
 * MaxLine           -- Size of the buffer for a line of input
 * NLetters          -- Number of letters in the alphabet
 */

#define DefaultDictionary "words.txt"
#define MaxWrongGuesses 8
#define MaxWordLength 100
#define MaxLine 200
#define NLetters 26

/* Private function prototypes */

static void GiveInstructions(void);
static void PlayHangman(char secret[]);
static char GetGuess(void);
static void RevealLetter(char secret[], char display[], char letter);

/* Main program */

int main(int argc, char *argv[])
{
    char secret[MaxWordLength + 1];
    string word;
    int i;

    Randomize();
    InitDictionary((argc > 1) ? argv[1] : DefaultDictionary);
    word = ChooseRandomWord();
    if (strlen(word) > MaxWordLength) Error("Secret word too long");
    strcpy(secret, word);
    for (i = 0; secret[i] != '\0'; i++) {
        secret[i] = toupper((unsigned char) secret[i]);
    }
    GiveInstructions();
    PlayHangman(secret);
    return 0;
}

/*
 * Function: GiveInstructions
 * Usage: GiveInstructions();
 * --------------------------
 * Prints the introductory message.
 */

static void GiveInstructions(void)
{
    printf("Welcome to Hangman!\n");
    printf("I will guess a secret word.  On each turn, you guess a letter.\n");
    printf("If the letter is in the secret word, I will show you where it\n");
    printf("appears; if not, a part of your body gets strung up on the\n");
    printf("scaffold.  The object is to guess the word before you are hung.\n");
}

/*
 * Function: PlayHangman
 * Usage: PlayHangman(secret);
 * ---------------------------
 * Plays one game with the given secret word, which must be in
 * upper case and at most MaxWordLength characters long.  The
 * array display holds a dash for each letter not yet found; the
 * array tried holds the letters guessed so far, as a string.
 */

static void PlayHangman(char secret[])
{
    char display[MaxWordLength + 1];
    char tried[NLetters + 1];
    int len, nTried, guessesLeft;
    char letter;

    len = strlen(secret);
    memset(display, '-', len);
    display[len] = '\0';
    nTried = 0;
    tried[0] = '\0';
    guessesLeft = MaxWrongGuesses;
    while (guessesLeft > 0 && strcmp(display, secret) != 0) {
        printf("The word now looks like this: %s\n", display);
        if (guessesLeft == 1) {
            printf("You have only one guess left.\n");
        } else {
            printf("You have %d guesses left.\n", guessesLeft);
        }
        letter = GetGuess();
        if (strchr(tried, letter) != NULL) {
            printf("You have already guessed %c.\n", letter);
            continue;
        }
        tried[nTried++] = letter;
        tried[nTried] = '\0';
        if (strchr(secret, letter) != NULL) {
            printf("That guess is correct.\n");
            RevealLetter(secret, display, letter);
        } else {
            printf("There are no %c's in the word.\n", letter);
            guessesLeft--;
        }
    }
    if (strcmp(display, secret) == 0) {
        printf("You guessed the word: %s\n", secret);
        printf("You win.\n");
    } else {
        printf("You're completely hung.\n");
        printf("The word was: %s\n", secret);
        printf("You lose.\n");
    }
}

/*
 * Function: GetGuess
 * Usage: letter = GetGuess();
 * ---------------------------
 * Asks the player for a letter, repeating the request until the
 * line typed consists of exactly one letter, and returns it in
 * upper case.  The line is read with fgets into a local buffer.
 */

static char GetGuess(void)
{
    char line[MaxLine];
    char *cp;

    while (TRUE) {
        printf("Guess a letter: ");
        if (fgets(line, MaxLine, stdin) == NULL) {
            Error("Unexpected end of input");
        }
        cp = strchr(line, '\n');
        if (cp != NULL) *cp = '\0';
        if (strlen(line) == 1 && isalpha((unsigned char) line[0])) {
            return (toupper((unsigned char) line[0]));
        }
        printf("Please type a single letter.\n");
    }
}

/*
 * Function: RevealLetter
 * Usage: RevealLetter(secret, display, letter);
 * ---------------------------------------------
 * Stores the letter in display at every position where it occurs
 * in the secret word.
 */

static void RevealLetter(char secret[], char display[], char letter)
{
    char *cp;

    for (cp = strchr(secret, letter); cp != NULL;
         cp = strchr(cp + 1, letter)) {
        display[cp - secret] = letter;
    }
}
