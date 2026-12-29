/*
 * File: scanadt.c
 * ---------------
 * Implementation of the scanadt.h interface, written for this
 * repository.  The scanner keeps a private copy of the text and a
 * pointer to the first character it has not delivered yet; a token
 * is cut out of the text by measuring how many characters it takes.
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
 * text       -- Private copy of the string to scan (NULL until the
 *               client supplies one)
 * rest       -- Points into text, at the first unread character
 * pending    -- Token handed back with SaveToken, to be delivered
 *               before anything else (NULL if there is none)
 * skipBlanks -- TRUE if white space is not to be returned as tokens
 */

struct scannerCDT {
    char *text;
    char *rest;
    string pending;
    bool skipBlanks;
};

/* Private function prototypes */

static void RequireText(scannerADT scanner, string caller);
static void PassBlanks(scannerADT scanner);
static int TokenSpan(char *start);

/* Exported entries */

scannerADT NewScanner(void)
{
    scannerADT scanner;

    scanner = New(scannerADT);
    scanner->text = scanner->rest = NULL;
    scanner->pending = NULL;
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
    char *copy;

    copy = CopyString(str);
    if (scanner->text != NULL) FreeBlock(scanner->text);
    scanner->text = scanner->rest = copy;
    scanner->pending = NULL;
}

string ReadToken(scannerADT scanner)
{
    string token;
    int span;

    RequireText(scanner, "ReadToken");
    token = scanner->pending;
    if (token != NULL) {
        scanner->pending = NULL;
        return (token);
    }
    PassBlanks(scanner);
    span = TokenSpan(scanner->rest);
    token = GetBlock(span + 1);
    memcpy(token, scanner->rest, span);
    token[span] = '\0';
    scanner->rest += span;
    return (token);
}

bool MoreTokensExist(scannerADT scanner)
{
    RequireText(scanner, "MoreTokensExist");
    if (scanner->pending != NULL) return (scanner->pending[0] != '\0');
    PassBlanks(scanner);
    return (*scanner->rest != '\0');
}

void SaveToken(scannerADT scanner, string token)
{
    RequireText(scanner, "SaveToken");
    if (scanner->pending != NULL) {
        Error("SaveToken: a saved token is still waiting to be read");
    }
    scanner->pending = token;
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
 * Function: RequireText
 * Usage: RequireText(scanner, "ReadToken");
 * -----------------------------------------
 * Reports an error on behalf of the exported function named by
 * caller if the scanner has not been given a string yet.
 */

static void RequireText(scannerADT scanner, string caller)
{
    if (scanner->text == NULL) {
        Error("%s: the scanner has no string to read from", caller);
    }
}

/*
 * Function: PassBlanks
 * Usage: PassBlanks(scanner);
 * ---------------------------
 * If the scanner is set to ignore white space, moves the reading
 * position to the next character that is not white space (or to
 * the end of the text).  Otherwise the function does nothing.
 */

static void PassBlanks(scannerADT scanner)
{
    if (!scanner->skipBlanks) return;
    while (isspace((unsigned char) *scanner->rest)) {
        scanner->rest++;
    }
}

/*
 * Function: TokenSpan
 * Usage: span = TokenSpan(start);
 * -------------------------------
 * Returns the number of characters in the token that begins at
 * start: the length of the run of letters and digits found there
 * or, if the first character is of another kind, 1.  At the end
 * of the text the result is 0, which makes ReadToken return the
 * empty string.
 */

static int TokenSpan(char *start)
{
    int span;

    if (*start == '\0') return (0);
    span = 0;
    while (isalnum((unsigned char) start[span])) {
        span++;
    }
    return ((span == 0) ? 1 : span);
}
