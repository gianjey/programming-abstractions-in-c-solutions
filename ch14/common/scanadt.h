/*
 * File: scanadt.h
 * ---------------
 * Token scanner used by the programs of chapter 14.  The interface
 * follows the scanner abstraction of the book (chapter 8); the
 * implementation in scanadt.c was written for this repository.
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
 * Abstract type of a scanner.
 */

typedef struct scannerCDT *scannerADT;

/*
 * Type: spaceOptionT
 * ------------------
 * PreserveSpaces returns white-space characters as tokens;
 * IgnoreSpaces skips them.  The default is PreserveSpaces.
 */

typedef enum { PreserveSpaces, IgnoreSpaces } spaceOptionT;

/*
 * Functions: NewScanner, FreeScanner
 * Usage: scanner = NewScanner();
 *        FreeScanner(scanner);
 * ----------------------------------
 * These functions allocate and free a scanner.
 */

scannerADT NewScanner(void);
void FreeScanner(scannerADT scanner);

/*
 * Function: SetScannerString
 * Usage: SetScannerString(scanner, str);
 * --------------------------------------
 * This function makes the scanner read its tokens from str,
 * starting at the beginning.
 */

void SetScannerString(scannerADT scanner, string str);

/*
 * Function: ReadToken
 * Usage: token = ReadToken(scanner);
 * ----------------------------------
 * This function returns the next token.  When no tokens are
 * left, it returns the empty string.
 */

string ReadToken(scannerADT scanner);

/*
 * Function: MoreTokensExist
 * Usage: if (MoreTokensExist(scanner)) . . .
 * ------------------------------------------
 * This function returns TRUE as long as ReadToken has
 * something left to return.
 */

bool MoreTokensExist(scannerADT scanner);

/*
 * Function: SaveToken
 * Usage: SaveToken(scanner, token);
 * ---------------------------------
 * This function pushes token back, so that the next call to
 * ReadToken returns it again.  Only one token can be saved.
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

/*
 * Function: RestOfScannerString
 * Usage: str = RestOfScannerString(scanner);
 * ------------------------------------------
 * This function, which is not in the book's interface, returns
 * the part of the scanner string that has not been read yet
 * (ignoring any saved token).  The BASIC interpreter of exercise
 * 16 needs it for the text of REM statements.
 */

string RestOfScannerString(scannerADT scanner);

#endif
