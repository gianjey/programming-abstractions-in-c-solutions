/*
 * File: editor.c
 * --------------
 * Chapter 9, exercise 4.  Command-driven editor in which the F,
 * B and D commands accept a repetition count, as in exercise 3,
 * and the count may be negative.  A negative count reverses the
 * direction of the command: -4F is the same as 4B, -4B is the
 * same as 4F, and -3D deletes the three characters before the
 * cursor.  A minus sign alone stands for -1.
 *
 * Deleting backward uses the predicate CursorAtStart, which is
 * the extension made to buffer.h for this exercise (see ex04.md
 * in this folder).
 *
 * The other commands are those of the editor in the book (I, J,
 * E, H, Q) and take no count.  The program also stops at end of
 * input, so that it can be driven by a file or a pipe.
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
    { 'J', MoveCursorToStart },
    { 'E', MoveCursorToEnd },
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
static void MoveCursor(bufferADT buffer, int count);
static void DeleteCharacters(bufferADT buffer, int count);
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
 * three commands that take a count pass it, with its sign, to
 * MoveCursor or DeleteCharacters; the commands that are a single
 * call to the buffer.h interface are found in the table
 * simpleCommands.  The function returns FALSE when the command
 * asks to leave the editor and TRUE otherwise.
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
    } else if (letter == 'F') {
        MoveCursor(buffer, count);
    } else if (letter == 'B') {
        MoveCursor(buffer, -count);
    } else if (letter == 'D') {
        DeleteCharacters(buffer, count);
    } else if (fn != NULL) {
        fn(buffer);
    } else if (letter == 'I') {
        InsertText(buffer, line + pos + 1);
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
 * Reads the numeric argument that starts at line[*pos], which
 * is an optional minus sign followed by zero or more digits, and
 * returns its value, advancing *pos to the first character after
 * it.  A sign without digits means -1.  If there is neither a
 * sign nor a digit the function returns 1 and sets *given to
 * FALSE; otherwise *given is TRUE.
 */

static int ScanCount(string line, int *pos, bool *given)
{
    int count;
    bool negative, digits;

    negative = digits = FALSE;
    if (line[*pos] == '-') {
        negative = TRUE;
        (*pos)++;
    }
    count = 0;
    while (isdigit((unsigned char) line[*pos])) {
        digits = TRUE;
        count = count * 10 + (line[*pos] - '0');
        if (count > MaxCount) count = MaxCount;
        (*pos)++;
    }
    *given = negative || digits;
    if (!digits) count = 1;
    return ((negative) ? -count : count);
}

/*
 * Function: MoveCursor
 * Usage: MoveCursor(buffer, count);
 * ---------------------------------
 * Moves the cursor count characters forward if count is
 * positive and -count characters backward if it is negative.
 */

static void MoveCursor(bufferADT buffer, int count)
{
    int i;

    if (count >= 0) {
        for (i = 0; i < count; i++) MoveCursorForward(buffer);
    } else {
        for (i = 0; i < -count; i++) MoveCursorBackward(buffer);
    }
}

/*
 * Function: DeleteCharacters
 * Usage: DeleteCharacters(buffer, count);
 * ---------------------------------------
 * Deletes count characters after the cursor if count is
 * positive and -count characters before it if count is negative.
 * A character before the cursor is deleted by backing up over it
 * and deleting forward.  The loop must stop when the cursor
 * reaches the beginning of the buffer: there MoveCursorBackward
 * has no effect and the DeleteCharacter that follows would
 * remove a character that lies after the cursor.
 */

static void DeleteCharacters(bufferADT buffer, int count)
{
    int i;

    if (count >= 0) {
        for (i = 0; i < count; i++) DeleteCharacter(buffer);
    } else {
        for (i = 0; i < -count && !CursorAtStart(buffer); i++) {
            MoveCursorBackward(buffer);
            DeleteCharacter(buffer);
        }
    }
}

/*
 * Function: HelpCommand
 * Usage: HelpCommand();
 * ---------------------
 * Lists the commands understood by the editor.
 */

static void HelpCommand(void)
{
    printf("Editor commands (n is an optional count; a negative\n");
    printf("count reverses the direction of the command):\n");
    printf("  Itext  Insert text at the cursor\n");
    printf("  nF     Move the cursor forward n characters\n");
    printf("  nB     Move the cursor backward n characters\n");
    printf("  nD     Delete the n characters after the cursor\n");
    printf("  J      Jump to the beginning of the buffer\n");
    printf("  E      Jump to the end of the buffer\n");
    printf("  H      Show this list\n");
    printf("  Q      Quit\n");
}
