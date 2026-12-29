/*
 * File: scanadt.h
 * ---------------
 * Chapter 12 -- support module for exercise 2.
 * This interface is a token scanner whose names and behavior follow
 * the scanadt.h interface of Chapter 8 of the book; it was rewritten
 * here so that this chapter folder does not depend on any other.
 *
 * A token is either a run of consecutive letters and digits or a
 * single character of any other kind.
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
 * Tells the scanner whether whitespace characters are returned as
 * tokens (PreserveSpaces, the default) or skipped (IgnoreSpaces).
 */

typedef enum { PreserveSpaces, IgnoreSpaces } spaceOptionT;

/*
 * Functions: NewScanner, FreeScanner
 * Usage: scanner = NewScanner();
 *        FreeScanner(scanner);
 * ----------------------------------
 * NewScanner allocates a scanner; FreeScanner releases its storage.
 */

scannerADT NewScanner(void);
void FreeScanner(scannerADT scanner);

/*
 * Function: SetScannerString
 * Usage: SetScannerString(scanner, str);
 * --------------------------------------
 * Makes the scanner read its tokens from (a private copy of) str.
 */

void SetScannerString(scannerADT scanner, string str);

/*
 * Function: ReadToken
 * Usage: token = ReadToken(scanner);
 * ----------------------------------
 * Returns the next token, or the empty string when none is left.
 */

string ReadToken(scannerADT scanner);

/*
 * Function: MoreTokensExist
 * Usage: if (MoreTokensExist(scanner)) . . .
 * ------------------------------------------
 * Returns TRUE as long as ReadToken has something left to return.
 */

bool MoreTokensExist(scannerADT scanner);

/*
 * Function: SaveToken
 * Usage: SaveToken(scanner, token);
 * ---------------------------------
 * Stores token so that the next call to ReadToken returns it again.
 * Only one token can be saved at a time.
 */

void SaveToken(scannerADT scanner, string token);

/*
 * Functions: SetScannerSpaceOption, GetScannerSpaceOption
 * Usage: SetScannerSpaceOption(scanner, option);
 *        option = GetScannerSpaceOption(scanner);
 * -------------------------------------------------------
 * These functions set and return the way whitespace is treated.
 */

void SetScannerSpaceOption(scannerADT scanner, spaceOptionT option);
spaceOptionT GetScannerSpaceOption(scannerADT scanner);

#endif
