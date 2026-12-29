/*
 * File: scanadt.h
 * ---------------
 * This interface exports a scanner that divides a string into
 * tokens.  It follows the scanadt.h interface of Chapter 8 of
 * the book (with the SaveToken function used by the parser of
 * Chapter 14).  A token is either
 *
 * 1. a sequence of consecutive letters and digits, or
 * 2. a single character of any other kind.
 *
 * Typical use:
 *
 *     scanner = NewScanner();
 *     SetScannerString(scanner, line);
 *     while (MoreTokensExist(scanner)) {
 *         token = ReadToken(scanner);
 *         . . . process the token . . .
 *     }
 *     FreeScanner(scanner);
 */

#ifndef _scanadt_h
#define _scanadt_h

#include "genlib.h"

/*
 * Type: scannerADT
 * ----------------
 * This is the abstract type of a scanner.
 */

typedef struct scannerCDT *scannerADT;

/*
 * Type: spaceOptionT
 * ------------------
 * This type lists the two ways of treating white space: it can
 * be returned as tokens (the default) or skipped.
 */

typedef enum { PreserveSpaces, IgnoreSpaces } spaceOptionT;

/*
 * Functions: NewScanner, FreeScanner
 * Usage: scanner = NewScanner();
 *        FreeScanner(scanner);
 * ----------------------------------
 * These functions create and free a scanner.
 */

scannerADT NewScanner(void);
void FreeScanner(scannerADT scanner);

/*
 * Function: SetScannerString
 * Usage: SetScannerString(scanner, str);
 * --------------------------------------
 * This function makes the scanner read its tokens from a copy
 * of str, starting at the beginning.
 */

void SetScannerString(scannerADT scanner, string str);

/*
 * Function: ReadToken
 * Usage: token = ReadToken(scanner);
 * ----------------------------------
 * This function returns the next token as a new string, or the
 * empty string if no tokens are left.
 */

string ReadToken(scannerADT scanner);

/*
 * Function: MoreTokensExist
 * Usage: if (MoreTokensExist(scanner)) . . .
 * ------------------------------------------
 * This function returns TRUE if ReadToken has another token to
 * return.
 */

bool MoreTokensExist(scannerADT scanner);

/*
 * Function: SaveToken
 * Usage: SaveToken(scanner, token);
 * ---------------------------------
 * This function gives a token back to the scanner, which will
 * return it at the next call to ReadToken.  Only one token can
 * be saved at a time.
 */

void SaveToken(scannerADT scanner, string token);

/*
 * Functions: SetScannerSpaceOption, GetScannerSpaceOption
 * Usage: SetScannerSpaceOption(scanner, option);
 *        option = GetScannerSpaceOption(scanner);
 * -------------------------------------------------------
 * These functions set and return the way the scanner treats
 * white space.
 */

void SetScannerSpaceOption(scannerADT scanner, spaceOptionT option);
spaceOptionT GetScannerSpaceOption(scannerADT scanner);

#endif
