/*
 * File: scanadt.c
 * ---------------
 * This file implements the scanadt.h interface.  The interface
 * is the one of the book; the code below was written for this
 * repository.
 *
 * The scanner owns a private copy of the string it is reading
 * and moves a character pointer along it.  That pointer always
 * rests on the first character that has not yet been returned
 * in a token, and scanning is over when it reaches the null
 * character that ends the copy, so the length of the string
 * never has to be known.
 */

#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include "genlib.h"
#include "strlib.h"
#include "scanadt.h"

/*
 * Type: scannerCDT
 * ----------------
 * This is the concrete type of a scanner.
 *
 *   text     -- private copy of the client's string, or NULL as
 *               long as the client has not supplied one
 *   rest     -- the part of text still to be divided into tokens
 *   returned -- the token given back with SaveToken, which goes
 *               out again before anything else is read
 *   holding  -- TRUE if there is such a token
 *   spaces   -- what to do with white space
 */

struct scannerCDT {
    char *text;
    char *rest;
    string returned;
    bool holding;
    spaceOptionT spaces;
};

/* Private function prototypes */

static void NeedText(scannerADT scanner, string caller);
static char *Unread(scannerADT scanner);
static bool IsWordChar(char ch);

/* Exported entries */

scannerADT NewScanner(void)
{
    scannerADT scanner;

    scanner = New(scannerADT);
    scanner->text = scanner->rest = NULL;
    scanner->returned = NULL;
    scanner->holding = FALSE;
    scanner->spaces = PreserveSpaces;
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
    scanner->holding = FALSE;
}

/*
 * Implementation notes: ReadToken
 * -------------------------------
 * A token given back by the client takes precedence.  Otherwise
 * the token begins at the first unread character and is one
 * character long, unless that character is a letter or a digit,
 * in which case the token extends over all the letters and
 * digits that follow.  At the end of the string the length is 0
 * and the token is the empty string.
 */

string ReadToken(scannerADT scanner)
{
    char *start, *stop;
    string token;
    size_t length;

    NeedText(scanner, "ReadToken");
    if (scanner->holding) {
        scanner->holding = FALSE;
        return (scanner->returned);
    }
    start = stop = Unread(scanner);
    if (IsWordChar(*start)) {
        while (IsWordChar(*stop)) stop++;
    } else if (*start != '\0') {
        stop++;
    }
    length = (size_t) (stop - start);
    token = GetBlock(length + 1);
    memcpy(token, start, length);
    token[length] = '\0';
    scanner->rest = stop;
    return (token);
}

bool MoreTokensExist(scannerADT scanner)
{
    NeedText(scanner, "MoreTokensExist");
    if (scanner->holding) return (scanner->returned[0] != '\0');
    return (*Unread(scanner) != '\0');
}

void SaveToken(scannerADT scanner, string token)
{
    NeedText(scanner, "SaveToken");
    if (scanner->holding) {
        Error("SaveToken: The scanner can hold only one saved token");
    }
    scanner->returned = token;
    scanner->holding = (token != NULL);
}

void SetScannerSpaceOption(scannerADT scanner, spaceOptionT option)
{
    scanner->spaces = option;
}

spaceOptionT GetScannerSpaceOption(scannerADT scanner)
{
    return (scanner->spaces);
}

/* Private functions */

/*
 * Function: NeedText
 * Usage: NeedText(scanner, "ReadToken");
 * --------------------------------------
 * This function reports an error on behalf of the exported
 * function named by caller if the scanner has not been given a
 * string yet.
 */

static void NeedText(scannerADT scanner, string caller)
{
    if (scanner->text == NULL) {
        Error("%s: The scanner has no string to scan", caller);
    }
}

/*
 * Function: Unread
 * Usage: cp = Unread(scanner);
 * ----------------------------
 * This function returns the address of the first character that
 * can begin the next token.  When the scanner ignores spaces,
 * the function first moves past any white space, and the
 * scanner stays there.
 */

static char *Unread(scannerADT scanner)
{
    if (scanner->spaces == IgnoreSpaces) {
        while (isspace((unsigned char) *scanner->rest)) scanner->rest++;
    }
    return (scanner->rest);
}

/*
 * Function: IsWordChar
 * Usage: if (IsWordChar(ch)) . . .
 * --------------------------------
 * This function returns TRUE if ch is one of the characters
 * that are grouped into multicharacter tokens, namely a letter
 * or a digit.  The null character is never one of them.
 */

static bool IsWordChar(char ch)
{
    return (isalnum((unsigned char) ch) != 0);
}
