/*
 * File: editor.c
 * --------------
 * Chapter 9, exercise 7.  Command-driven editor with copy, cut
 * and paste.  It is the editor of exercise 6 with one more
 * command: X cuts the characters that follow the cursor, that
 * is, it saves them as C does and then deletes them.  X takes an
 * optional count in front (3X cuts three characters).
 *
 * The cut needs no new function in buffer.h: it is a call to
 * CopyFromBuffer followed by count calls to DeleteCharacter.
 * Near the end of the buffer CopyFromBuffer saves only the
 * characters that exist and the extra calls to DeleteCharacter
 * have no effect, so the text saved and the text deleted are
 * always the same.
 */

#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include "genlib.h"
#include "simpio.h"
#include "buffer.h"

/*
 * Constant: MaxCount
 * ------------------
 * Largest repetition count accepted.  Longer digit strings are
 * silently reduced to this value, which avoids integer overflow.
 */

#define MaxCount 1000000

/*
 * Type: bufferFnT
 * ---------------
 * Pointer to a function of the buffer.h interface that takes
 * the buffer as its only argument and returns nothing.
 */

typedef void (*bufferFnT)(bufferADT buffer);

/*
 * Table: simpleCommands
 * ---------------------
 * The commands that consist of a single call to such a function,
 * with the letter that selects each of them.
 */

static struct {
    char letter;
    bufferFnT fn;
} simpleCommands[] = {
    { 'F', MoveCursorForward },
    { 'B', MoveCursorBackward },
    { 'J', MoveCursorToStart },
    { 'E', MoveCursorToEnd },
    { 'D', DeleteCharacter },
    { 'P', PasteIntoBuffer },
};

#define NSimpleCommands (sizeof simpleCommands / sizeof simpleCommands[0])

/*
 * Constant: CountedLetters
 * ------------------------
 * The letters of the commands that accept a count.
 */

#define CountedLetters "FBDCX"

/* Private function prototypes */

static bool ExecuteCommand(bufferADT buffer, string line);
static bufferFnT SimpleCommand(char letter);
static bool AcceptsCount(char letter);
static void Repeat(bufferADT buffer, bufferFnT fn, int count);
static void InsertText(bufferADT buffer, string text);
static int ScanCount(string line, int *pos, bool *given);
static void RejectCommand(void);
static void HelpCommand(void);

/* Main program */

int main(void)
{
    bufferADT buffer;
    string line;
    bool running;

    buffer = NewBuffer();
    running = TRUE;
    while (running) {
        printf("*");
        line = GetLine();
        if (line == NULL) break;
        running = ExecuteCommand(buffer, line);
        FreeBlock(line);
        if (running) DisplayBuffer(buffer);
    }
    FreeBuffer(buffer);
    return (0);
}

/*
 * Function: ExecuteCommand
 * Usage: running = ExecuteCommand(buffer, line);
 * ----------------------------------------------
 * Executes the command contained in line, which consists of an
 * optional count followed by the command letter.  A count in
 * front of a command that does not take one is an error.  The
 * commands that amount to calls to one function of the buffer.h
 * interface are found in the table simpleCommands; the others
 * are recognized here.  The function returns FALSE when the
 * command asks to leave the editor and TRUE otherwise.
 */

static bool ExecuteCommand(bufferADT buffer, string line)
{
    bufferFnT fn;
    int pos, count;
    bool given;
    char letter;

    pos = 0;
    count = ScanCount(line, &pos, &given);
    letter = toupper(line[pos]);
    fn = SimpleCommand(letter);
    if (given && !AcceptsCount(letter)) {
        RejectCommand();
    } else if (fn != NULL) {
        Repeat(buffer, fn, count);
    } else if (letter == 'I') {
        InsertText(buffer, line + pos + 1);
    } else if (letter == 'C') {
        CopyFromBuffer(buffer, count);
    } else if (letter == 'X') {
        CopyFromBuffer(buffer, count);
        Repeat(buffer, DeleteCharacter, count);
    } else if (letter == 'H') {
        HelpCommand();
    } else if (letter == 'Q') {
        return (FALSE);
    } else {
        RejectCommand();
    }
    return (TRUE);
}

/*
 * Function: SimpleCommand
 * Usage: fn = SimpleCommand(letter);
 * ----------------------------------
 * Looks up the letter in the table simpleCommands and returns
 * the corresponding function, or NULL if the letter is not
 * there.
 */

static bufferFnT SimpleCommand(char letter)
{
    int i;

    for (i = 0; i < NSimpleCommands; i++) {
        if (simpleCommands[i].letter == letter) {
            return (simpleCommands[i].fn);
        }
    }
    return (NULL);
}

/*
 * Function: AcceptsCount
 * Usage: if (AcceptsCount(letter)) . . .
 * --------------------------------------
 * Returns TRUE if the command selected by letter may be preceded
 * by a count, that is if the letter is one of CountedLetters.
 */

static bool AcceptsCount(char letter)
{
    return (letter != '\0' && strchr(CountedLetters, letter) != NULL);
}

/*
 * Function: Repeat
 * Usage: Repeat(buffer, fn, count);
 * ---------------------------------
 * Calls fn(buffer) count times.
 */

static void Repeat(bufferADT buffer, bufferFnT fn, int count)
{
    while (count > 0) {
        fn(buffer);
        count--;
    }
}

/*
 * Function: InsertText
 * Usage: InsertText(buffer, text);
 * --------------------------------
 * Inserts the characters of text at the cursor, in order.
 */

static void InsertText(bufferADT buffer, string text)
{
    while (*text != '\0') {
        InsertCharacter(buffer, *text);
        text++;
    }
}

/*
 * Function: RejectCommand
 * Usage: RejectCommand();
 * -----------------------
 * Tells the user that the line just typed is not a command the
 * editor can execute.
 */

static void RejectCommand(void)
{
    printf("Invalid command\n");
}

/*
 * Function: ScanCount
 * Usage: count = ScanCount(line, &pos, &given);
 * ---------------------------------------------
 * Reads the digits that start at line[*pos] and returns their
 * value, advancing *pos to the first character after them.  If
 * there are no digits the function returns 1 and sets *given to
 * FALSE; otherwise *given is TRUE.
 */

static int ScanCount(string line, int *pos, bool *given)
{
    int count;

    *given = FALSE;
    count = 0;
    while (isdigit((unsigned char) line[*pos])) {
        *given = TRUE;
        count = count * 10 + (line[*pos] - '0');
        if (count > MaxCount) count = MaxCount;
        (*pos)++;
    }
    return ((*given) ? count : 1);
}

/*
 * Function: HelpCommand
 * Usage: HelpCommand();
 * ---------------------
 * Lists the commands understood by the editor.
 */

static void HelpCommand(void)
{
    printf("Editor commands (n is an optional repetition count):\n");
    printf("  Itext  Insert text at the cursor\n");
    printf("  nF     Move the cursor forward n characters\n");
    printf("  nB     Move the cursor backward n characters\n");
    printf("  nD     Delete the n characters after the cursor\n");
    printf("  J      Jump to the beginning of the buffer\n");
    printf("  E      Jump to the end of the buffer\n");
    printf("  nC     Copy the n characters after the cursor\n");
    printf("  nX     Cut the n characters after the cursor\n");
    printf("  P      Paste the copied or cut text at the cursor\n");
    printf("  H      Show this list\n");
    printf("  Q      Quit\n");
}
