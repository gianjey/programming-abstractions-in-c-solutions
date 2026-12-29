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
 *
 * The names and prototypes follow the scanadt.h interface
 * presented in the book (Figure 8-4); the file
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

#endif
