/*
 * File: scanadt.c
 * ---------------
 * This file implements the scanadt.h interface.
 */

#include <stdio.h>
#include <ctype.h>
#include "genlib.h"
#include "strlib.h"
#include "scanadt.h"

/*
 * Type: scannerCDT
 * ----------------
 * The scanner keeps the string, its length, the index of the
 * next character to read (cp) and the token pushed back by
 * SaveToken (NULL when there is none).
 */

struct scannerCDT {
    string str;
    int len;
    int cp;
    string savedToken;
    spaceOptionT spaceOption;
};

/* Private function prototypes */

static void SkipSpaces(scannerADT scanner);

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
    string token;
    int start;

    if (scanner->str == NULL) {
        Error("SetScannerString has not been called");
    }
    if (scanner->savedToken != NULL) {
        token = scanner->savedToken;
        scanner->savedToken = NULL;
        return (token);
    }
    if (scanner->spaceOption == IgnoreSpaces) SkipSpaces(scanner);
    start = scanner->cp;
    if (start >= scanner->len) return (CopyString(""));
    if (isalnum((unsigned char) scanner->str[scanner->cp])) {
        while (scanner->cp < scanner->len
               && isalnum((unsigned char) scanner->str[scanner->cp])) {
            scanner->cp++;
        }
    } else {
        scanner->cp++;
    }
    return (SubString(scanner->str, start, scanner->cp - 1));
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

string RestOfScannerString(scannerADT scanner)
{
    if (scanner->str == NULL) {
        Error("SetScannerString has not been called");
    }
    return (SubString(scanner->str, scanner->cp, scanner->len - 1));
}

/* Private functions */

/*
 * Function: SkipSpaces
 * Usage: SkipSpaces(scanner);
 * ---------------------------
 * This function advances the scanner past any white space.
 */

static void SkipSpaces(scannerADT scanner)
{
    while (scanner->cp < scanner->len
           && isspace((unsigned char) scanner->str[scanner->cp])) {
        scanner->cp++;
    }
}
