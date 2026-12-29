/*
 * File: scanadt.c
 * ---------------
 * Implementation of the scanadt.h interface,
 * including the quoted-string extension of exercise 9 and the
 * number extension of exercise 10.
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
 *   str          private copy of the string being scanned (NULL
 *                until SetScannerString is called)
 *   len          length of str, kept to avoid recomputing it
 *   cp           index of the next character to be scanned
 *   savedToken   token given back with SaveToken (NULL if none)
 *   spaceOption  setting of the space option
 *   stringOption setting of the string option
 *   numberOption setting of the number option
 */

struct scannerCDT {
    string str;
    int len;
    int cp;
    string savedToken;
    spaceOptionT spaceOption;
    stringOptionT stringOption;
    numberOptionT numberOption;
};

/* Private function prototypes */

static void SkipSpaces(scannerADT scanner);
static int ScanToEndOfIdentifier(scannerADT scanner);
static string ScanQuotedString(scannerADT scanner);
static char ScanEscapeSequence(scannerADT scanner);
static int HexDigitValue(char ch);
static int ScanToEndOfInteger(scannerADT scanner);
static int ScanToEndOfReal(scannerADT scanner);

/* Exported entries */

scannerADT NewScanner(void)
{
    scannerADT scanner;

    scanner = New(scannerADT);
    scanner->str = NULL;
    scanner->len = 0;
    scanner->cp = 0;
    scanner->savedToken = NULL;
    scanner->spaceOption = PreserveSpaces;
    scanner->stringOption = ScanQuotesAsPunctuation;
    scanner->numberOption = ScanNumbersAsLetters;
    return (scanner);
}

void FreeScanner(scannerADT scanner)
{
    if (scanner->str != NULL) FreeBlock(scanner->str);
    FreeBlock(scanner);
}

void SetScannerString(scannerADT scanner, string str)
{
    if (scanner->str != NULL) FreeBlock(scanner->str);
    scanner->str = CopyString(str);
    scanner->len = StringLength(str);
    scanner->cp = 0;
    scanner->savedToken = NULL;
}

string ReadToken(scannerADT scanner)
{
    char ch;
    string token;
    int start, finish;

    if (scanner->str == NULL) {
        Error("SetScannerString has not been called");
    }
    if (scanner->savedToken != NULL) {
        token = scanner->savedToken;
        scanner->savedToken = NULL;
        return (token);
    }
    if (scanner->spaceOption == IgnoreSpaces) SkipSpaces(scanner);
    start = finish = scanner->cp;
    if (start >= scanner->len) return (CopyString(""));
    ch = scanner->str[scanner->cp];
    if (ch == '"' && scanner->stringOption == ScanQuotesAsStrings) {
        return (ScanQuotedString(scanner));
    }
    if (isdigit((unsigned char) ch)
        && scanner->numberOption == ScanNumbersAsIntegers) {
        finish = ScanToEndOfInteger(scanner);
    } else if (isdigit((unsigned char) ch)
               && scanner->numberOption == ScanNumbersAsReals) {
        finish = ScanToEndOfReal(scanner);
    } else if (isalnum((unsigned char) ch)) {
        finish = ScanToEndOfIdentifier(scanner);
    } else {
        scanner->cp++;
    }
    return (SubString(scanner->str, start, finish));
}

bool MoreTokensExist(scannerADT scanner)
{
    if (scanner->str == NULL) {
        Error("SetScannerString has not been called");
    }
    if (scanner->savedToken != NULL) {
        return (!StringEqual(scanner->savedToken, ""));
    }
    if (scanner->spaceOption == IgnoreSpaces) SkipSpaces(scanner);
    return (scanner->cp < scanner->len);
}

void SaveToken(scannerADT scanner, string token)
{
    if (scanner->str == NULL) {
        Error("SetScannerString has not been called");
    }
    if (scanner->savedToken != NULL) {
        Error("Token has already been saved");
    }
    scanner->savedToken = token;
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

void SetScannerNumberOption(scannerADT scanner, numberOptionT option)
{
    scanner->numberOption = option;
}

numberOptionT GetScannerNumberOption(scannerADT scanner)
{
    return (scanner->numberOption);
}

/* Private functions */

/*
 * Function: SkipSpaces
 * Usage: SkipSpaces(scanner);
 * ---------------------------
 * Advances the scanner to the next character that is not
 * whitespace.  The null character at the end of the string is not
 * whitespace, so the loop cannot run past it.
 */

static void SkipSpaces(scannerADT scanner)
{
    while (isspace((unsigned char) scanner->str[scanner->cp])) {
        scanner->cp++;
    }
}

/*
 * Function: ScanToEndOfIdentifier
 * Usage: finish = ScanToEndOfIdentifier(scanner);
 * -----------------------------------------------
 * Advances the scanner past a sequence of letters and digits and
 * returns the index of the last character of the sequence.
 */

static int ScanToEndOfIdentifier(scannerADT scanner)
{
    while (isalnum((unsigned char) scanner->str[scanner->cp])) {
        scanner->cp++;
    }
    return (scanner->cp - 1);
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

    buffer = NewArray(scanner->len - scanner->cp + 1, char);
    n = 0;
    buffer[n++] = scanner->str[scanner->cp++];
    while (scanner->cp < scanner->len) {
        ch = scanner->str[scanner->cp++];
        if (ch == '"') {
            buffer[n++] = ch;
            break;
        }
        if (ch == '\\' && scanner->cp < scanner->len) {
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

    ch = scanner->str[scanner->cp++];
    switch (ch) {
      case 'a': return ('\a');
      case 'b': return ('\b');
      case 'f': return ('\f');
      case 'n': return ('\n');
      case 'r': return ('\r');
      case 't': return ('\t');
      case 'v': return ('\v');
      case 'x':
        if (HexDigitValue(scanner->str[scanner->cp]) < 0) return (ch);
        value = 0;
        while (HexDigitValue(scanner->str[scanner->cp]) >= 0) {
            value = (value * 16
                     + HexDigitValue(scanner->str[scanner->cp++])) % 256;
        }
        return ((char) value);
      default:
        if (ch < '0' || ch > '7') return (ch);
        value = ch - '0';
        nDigits = 1;
        while (nDigits < 3 && scanner->str[scanner->cp] >= '0'
                           && scanner->str[scanner->cp] <= '7') {
            value = value * 8 + (scanner->str[scanner->cp++] - '0');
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

/*
 * Function: ScanToEndOfInteger
 * Usage: finish = ScanToEndOfInteger(scanner);
 * --------------------------------------------
 * Advances the scanner past a sequence of digits and returns the
 * index of the last digit.
 */

static int ScanToEndOfInteger(scannerADT scanner)
{
    while (isdigit((unsigned char) scanner->str[scanner->cp])) {
        scanner->cp++;
    }
    return (scanner->cp - 1);
}

/*
 * Function: ScanToEndOfReal
 * Usage: finish = ScanToEndOfReal(scanner);
 * -----------------------------------------
 * Advances the scanner past the longest sequence of characters
 * that forms a real number and returns the index of its last
 * character.  The function simulates the finite-state machine
 * given in the exercise:
 *
 *   state            input          next state
 *   InitialState     digit          BeforeDecimalPoint (final)
 *   BeforeDecimal..  digit          BeforeDecimalPoint
 *                    .              AfterDecimalPoint  (final)
 *                    E or e         StartingExponent
 *   AfterDecimal..   digit          AfterDecimalPoint
 *                    E or e         StartingExponent
 *   StartingExponent + or -         FoundExponentSign
 *                    digit          ScanningExponent   (final)
 *   FoundExponent..  digit          ScanningExponent
 *   ScanningExponent digit          ScanningExponent
 *
 * The machine stops when no transition applies to the current
 * character.  If it stops in a state that is not final -- for
 * example after the E of "2E+" or of "3Ex" -- the characters read
 * since the last final state are not part of the number, so the
 * scanner goes back to the position it had in that state.
 */

typedef enum {
    InitialState,
    BeforeDecimalPoint,
    AfterDecimalPoint,
    StartingExponent,
    FoundExponentSign,
    ScanningExponent,
    FinalState
} scanStateT;

static int ScanToEndOfReal(scannerADT scanner)
{
    scanStateT state;
    int lastFinal;
    char ch;

    state = InitialState;
    lastFinal = scanner->cp;
    while (state != FinalState) {
        ch = scanner->str[scanner->cp];
        switch (state) {
          case InitialState:
            state = isdigit((unsigned char) ch) ? BeforeDecimalPoint
                                                : FinalState;
            break;
          case BeforeDecimalPoint:
            if (ch == '.') {
                state = AfterDecimalPoint;
            } else if (ch == 'E' || ch == 'e') {
                state = StartingExponent;
            } else if (!isdigit((unsigned char) ch)) {
                state = FinalState;
            }
            break;
          case AfterDecimalPoint:
            if (ch == 'E' || ch == 'e') {
                state = StartingExponent;
            } else if (!isdigit((unsigned char) ch)) {
                state = FinalState;
            }
            break;
          case StartingExponent:
            if (ch == '+' || ch == '-') {
                state = FoundExponentSign;
            } else if (isdigit((unsigned char) ch)) {
                state = ScanningExponent;
            } else {
                state = FinalState;
            }
            break;
          case FoundExponentSign:
            state = isdigit((unsigned char) ch) ? ScanningExponent
                                                : FinalState;
            break;
          case ScanningExponent:
            if (!isdigit((unsigned char) ch)) state = FinalState;
            break;
          default:
            state = FinalState;
            break;
        }
        if (state != FinalState) {
            scanner->cp++;
            if (state == BeforeDecimalPoint || state == AfterDecimalPoint
                                            || state == ScanningExponent) {
                lastFinal = scanner->cp;
            }
        }
    }
    scanner->cp = lastFinal;
    return (scanner->cp - 1);
}
