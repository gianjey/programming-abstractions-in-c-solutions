/*
 * File: scantest.c
 * ----------------
 * Chapter 8, programming exercise 10 (test program).
 *
 * The solution of the exercise is in scanadt.h and scanadt.c,
 * which add to the scanner the option of reading numbers as single
 * tokens, either as integers or as real numbers.  The real-number
 * scanner is a simulation of the finite-state machine described in
 * the exercise.
 *
 * This program lets the user try the extension.  It reads lines
 * until a blank line is entered and displays the tokens of each
 * line under the three settings of the number option.  Each token
 * is shown between square brackets.
 */

#include <stdio.h>
#include "genlib.h"
#include "simpio.h"
#include "strlib.h"
#include "scanadt.h"

/* Private function prototypes */

static void DisplayTokens(scannerADT scanner, string line,
                          numberOptionT option, string title);

/* Main program */

int main(void)
{
    scannerADT scanner;
    string line;

    scanner = NewScanner();
    SetScannerSpaceOption(scanner, IgnoreSpaces);
    printf("Enter lines to scan (blank line to stop).\n");
    while (TRUE) {
        printf("> ");
        line = GetLine();
        if (StringLength(line) == 0) break;
        DisplayTokens(scanner, line, ScanNumbersAsLetters,  "Letters: ");
        DisplayTokens(scanner, line, ScanNumbersAsIntegers, "Integers:");
        DisplayTokens(scanner, line, ScanNumbersAsReals,    "Reals:   ");
        FreeBlock(line);
    }
    FreeScanner(scanner);
    return (0);
}

/*
 * Function: DisplayTokens
 * Usage: DisplayTokens(scanner, line, option, title);
 * ---------------------------------------------------
 * Sets the number option of the scanner and displays on one line,
 * after the title, all the tokens the scanner finds in line.
 */

static void DisplayTokens(scannerADT scanner, string line,
                          numberOptionT option, string title)
{
    string token;

    SetScannerNumberOption(scanner, option);
    if (GetScannerNumberOption(scanner) != option) {
        Error("GetScannerNumberOption returned the wrong value");
    }
    SetScannerString(scanner, line);
    printf("%s", title);
    while (MoreTokensExist(scanner)) {
        token = ReadToken(scanner);
        printf(" [%s]", token);
        FreeBlock(token);
    }
    printf("\n");
}
