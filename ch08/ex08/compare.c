/*
 * File: compare.c
 * ---------------
 * Chapter 8, programming exercise 8.
 *
 * This program compares two text files line by line and reports
 * the percentage of lines that "match", as a first approximation
 * to a tool that detects programs with the same structure.  Two
 * lines match if they consist of the same number of tokens and
 * each token of the first line matches the token in the same
 * position of the second, where two tokens match if
 *
 *   - they are the same string, or
 *   - both begin with a letter (so that renaming variables and
 *     functions makes no difference).
 *
 * Each line is divided into tokens by its own scannerADT: the
 * program uses two scanner instances at the same time, one per
 * file, which is exactly what the ADT design makes possible.
 * Whitespace is ignored.  If one file is longer than the other,
 * its extra lines have nothing to be compared with and count as
 * lines that do not match; the percentage is computed on the
 * number of lines of the longer file.
 *
 * The scanner is the one presented in the chapter (scanadt.h).
 * Sample data files: student1.dat and student2.dat (all lines
 * match) and student3.dat (differs from student1.dat in two lines).
 */

#include <stdio.h>
#include <ctype.h>
#include "genlib.h"
#include "simpio.h"
#include "strlib.h"
#include "scanadt.h"

/* Private function prototypes */

static FILE *OpenUserFile(string prompt);
static double PercentageOfMatchingLines(FILE *file1, FILE *file2,
                                        int *nMatchesPtr, int *nLinesPtr);
static bool LinesMatch(scannerADT scanner1, scannerADT scanner2);
static bool TokensMatch(string token1, string token2);

/* Main program */

int main(void)
{
    FILE *file1, *file2;
    double percentage;
    int nMatches, nLines;

    file1 = OpenUserFile("First file:  ");
    file2 = OpenUserFile("Second file: ");
    percentage = PercentageOfMatchingLines(file1, file2, &nMatches, &nLines);
    fclose(file1);
    fclose(file2);
    if (nLines == 0) {
        printf("Both files are empty.\n");
    } else {
        printf("%g percent of the lines match (%d of %d).\n",
               percentage, nMatches, nLines);
    }
    return (0);
}

/*
 * Function: OpenUserFile
 * Usage: file = OpenUserFile(prompt);
 * -----------------------------------
 * Asks the user for a file name until the file can be opened for
 * reading, and returns the open file.
 */

static FILE *OpenUserFile(string prompt)
{
    string filename;
    FILE *file;

    while (TRUE) {
        printf("%s", prompt);
        filename = GetLine();
        file = fopen(filename, "r");
        if (file != NULL) break;
        printf("Can't open the file %s. Try again.\n", filename);
        FreeBlock(filename);
    }
    FreeBlock(filename);
    return (file);
}

/*
 * Function: PercentageOfMatchingLines
 * Usage: p = PercentageOfMatchingLines(file1, file2, &nMatches, &nLines);
 * -----------------------------------------------------------------------
 * Reads the two files in parallel, one line from each at every
 * step, and returns the percentage of line pairs that match.  The
 * number of matching pairs and the total number of pairs (the
 * number of lines of the longer file) are stored in the variables
 * to which the last two arguments point.  When both files are
 * empty the result is 0.
 */

static double PercentageOfMatchingLines(FILE *file1, FILE *file2,
                                        int *nMatchesPtr, int *nLinesPtr)
{
    scannerADT scanner1, scanner2;
    string line1, line2;
    int nMatches, nLines;

    scanner1 = NewScanner();
    scanner2 = NewScanner();
    SetScannerSpaceOption(scanner1, IgnoreSpaces);
    SetScannerSpaceOption(scanner2, IgnoreSpaces);
    nMatches = nLines = 0;
    while (TRUE) {
        line1 = ReadLine(file1);
        line2 = ReadLine(file2);
        if (line1 == NULL && line2 == NULL) break;
        nLines++;
        if (line1 != NULL && line2 != NULL) {
            SetScannerString(scanner1, line1);
            SetScannerString(scanner2, line2);
            if (LinesMatch(scanner1, scanner2)) nMatches++;
        }
        if (line1 != NULL) FreeBlock(line1);
        if (line2 != NULL) FreeBlock(line2);
    }
    FreeScanner(scanner1);
    FreeScanner(scanner2);
    *nMatchesPtr = nMatches;
    *nLinesPtr = nLines;
    return ((nLines == 0) ? 0 : 100.0 * nMatches / nLines);
}

/*
 * Function: LinesMatch
 * Usage: if (LinesMatch(scanner1, scanner2)) . . .
 * ------------------------------------------------
 * Returns TRUE if the lines loaded in the two scanners match: the
 * tokens are read in pairs and must match all the way across, and
 * the two lines must run out of tokens at the same time.
 */

static bool LinesMatch(scannerADT scanner1, scannerADT scanner2)
{
    string token1, token2;
    bool match;

    match = TRUE;
    while (match && MoreTokensExist(scanner1) && MoreTokensExist(scanner2)) {
        token1 = ReadToken(scanner1);
        token2 = ReadToken(scanner2);
        match = TokensMatch(token1, token2);
        FreeBlock(token1);
        FreeBlock(token2);
    }
    return (match && !MoreTokensExist(scanner1)
                  && !MoreTokensExist(scanner2));
}

/*
 * Function: TokensMatch
 * Usage: if (TokensMatch(token1, token2)) . . .
 * ---------------------------------------------
 * Returns TRUE if the tokens are identical or both begin with a
 * letter.
 */

static bool TokensMatch(string token1, string token2)
{
    if (StringEqual(token1, token2)) return (TRUE);
    return (isalpha((unsigned char) token1[0])
            && isalpha((unsigned char) token2[0]));
}
