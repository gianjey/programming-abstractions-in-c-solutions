/*
 * File: ex05.c
 * ------------
 * Chapter 5, exercise 5.  This program defines ListMnemonics,
 * which displays every letter combination that corresponds to a
 * telephone number on a Touch-Tone keypad (2 = ABC, 3 = DEF,
 * 4 = GHI, 5 = JKL, 6 = MNO, 7 = PRS, 8 = TUV, 9 = WXY; the
 * letters Q and Z do not appear on the dial).
 */

#include <stdio.h>
#include <ctype.h>
#include "genlib.h"
#include "simpio.h"
#include "strlib.h"

/* Private function prototypes */

static void ListMnemonics(string digits);
static void RecursiveMnemonics(string prefix, string digits);
static string DigitLetters(char digit);

/* Main program */

int main(void)
{
    string digits;

    printf("This program lists the mnemonics for a phone number.\n");
    printf("Enter a string of digits: ");
    digits = GetLine();
    ListMnemonics(digits);
    return (0);
}

/*
 * Function: ListMnemonics
 * Usage: ListMnemonics(digits);
 * -----------------------------
 * This function displays, one per line, all the letter
 * combinations that can be spelled with the keys named by the
 * string digits.  The keys 0 and 1 carry no letters, so those
 * digits stand for themselves in the output.  Any character
 * other than a digit is reported as an error.
 */

static void ListMnemonics(string digits)
{
    int i;

    for (i = 0; i < StringLength(digits); i++) {
        if (!isdigit((unsigned char) IthChar(digits, i))) {
            Error("Illegal character '%c' in number", IthChar(digits, i));
        }
    }
    RecursiveMnemonics("", digits);
}

/*
 * Function: RecursiveMnemonics
 * Usage: RecursiveMnemonics(prefix, digits);
 * ------------------------------------------
 * This function displays every string formed by the letters
 * already chosen (prefix) followed by a letter combination for
 * the remaining digits.  When no digits remain the prefix is
 * complete.  Otherwise each letter on the key of the first digit
 * is appended in turn and the rest is solved recursively.
 */

static void RecursiveMnemonics(string prefix, string digits)
{
    string letters, rest;
    int i;

    if (StringLength(digits) == 0) {
        printf("%s\n", prefix);
    } else {
        letters = DigitLetters(IthChar(digits, 0));
        rest = SubString(digits, 1, StringLength(digits) - 1);
        for (i = 0; i < StringLength(letters); i++) {
            RecursiveMnemonics(
                Concat(prefix, CharToString(IthChar(letters, i))), rest);
        }
    }
}

/*
 * Function: DigitLetters
 * Usage: letters = DigitLetters(digit);
 * -------------------------------------
 * This function returns the letters printed on the key for the
 * given digit.  For 0 and 1, which have no letters, it returns
 * the digit itself as a one-character string.
 */

static string DigitLetters(char digit)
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
      default:  return (CharToString(digit));
    }
}
