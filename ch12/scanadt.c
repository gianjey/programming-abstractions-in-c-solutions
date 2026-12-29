/*
 * File: scanadt.c
 * ---------------
 * Chapter 12 -- support module for exercise 2.
 * This file implements the scanadt.h interface.  The interface has
 * the names and the behavior of the scanner abstraction of Chapter
 * 8 of the book; the implementation was written for this
 * repository.
 */

#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "genlib.h"
#include "strlib.h"
#include "scanadt.h"

/*
 * Type: scannerCDT
 * ----------------
 * text       -- Private copy of the string given to the scanner,
 *               or NULL as long as no string has been given
 * unread     -- Address, inside text, of the first character that
 *               no token has used yet (the terminating null
 *               character when the string is exhausted)
 * pushedBack -- Token handed back by the client with SaveToken and
 *               not yet read again, or NULL
 * skipBlanks -- TRUE when whitespace is not to be reported
 */

struct scannerCDT {
    string text;
    char *unread;
    string pushedBack;
    bool skipBlanks;
};

/* Private function prototypes */

static char *NextTokenStart(scannerADT scanner, string caller);
static bool IsWordChar(char ch);

/* Exported entries */

scannerADT NewScanner(void)
{
    scannerADT scanner;

    scanner = New(scannerADT);
    scanner->text = scanner->unread = NULL;
    scanner->pushedBack = NULL;
    scanner->skipBlanks = FALSE;
    return (scanner);
}

void FreeScanner(scannerADT scanner)
{
    if (scanner->text != NULL) FreeBlock(scanner->text);
    FreeBlock(scanner);
}

void SetScannerString(scannerADT scanner, string str)
{
    string copy;

    copy = CopyString(str);
    if (scanner->text != NULL) FreeBlock(scanner->text);
    scanner->text = scanner->unread = copy;
    scanner->pushedBack = NULL;
}

/*
 * Implementation notes: ReadToken
 * -------------------------------
 * A pushed-back token takes precedence over the string.  Otherwise
 * the token runs from the first unread character up to, but not
 * including, the character at address limit: one character further
 * on, or the end of the word if the token starts with a letter or
 * a digit.
 */

string ReadToken(scannerADT scanner)
{
    char *start, *limit;
    string token;

    start = NextTokenStart(scanner, "ReadToken");
    if (scanner->pushedBack != NULL) {
        token = scanner->pushedBack;
        scanner->pushedBack = NULL;
        return (token);
    }
    if (*start == '\0') return (CopyString(""));
    limit = start + 1;
    if (IsWordChar(*start)) {
        while (IsWordChar(*limit)) limit++;
    }
    scanner->unread = limit;
    token = GetBlock(limit - start + 1);
    memcpy(token, start, limit - start);
    token[limit - start] = '\0';
    return (token);
}

bool MoreTokensExist(scannerADT scanner)
{
    char *start;

    start = NextTokenStart(scanner, "MoreTokensExist");
    if (scanner->pushedBack != NULL) {
        return (scanner->pushedBack[0] != '\0');
    }
    return (*start != '\0');
}

void SaveToken(scannerADT scanner, string token)
{
    if (scanner->text == NULL) {
        Error("SaveToken: the scanner has no string to scan");
    }
    if (scanner->pushedBack != NULL) {
        Error("SaveToken: only one token can be saved at a time");
    }
    scanner->pushedBack = token;
}

void SetScannerSpaceOption(scannerADT scanner, spaceOptionT option)
{
    scanner->skipBlanks = (option == IgnoreSpaces);
}

spaceOptionT GetScannerSpaceOption(scannerADT scanner)
{
    return ((scanner->skipBlanks) ? IgnoreSpaces : PreserveSpaces);
}

/* Private functions */

/*
 * Function: NextTokenStart
 * Usage: start = NextTokenStart(scanner, "ReadToken");
 * ----------------------------------------------------
 * Returns the address at which the next token taken from the string
 * begins.  The function first checks that the scanner has a string
 * (the second argument is the name of the exported function, for
 * the error message).  If a token has been pushed back the string
 * is left alone; otherwise, when whitespace is being ignored, the
 * unread position moves past it, so that the result points either
 * to the first character of a token or to the end of the string.
 */

static char *NextTokenStart(scannerADT scanner, string caller)
{
    if (scanner->text == NULL) {
        Error("%s: the scanner has no string to scan", caller);
    }
    if (scanner->pushedBack == NULL && scanner->skipBlanks) {
        while (isspace((unsigned char) *scanner->unread)) {
            scanner->unread++;
        }
    }
    return (scanner->unread);
}

/*
 * Function: IsWordChar
 * Usage: if (IsWordChar(ch)) . . .
 * --------------------------------
 * Returns TRUE if ch is a letter or a digit, the characters that
 * are grouped into multicharacter tokens.  The null character at
 * the end of the string is neither.
 */

static bool IsWordChar(char ch)
{
    return (isalnum((unsigned char) ch) != 0);
}
