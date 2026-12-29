/*
 * File: hangman.c
 * ---------------
 * Chapter 3, programming exercise 13 (version using strlib.h).
 * This program plays hangman.  The secret word is chosen through
 * the randword.h interface from the file whose name is given on
 * the command line (words.txt if none is given).  The player
 * guesses one letter per turn and loses after eight wrong
 * guesses.  Guessing again a letter already tried costs nothing.
 * All string handling is done with the strlib.h functions.
 */

#include <stdio.h>
#include <ctype.h>
#include "genlib.h"
#include "simpio.h"
#include "strlib.h"
#include "random.h"
#include "randword.h"

/*
 * Constants
 * ---------
 * DefaultDictionary -- Name of the default word file
 * MaxWrongGuesses   -- Number of incorrect guesses allowed
 */

#define DefaultDictionary "words.txt"
#define MaxWrongGuesses 8

/* Private function prototypes */

static void GiveInstructions(void);
static void PlayHangman(string secret);
static char GetGuess(void);
static string RevealLetter(string secret, string display, char letter);

/* Main program */

int main(int argc, char *argv[])
{
    Randomize();
    InitDictionary((argc > 1) ? argv[1] : DefaultDictionary);
    GiveInstructions();
    PlayHangman(ConvertToUpperCase(ChooseRandomWord()));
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
 * upper case.  The string display has the same length as the
 * secret word and shows a dash for each letter not yet found;
 * the string tried collects every letter guessed so far.
 */

static void PlayHangman(string secret)
{
    string display, tried;
    int i, guessesLeft;
    char letter;

    display = "";
    for (i = 0; i < StringLength(secret); i++) {
        display = Concat(display, "-");
    }
    tried = "";
    guessesLeft = MaxWrongGuesses;
    while (guessesLeft > 0 && !StringEqual(display, secret)) {
        printf("The word now looks like this: %s\n", display);
        if (guessesLeft == 1) {
            printf("You have only one guess left.\n");
        } else {
            printf("You have %d guesses left.\n", guessesLeft);
        }
        letter = GetGuess();
        if (FindChar(letter, tried, 0) != -1) {
            printf("You have already guessed %c.\n", letter);
        } else if (FindChar(letter, secret, 0) != -1) {
            printf("That guess is correct.\n");
            display = RevealLetter(secret, display, letter);
        } else {
            printf("There are no %c's in the word.\n", letter);
            guessesLeft--;
        }
        if (FindChar(letter, tried, 0) == -1) {
            tried = Concat(tried, CharToString(letter));
        }
    }
    if (StringEqual(display, secret)) {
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
 * upper case.
 */

static char GetGuess(void)
{
    string line;

    while (TRUE) {
        printf("Guess a letter: ");
        line = GetLine();
        if (line == NULL) Error("Unexpected end of input");
        if (StringLength(line) == 1
            && isalpha((unsigned char) IthChar(line, 0))) {
            return (toupper((unsigned char) IthChar(line, 0)));
        }
        printf("Please type a single letter.\n");
    }
}

/*
 * Function: RevealLetter
 * Usage: display = RevealLetter(secret, display, letter);
 * -------------------------------------------------------
 * Returns a new display string in which every position where the
 * secret word contains the letter shows that letter; the other
 * positions are copied from the old display string.
 */

static string RevealLetter(string secret, string display, char letter)
{
    string result;
    int i;

    result = "";
    for (i = 0; i < StringLength(secret); i++) {
        if (IthChar(secret, i) == letter) {
            result = Concat(result, CharToString(letter));
        } else {
            result = Concat(result, CharToString(IthChar(display, i)));
        }
    }
    return (result);
}
