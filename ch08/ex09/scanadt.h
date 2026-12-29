/*
 * File: scanadt.h
 * ---------------
 * Interface to the token scanner abstraction used by the solutions
 * of chapter 8.  A scanner divides a string into tokens, where a
 * token is either
 *
 *   - a sequence of consecutive letters and digits, or
 *   - a single character of any other kind (punctuation, space).
 *
 * An option, off by default, makes the scanner recognize quoted
 * strings as single tokens (the extension asked for by exercise 9).
 *
 * The names and prototypes follow the scanadt.h interface
 * presented in the book (Figures 8-4 and 8-7); the file
 * itself was written for this repository.
 */

#ifndef _scanadt_h
#define _scanadt_h

#include "genlib.h"

/*
 * Type: scannerADT
 * ----------------
 * The abstract type of a scanner.  Each value is an independent
 * scanner with its own string, position and options, so a client
 * can use several of them at once.
 */

typedef struct scannerCDT *scannerADT;

/*
 * Function: NewScanner
 * Usage: scanner = NewScanner();
 * ------------------------------
 * Creates a new scanner.  No string is associated with it until
 * the client calls SetScannerString.
 */

scannerADT NewScanner(void);

/*
 * Function: FreeScanner
 * Usage: FreeScanner(scanner);
 * ----------------------------
 * Frees the storage of the scanner.
 */

void FreeScanner(scannerADT scanner);

/*
 * Function: SetScannerString
 * Usage: SetScannerString(scanner, str);
 * --------------------------------------
 * Makes the scanner start reading tokens from the beginning of
 * str.  The scanner keeps a private copy of the string.
 */

void SetScannerString(scannerADT scanner, string str);

/*
 * Function: ReadToken
 * Usage: token = ReadToken(scanner);
 * ----------------------------------
 * Returns the next token as a newly allocated string, or the empty
 * string if no tokens are left.
 */

string ReadToken(scannerADT scanner);

/*
 * Function: MoreTokensExist
 * Usage: if (MoreTokensExist(scanner)) . . .
 * ------------------------------------------
 * Returns TRUE as long as ReadToken has more tokens to return.
 */

bool MoreTokensExist(scannerADT scanner);

/*
 * Function: SaveToken
 * Usage: SaveToken(scanner, token);
 * ---------------------------------
 * Gives a token back to the scanner, which will return it at the
 * next call to ReadToken.  Only one token can be saved at a time.
 */

void SaveToken(scannerADT scanner, string token);

/*
 * Functions: SetScannerSpaceOption, GetScannerSpaceOption
 * Usage: SetScannerSpaceOption(scanner, option);
 *        option = GetScannerSpaceOption(scanner);
 * -------------------------------------------------------
 * The space option determines whether whitespace characters are
 * returned as tokens (PreserveSpaces, the default) or skipped
 * (IgnoreSpaces).
 */

typedef enum { PreserveSpaces, IgnoreSpaces } spaceOptionT;

void SetScannerSpaceOption(scannerADT scanner, spaceOptionT option);
spaceOptionT GetScannerSpaceOption(scannerADT scanner);

/*
 * Functions: SetScannerStringOption, GetScannerStringOption
 * Usage: SetScannerStringOption(scanner, option);
 *        option = GetScannerStringOption(scanner);
 * ---------------------------------------------------------
 * The string option determines how a double quotation mark is
 * scanned.  With ScanQuotesAsPunctuation, the default, it is a
 * one-character token like any other punctuation mark.  With
 * ScanQuotesAsStrings, a token that begins with a quotation mark
 * extends up to the matching closing quotation mark, and both
 * marks are part of the token so that the client can tell a
 * string from the other tokens.
 *
 * Inside a string the escape sequences of ANSI C are interpreted:
 * the token contains the character that the sequence stands for.
 * The sequences are \a \b \f \n \r \t \v \\ \' \" \?, an octal
 * code of one to three digits (\ooo) and a hexadecimal code
 * (\xhh).  A backslash followed by any other character stands for
 * that character.  In particular, \" does not end the string.
 *
 * If the closing quotation mark is missing, the token extends to
 * the end of the scanner string and does not end with a quotation
 * mark.  Because tokens are C strings, a string token cannot
 * contain the null character: the escape sequence \0 produces a
 * token that ends at that point.
 */

typedef enum {
    ScanQuotesAsPunctuation,
    ScanQuotesAsStrings
} stringOptionT;

void SetScannerStringOption(scannerADT scanner, stringOptionT option);
stringOptionT GetScannerStringOption(scannerADT scanner);

#endif
