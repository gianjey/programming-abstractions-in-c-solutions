/*
 * File: mnemonic.c
 * ----------------
 * Chapter 8, programming exercise 13.
 *
 * This program lists the mnemonics of a telephone number: the
 * words that can be spelled with the letters printed on the keys
 * of the digits of the number.  It generates recursively every
 * combination of letters, as in exercise 5 of Chapter 5, but
 * displays only the combinations that the lexicon of exercise 12
 * recognizes as English words.
 *
 * The letters of the keys are those used in Chapter 5 (the keypad
 * of the time, without Q and Z):
 *
 *     2 ABC   3 DEF   4 GHI   5 JKL   6 MNO   7 PRS   8 TUV   9 WXY
 *
 * The digits 0 and 1 have no letters, so a number that contains
 * them has no mnemonics.  Characters that are not digits, such as
 * the hyphen in 637-8687, are ignored.  The words are read from
 * the file words.txt in the current directory.
 */

#include <stdio.h>
#include <ctype.h>
#include "genlib.h"
#include "simpio.h"
#include "strlib.h"
#include "lexicon.h"

/*
 * Constant: WordFile
 * ------------------
 * Name of the file that contains the English words.
 */

#define WordFile "words.txt"

/* Private function prototypes */

static int ListMnemonics(string str, lexiconADT lexicon);
static int RecursiveMnemonics(string digits, int pos, string letters,
                              lexiconADT lexicon);
static string DigitsOnly(string str);
static string KeyLetters(char digit);

/* Main program */

int main(void)
{
    lexiconADT lexicon;
    string number;
    int n;

    lexicon = NewLexicon();
    ReadLexiconFile(lexicon, WordFile);
    printf("This program lists the words that spell a phone number.\n");
    printf("Enter a blank line to stop.\n");
    while (TRUE) {
        printf("Number: ");
        number = GetLine();
        if (StringLength(number) == 0) break;
        n = ListMnemonics(number, lexicon);
        if (n == 0) printf("No English word corresponds to %s.\n", number);
        FreeBlock(number);
    }
    FreeLexicon(lexicon);
    return (0);
}

/*
 * Function: ListMnemonics
 * Usage: n = ListMnemonics(str, lexicon);
 * ---------------------------------------
 * Displays, one per line, the mnemonics of the number str that are
 * words of the lexicon, and returns how many there are.  The work
 * is done by RecursiveMnemonics; this wrapper extracts the digits
 * and provides the buffer in which the letters are assembled.
 */

static int ListMnemonics(string str, lexiconADT lexicon)
{
    string digits, letters;
    int n;

    digits = DigitsOnly(str);
    n = 0;
    if (StringLength(digits) > 0) {
        letters = NewArray(StringLength(digits) + 1, char);
        letters[StringLength(digits)] = '\0';
        n = RecursiveMnemonics(digits, 0, letters, lexicon);
        FreeBlock(letters);
    }
    FreeBlock(digits);
    return (n);
}

/*
 * Function: RecursiveMnemonics
 * Usage: n = RecursiveMnemonics(digits, pos, letters, lexicon);
 * -------------------------------------------------------------
 * Generates every way of completing a mnemonic whose first pos
 * letters are already stored in letters, displays the complete
 * mnemonics that are words and returns their number.  When pos
 * has reached the end of the digits the mnemonic is complete;
 * otherwise the function tries, in turn, each letter of the key
 * of the digit at position pos and solves the smaller problem that
 * starts at the next position.
 */

static int RecursiveMnemonics(string digits, int pos, string letters,
                              lexiconADT lexicon)
{
    string choices;
    int i, n;

    if (digits[pos] == '\0') {
        if (!IsWord(lexicon, letters)) return (0);
        printf("%s\n", letters);
        return (1);
    }
    n = 0;
    choices = KeyLetters(digits[pos]);
    for (i = 0; choices[i] != '\0'; i++) {
        letters[pos] = choices[i];
        n += RecursiveMnemonics(digits, pos + 1, letters, lexicon);
    }
    return (n);
}

/*
 * Function: DigitsOnly
 * Usage: digits = DigitsOnly(str);
 * --------------------------------
 * Returns a new string with the digits of str, in the same order.
 */

static string DigitsOnly(string str)
{
    string digits;
    int i, n;

    digits = NewArray(StringLength(str) + 1, char);
    n = 0;
    for (i = 0; str[i] != '\0'; i++) {
        if (isdigit((unsigned char) str[i])) digits[n++] = str[i];
    }
    digits[n] = '\0';
    return (digits);
}

/*
 * Function: KeyLetters
 * Usage: choices = KeyLetters(digit);
 * -----------------------------------
 * Returns the letters printed on the key of the given digit, or
 * the empty string for the keys 0 and 1.
 */

static string KeyLetters(char digit)
{
    switch (digit) {
      case '2': return ("ABC");
      case '3': return ("DEF");
      case '4': return ("GHI");
      case '5': return ("JKL");
      case '6': return ("MNO");
      case '7': return ("PRS");
      case '8': return ("TUV");
      case '9': return ("WXY");
      default:  return ("");
    }
}
