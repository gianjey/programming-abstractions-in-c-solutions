/*
 * File: ex10.c
 * ------------
 * Chapter 3, programming exercise 10.
 * This program plays madlibs.  It reads a story from a text file
 * in which some words are replaced by placeholders written
 * between angle brackets, asks the user for a string to put in
 * place of each one, and then displays the completed story.
 * Because every answer must be collected before any text is
 * shown, the completed story is first written to a temporary
 * file, which is then copied to the screen and deleted.
 */

#include <stdio.h>
#include "genlib.h"
#include "simpio.h"

/*
 * Constants
 * ---------
 * TempFileName   -- Name of the temporary file
 * MaxPlaceholder -- Maximum length of a placeholder name
 */

#define TempFileName "madlibs.tmp"
#define MaxPlaceholder 200

/* Private function prototypes */

static void FillInStory(FILE *infile, FILE *outfile);
static void ReadPlaceholder(FILE *infile, char buffer[], int bufSize);
static void CopyFile(FILE *infile, FILE *outfile);

/* Main program */

int main(void)
{
    string filename;
    FILE *infile, *tempfile;

    printf("Input file: ");
    filename = GetLine();
    if (filename == NULL) Error("No file name given");
    infile = fopen(filename, "r");
    if (infile == NULL) Error("Can't open %s", filename);
    tempfile = fopen(TempFileName, "w");
    if (tempfile == NULL) Error("Can't create the temporary file");
    FillInStory(infile, tempfile);
    fclose(infile);
    fclose(tempfile);
    tempfile = fopen(TempFileName, "r");
    if (tempfile == NULL) Error("Can't reopen the temporary file");
    printf("\n");
    CopyFile(tempfile, stdout);
    fclose(tempfile);
    remove(TempFileName);
    return 0;
}

/*
 * Function: FillInStory
 * Usage: FillInStory(infile, outfile);
 * ------------------------------------
 * Copies infile to outfile.  Whenever a placeholder is found, its
 * name is used as a prompt and the line typed by the user is
 * written to outfile in its place.
 */

static void FillInStory(FILE *infile, FILE *outfile)
{
    char placeholder[MaxPlaceholder + 1];
    string answer;
    int ch;

    while ((ch = getc(infile)) != EOF) {
        if (ch == '<') {
            ReadPlaceholder(infile, placeholder, MaxPlaceholder + 1);
            printf("  %s: ", placeholder);
            answer = GetLine();
            if (answer == NULL) Error("Unexpected end of input");
            fputs(answer, outfile);
            FreeBlock(answer);
        } else {
            putc(ch, outfile);
        }
    }
}

/*
 * Function: ReadPlaceholder
 * Usage: ReadPlaceholder(infile, buffer, bufSize);
 * ------------------------------------------------
 * Reads the name of a placeholder, whose opening bracket has
 * already been read, and stores it in buffer.  The closing
 * bracket is consumed.  It is an error if the placeholder is not
 * closed on the same line or does not fit in the buffer.
 */

static void ReadPlaceholder(FILE *infile, char buffer[], int bufSize)
{
    int ch, n;

    n = 0;
    while ((ch = getc(infile)) != '>') {
        if (ch == EOF || ch == '\n') Error("Missing > in the story file");
        if (n == bufSize - 1) Error("Placeholder too long");
        buffer[n++] = ch;
    }
    buffer[n] = '\0';
}

/*
 * Function: CopyFile
 * Usage: CopyFile(infile, outfile);
 * ---------------------------------
 * Copies the rest of infile to outfile, character by character.
 */

static void CopyFile(FILE *infile, FILE *outfile)
{
    int ch;

    while ((ch = getc(infile)) != EOF) {
        putc(ch, outfile);
    }
}
