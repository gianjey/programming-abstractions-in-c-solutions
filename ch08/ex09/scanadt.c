/*
 * File: scanadt.c
 * ---------------
 * Implementation of the scanadt.h interface,
 * including the quoted-string extension of exercise 9.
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
 *   stringOption setting of the string option
 */

struct scannerCDT {
    string text;
    int length;
    int pos;
    string pushedBack;
    spaceOptionT spaceOption;
    stringOptionT stringOption;
};

/* Private function prototypes */

static void RequireString(scannerADT scanner);
static void PrepareForToken(scannerADT scanner);
static void AdvancePastToken(scannerADT scanner);
static string ScanQuotedString(scannerADT scanner);
static char ScanEscapeSequence(scannerADT scanner);
static int HexDigitValue(char ch);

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
    scanner->stringOption = ScanQuotesAsPunctuation;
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
    if (scanner->stringOption == ScanQuotesAsStrings
        && scanner->text[scanner->pos] == '"') {
        return (ScanQuotedString(scanner));
    }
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

void SetScannerStringOption(scannerADT scanner, stringOptionT option)
{
    scanner->stringOption = option;
}

stringOptionT GetScannerStringOption(scannerADT scanner)
{
    return (scanner->stringOption);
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

/*
 * Function: ScanQuotedString
 * Usage: token = ScanQuotedString(scanner);
 * -----------------------------------------
 * Scans a quoted string, which begins at the current position with
 * a quotation mark, and returns it as a token that includes the
 * quotation marks.  Escape sequences are replaced by the characters
 * they represent, so the token can never be longer than the text
 * it comes from; a buffer as long as the rest of the scanner string
 * is therefore always large enough.  Scanning stops after the
 * closing quotation mark or, if there is none, at the end of the
 * string.
 */

static string ScanQuotedString(scannerADT scanner)
{
    string buffer, token;
    int n;
    char ch;

    buffer = NewArray(scanner->length - scanner->pos + 1, char);
    n = 0;
    buffer[n++] = scanner->text[scanner->pos++];
    while (scanner->pos < scanner->length) {
        ch = scanner->text[scanner->pos++];
        if (ch == '"') {
            buffer[n++] = ch;
            break;
        }
        if (ch == '\\' && scanner->pos < scanner->length) {
            ch = ScanEscapeSequence(scanner);
        }
        buffer[n++] = ch;
    }
    buffer[n] = '\0';
    token = CopyString(buffer);
    FreeBlock(buffer);
    return (token);
}

/*
 * Function: ScanEscapeSequence
 * Usage: ch = ScanEscapeSequence(scanner);
 * ----------------------------------------
 * Scans the part of an escape sequence that follows the backslash
 * and returns the character the sequence stands for.  On entry the
 * current position is the character after the backslash, which is
 * known to exist.  An octal code has at most three digits; a
 * hexadecimal code includes all the hexadecimal digits that follow
 * \x (if there are none, the sequence stands for the letter x).
 */

static char ScanEscapeSequence(scannerADT scanner)
{
    char ch;
    int value, nDigits;

    ch = scanner->text[scanner->pos++];
    switch (ch) {
      case 'a': return ('\a');
      case 'b': return ('\b');
      case 'f': return ('\f');
      case 'n': return ('\n');
      case 'r': return ('\r');
      case 't': return ('\t');
      case 'v': return ('\v');
      case 'x':
        if (HexDigitValue(scanner->text[scanner->pos]) < 0) return (ch);
        value = 0;
        while (HexDigitValue(scanner->text[scanner->pos]) >= 0) {
            value = (value * 16
                     + HexDigitValue(scanner->text[scanner->pos++])) % 256;
        }
        return ((char) value);
      default:
        if (ch < '0' || ch > '7') return (ch);
        value = ch - '0';
        nDigits = 1;
        while (nDigits < 3 && scanner->text[scanner->pos] >= '0'
                           && scanner->text[scanner->pos] <= '7') {
            value = value * 8 + (scanner->text[scanner->pos++] - '0');
            nDigits++;
        }
        return ((char) (value % 256));
    }
}

/*
 * Function: HexDigitValue
 * Usage: value = HexDigitValue(ch);
 * ---------------------------------
 * Returns the value of ch as a hexadecimal digit, or -1 if ch is
 * not a hexadecimal digit.
 */

static int HexDigitValue(char ch)
{
    if (ch >= '0' && ch <= '9') return (ch - '0');
    if (ch >= 'a' && ch <= 'f') return (ch - 'a' + 10);
    if (ch >= 'A' && ch <= 'F') return (ch - 'A' + 10);
    return (-1);
}
