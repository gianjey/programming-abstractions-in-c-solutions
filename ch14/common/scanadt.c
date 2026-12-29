/*
 * File: scanadt.c
 * ---------------
 * Token scanner behind the scanadt.h interface, written for this
 * repository.  The scanner walks along its own copy of the string
 * with a pointer and cuts the tokens out of it one at a time.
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
 * text       -- the scanner's copy of the string, or NULL as long
 *               as the client has not supplied one
 * unread     -- the place in text where the next token is looked for
 * returned   -- the token given back with SaveToken, or NULL
 * skipBlanks -- TRUE when white space is skipped (IgnoreSpaces)
 */

struct scannerCDT {
    char *text;
    char *unread;
    string returned;
    bool skipBlanks;
};

/* Private function prototypes */

static void NeedText(scannerADT scanner);
static char *TokenStart(scannerADT scanner);
static size_t TokenLength(const char *start);

/* Exported entries */

scannerADT NewScanner(void)
{
    scannerADT scanner;

    scanner = New(scannerADT);
    scanner->text = scanner->unread = NULL;
    scanner->returned = NULL;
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
    scanner->text = scanner->unread = copy;
    scanner->returned = NULL;
}

/*
 * Implementation notes: ReadToken
 * -------------------------------
 * A token given back with SaveToken comes first.  Otherwise the
 * token is cut out of the text: TokenStart finds where it begins
 * and TokenLength how long it is (0 at the end of the text, which
 * gives the empty string).  The token is returned in storage of
 * its own.
 */

string ReadToken(scannerADT scanner)
{
    string token;
    char *start;
    size_t length;

    NeedText(scanner);
    token = scanner->returned;
    if (token != NULL) {
        scanner->returned = NULL;
        return (token);
    }
    start = TokenStart(scanner);
    length = TokenLength(start);
    token = GetBlock(length + 1);
    memcpy(token, start, length);
    token[length] = '\0';
    scanner->unread = start + length;
    return (token);
}

bool MoreTokensExist(scannerADT scanner)
{
    NeedText(scanner);
    if (scanner->returned != NULL) return (scanner->returned[0] != '\0');
    return (*TokenStart(scanner) != '\0');
}

void SaveToken(scannerADT scanner, string token)
{
    NeedText(scanner);
    if (scanner->returned != NULL) {
        Error("The scanner can hold only one saved token");
    }
    scanner->returned = token;
}

void SetScannerSpaceOption(scannerADT scanner, spaceOptionT option)
{
    scanner->skipBlanks = (option == IgnoreSpaces);
}

spaceOptionT GetScannerSpaceOption(scannerADT scanner)
{
    return (scanner->skipBlanks ? IgnoreSpaces : PreserveSpaces);
}

string RestOfScannerString(scannerADT scanner)
{
    NeedText(scanner);
    return (CopyString(scanner->unread));
}

/* Private functions */

/*
 * Function: NeedText
 * Usage: NeedText(scanner);
 * -------------------------
 * This function reports an error if the scanner has not been
 * given a string yet.
 */

static void NeedText(scannerADT scanner)
{
    if (scanner->text == NULL) {
        Error("The scanner has no string to read from");
    }
}

/*
 * Function: TokenStart
 * Usage: start = TokenStart(scanner);
 * -----------------------------------
 * This function returns the place where the next token begins.
 * When white space is skipped, the scanner is first moved past
 * it, for good.
 */

static char *TokenStart(scannerADT scanner)
{
    if (scanner->skipBlanks) {
        while (isspace((unsigned char) *scanner->unread)) {
            scanner->unread++;
        }
    }
    return (scanner->unread);
}

/*
 * Function: TokenLength
 * Usage: length = TokenLength(start);
 * -----------------------------------
 * This function returns the length of the token that begins at
 * start: a whole run of letters and digits, one character of any
 * other kind, or nothing at the end of the text.
 */

static size_t TokenLength(const char *start)
{
    size_t length;

    if (*start == '\0') return (0);
    if (!isalnum((unsigned char) *start)) return (1);
    length = 1;
    while (isalnum((unsigned char) start[length])) {
        length++;
    }
    return (length);
}
