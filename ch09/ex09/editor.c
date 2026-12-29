/*
 * File: editor.c
 * --------------
 * Chapter 9, exercise 9.  Command-driven editor with search and
 * replace.  It is the editor of exercise 8 with one more
 * command: Rold/new replaces the next occurrence of old after
 * the cursor with new and leaves the cursor after the new text.
 * If old does not occur, the command prints "Search failed." and
 * changes nothing.  The first slash of the line separates the
 * two strings, so old cannot contain a slash; new may be empty.
 *
 * The command uses only functions already in buffer.h after
 * exercise 8: SearchBuffer puts the cursor after the old text,
 * the cursor is moved back over it, the old characters are
 * deleted and the new ones inserted.
 */

#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include "genlib.h"
#include "simpio.h"
#include "strlib.h"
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
};

#define NSimpleCommands (sizeof simpleCommands / sizeof simpleCommands[0])

/*
 * Constant: CountedLetters
 * ------------------------
 * The letters of the commands that accept a count.
 */

#define CountedLetters "FBD"

/* Private function prototypes */

static bool ExecuteCommand(bufferADT buffer, string line);
static bufferFnT SimpleCommand(char letter);
static bool AcceptsCount(char letter);
static void Repeat(bufferADT buffer, bufferFnT fn, int count);
static void InsertText(bufferADT buffer, string text);
static int ScanCount(string line, int *pos, bool *given);
static void ReplaceCommand(bufferADT buffer, string args);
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
    } else if (letter == 'S') {
        if (!SearchBuffer(buffer, line + pos + 1)) {
            printf("Search failed.\n");
        }
    } else if (letter == 'R') {
        ReplaceCommand(buffer, line + pos + 1);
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
 * Function: ReplaceCommand
 * Usage: ReplaceCommand(buffer, args);
 * ------------------------------------
 * Executes the R command.  args is the text that follows the
 * command letter and has the form old/new.
 */

static void ReplaceCommand(bufferADT buffer, string args)
{
    string old, new;
    int slash, n;

    slash = FindChar('/', args, 0);
    if (slash == -1) {
        RejectCommand();
        return;
    }
    old = SubString(args, 0, slash - 1);
    new = args + slash + 1;
    if (SearchBuffer(buffer, old)) {
        n = StringLength(old);
        Repeat(buffer, MoveCursorBackward, n);
        Repeat(buffer, DeleteCharacter, n);
        InsertText(buffer, new);
    } else {
        printf("Search failed.\n");
    }
    FreeBlock(old);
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
    printf("  Stext  Search for text after the cursor\n");
    printf("  Ra/b   Replace the next occurrence of a with b\n");
    printf("  H      Show this list\n");
    printf("  Q      Quit\n");
}
