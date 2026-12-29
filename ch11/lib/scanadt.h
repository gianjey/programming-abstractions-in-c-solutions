/*
 * File: scanadt.h
 * ---------------
 * Token scanner.  The interface follows the scanadt.h interface of
 * Chapter 8 of the book, reduced to the operations that the
 * programs of this chapter need.  A token is either a run of
 * letters and digits or a single character of any other kind.
 */

#ifndef _scanadt_h
#define _scanadt_h

#include "genlib.h"

/*
 * Type: scannerADT
 * ----------------
 * The abstract type of a scanner.
 */

typedef struct scannerCDT *scannerADT;

/*
 * Type: spaceOptionT
 * ------------------
 * Tells whether the scanner returns white space as tokens
 * (PreserveSpaces, the default) or skips it (IgnoreSpaces).
 */

typedef enum { PreserveSpaces, IgnoreSpaces } spaceOptionT;

/*
 * Functions: NewScanner, FreeScanner
 * Usage: scanner = NewScanner();
 *        FreeScanner(scanner);
 * ----------------------------------
 * These functions create and release a scanner.
 */

scannerADT NewScanner(void);
void FreeScanner(scannerADT scanner);

/*
 * Function: SetScannerString
 * Usage: SetScannerString(scanner, str);
 * --------------------------------------
 * Makes the scanner read its tokens from a copy of str.
 */

void SetScannerString(scannerADT scanner, string str);

/*
 * Function: ReadToken
 * Usage: token = ReadToken(scanner);
 * ----------------------------------
 * Returns the next token, or the empty string at the end of the
 * input.  The token is newly allocated.
 */

string ReadToken(scannerADT scanner);

/*
 * Function: MoreTokensExist
 * Usage: if (MoreTokensExist(scanner)) . . .
 * ------------------------------------------
 * Returns TRUE if ReadToken would return a token.
 */

bool MoreTokensExist(scannerADT scanner);

/*
 * Function: SaveToken
 * Usage: SaveToken(scanner, token);
 * ---------------------------------
 * Pushes token back, so that the next ReadToken returns it again.
 * Only one token can be saved at a time.
 */

void SaveToken(scannerADT scanner, string token);

/*
 * Functions: SetScannerSpaceOption, GetScannerSpaceOption
 * Usage: SetScannerSpaceOption(scanner, option);
 *        option = GetScannerSpaceOption(scanner);
 * -------------------------------------------------------
 * These functions set and return the white-space option.
 */

void SetScannerSpaceOption(scannerADT scanner, spaceOptionT option);
spaceOptionT GetScannerSpaceOption(scannerADT scanner);

#endif
