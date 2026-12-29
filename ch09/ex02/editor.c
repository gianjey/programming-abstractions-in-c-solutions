/*
 * File: editor.c
 * --------------
 * Command-driven editor used to exercise an implementation of
 * the buffer.h interface.  It accepts the commands of Table 9-1
 * of the book (I, D, F, B, J, E) plus H (help) and Q (quit),
 * like the editor of Figure 9-2, but it was written for this
 * repository and is organized differently: the commands that
 * are a single call to the interface are looked up in a table.
 * It also stops at end of input, so that it can be driven by a
 * file or a pipe.
 */

#include <stdio.h>
#include <ctype.h>
#include "genlib.h"
#include "simpio.h"
#include "buffer.h"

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

/* Private function prototypes */

static bool ExecuteCommand(bufferADT buffer, string line);
static bufferFnT SimpleCommand(char letter);
static void InsertText(bufferADT buffer, string text);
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
 * Executes the command contained in line, which is selected by
 * its first character.  The commands that amount to one call to
 * the buffer.h interface are found in the table simpleCommands;
 * the others are recognized here.  The function returns FALSE
 * when the command asks to leave the editor and TRUE otherwise.
 */

static bool ExecuteCommand(bufferADT buffer, string line)
{
    bufferFnT fn;
    char letter;

    letter = toupper(line[0]);
    fn = SimpleCommand(letter);
    if (fn != NULL) {
        fn(buffer);
    } else if (letter == 'I') {
        InsertText(buffer, line + 1);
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
 * Function: HelpCommand
 * Usage: HelpCommand();
 * ---------------------
 * Lists the commands understood by the editor.
 */

static void HelpCommand(void)
{
    printf("Editor commands:\n");
    printf("  Itext  Insert text at the cursor\n");
    printf("  F      Move the cursor forward one character\n");
    printf("  B      Move the cursor backward one character\n");
    printf("  J      Jump to the beginning of the buffer\n");
    printf("  E      Jump to the end of the buffer\n");
    printf("  D      Delete the character after the cursor\n");
    printf("  H      Show this list\n");
    printf("  Q      Quit\n");
}
