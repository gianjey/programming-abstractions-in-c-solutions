/*
 * File: scanadt.c
 * ---------------
 * Implementation of the scanadt.h interface.
 */

#include <stdio.h>
#include <ctype.h>
#include "genlib.h"
#include "strlib.h"
#include "scanadt.h"

/*
 * Type: scannerCDT
 * ----------------
 * Concrete representation of a scanner:
 *
 *   text         private copy of the string being scanned (NULL
 *                until SetScannerString is called)
 *   length       number of characters in text
 *   pos          index of the next character to be scanned
 *   pushedBack   token given back with SaveToken (NULL if none)
 *   spaceOption  setting of the space option
 */

struct scannerCDT {
    string text;
    int length;
    int pos;
    string pushedBack;
    spaceOptionT spaceOption;
};

/* Private function prototypes */

static void RequireString(scannerADT scanner);
static void PrepareForToken(scannerADT scanner);
static void AdvancePastToken(scannerADT scanner);

/* Exported entries */

scannerADT NewScanner(void)
{
    scannerADT scanner;

    scanner = New(scannerADT);
    scanner->text = NULL;
    scanner->length = 0;
    scanner->pos = 0;
    scanner->pushedBack = NULL;
    scanner->spaceOption = PreserveSpaces;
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
    scanner->text = copy;
    scanner->length = StringLength(copy);
    scanner->pos = 0;
    scanner->pushedBack = NULL;
}

string ReadToken(scannerADT scanner)
{
    string token;
    int first;

    RequireString(scanner);
    token = scanner->pushedBack;
    if (token != NULL) {
        scanner->pushedBack = NULL;
        return (token);
    }
    PrepareForToken(scanner);
    if (scanner->pos == scanner->length) return (CopyString(""));
    first = scanner->pos;
    AdvancePastToken(scanner);
    return (SubString(scanner->text, first, scanner->pos - 1));
}

bool MoreTokensExist(scannerADT scanner)
{
    RequireString(scanner);
    if (scanner->pushedBack != NULL) {
        return (scanner->pushedBack[0] != '\0');
    }
    PrepareForToken(scanner);
    return (scanner->pos < scanner->length);
}

void SaveToken(scannerADT scanner, string token)
{
    RequireString(scanner);
    if (scanner->pushedBack != NULL) {
        Error("SaveToken: a token is already waiting to be read again");
    }
    scanner->pushedBack = token;
}

void SetScannerSpaceOption(scannerADT scanner, spaceOptionT option)
{
    scanner->spaceOption = option;
}

spaceOptionT GetScannerSpaceOption(scannerADT scanner)
{
    return (scanner->spaceOption);
}

/* Private functions */

/*
 * Function: RequireString
 * Usage: RequireString(scanner);
 * ------------------------------
 * Calls Error if the client has not yet given the scanner a string
 * to work on.
 */

static void RequireString(scannerADT scanner)
{
    if (scanner->text == NULL) {
        Error("The scanner has no string: call SetScannerString first");
    }
}

/*
 * Function: PrepareForToken
 * Usage: PrepareForToken(scanner);
 * --------------------------------
 * Moves the scanner to the position at which the next token
 * begins.  That is the current position, unless the client asked
 * for spaces to be ignored: in that case the whitespace characters
 * found there are skipped.
 */

static void PrepareForToken(scannerADT scanner)
{
    if (scanner->spaceOption != IgnoreSpaces) return;
    while (scanner->pos < scanner->length
           && isspace((unsigned char) scanner->text[scanner->pos])) {
        scanner->pos++;
    }
}

/*
 * Function: AdvancePastToken
 * Usage: AdvancePastToken(scanner);
 * ---------------------------------
 * Moves the scanner from the first character of a token to the
 * character that follows the token.  A token that begins with a
 * letter or a digit extends over all the letters and digits that
 * follow; any other character is a token by itself.
 */

static void AdvancePastToken(scannerADT scanner)
{
    if (!isalnum((unsigned char) scanner->text[scanner->pos])) {
        scanner->pos++;
        return;
    }
    while (scanner->pos < scanner->length
           && isalnum((unsigned char) scanner->text[scanner->pos])) {
        scanner->pos++;
    }
}
