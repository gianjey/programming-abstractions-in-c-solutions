/*
 * File: scantest.c
 * ----------------
 * Chapter 8, programming exercise 9 (test program).
 *
 * The solution of the exercise is in scanadt.h and scanadt.c,
 * which add to the scanner the option of reading a quoted string
 * as a single token, including the interpretation of the ANSI C
 * escape sequences (the "extra challenge" of the exercise).
 *
 * This program lets the user try the extension.  It reads lines
 * until a blank line is entered and displays the tokens of each
 * line twice: first with the default setting, in which quotation
 * marks are ordinary punctuation, and then with the option
 * ScanQuotesAsStrings.  Each token is shown between square
 * brackets; characters that cannot be printed, such as the newline
 * produced by \n, are shown as their code in angle brackets.
 */

#include <stdio.h>
#include <ctype.h>
#include "genlib.h"
#include "simpio.h"
#include "strlib.h"
#include "scanadt.h"

/* Private function prototypes */

static void DisplayTokens(scannerADT scanner, string line);
static void DisplayToken(string token);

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
        SetScannerStringOption(scanner, ScanQuotesAsPunctuation);
        printf("Quotes as punctuation:");
        DisplayTokens(scanner, line);
        SetScannerStringOption(scanner, ScanQuotesAsStrings);
        if (GetScannerStringOption(scanner) != ScanQuotesAsStrings) {
            Error("GetScannerStringOption returned the wrong value");
        }
        printf("Quotes as strings:    ");
        DisplayTokens(scanner, line);
        FreeBlock(line);
    }
    FreeScanner(scanner);
    return (0);
}

/*
 * Function: DisplayTokens
 * Usage: DisplayTokens(scanner, line);
 * ------------------------------------
 * Displays on one line all the tokens that the scanner finds in
 * line with its current options.
 */

static void DisplayTokens(scannerADT scanner, string line)
{
    string token;

    SetScannerString(scanner, line);
    while (MoreTokensExist(scanner)) {
        token = ReadToken(scanner);
        printf(" ");
        DisplayToken(token);
        FreeBlock(token);
    }
    printf("\n");
}

/*
 * Function: DisplayToken
 * Usage: DisplayToken(token);
 * ---------------------------
 * Displays a token between square brackets.  A character that is
 * not printable appears as its decimal code in angle brackets, so
 * that for example a tab is shown as <9>.
 */

static void DisplayToken(string token)
{
    int i;

    printf("[");
    for (i = 0; token[i] != '\0'; i++) {
        if (isprint((unsigned char) token[i])) {
            printf("%c", token[i]);
        } else {
            printf("<%d>", (unsigned char) token[i]);
        }
    }
    printf("]");
}
