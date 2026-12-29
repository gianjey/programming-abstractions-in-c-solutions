/*
 * File: editor.c
 * --------------
 * Chapter 9, exercise 5.  Command-driven editor with word
 * commands.  The letter W in front of F, B or D makes the
 * command work on words instead of characters: WF moves to the
 * end of the next word, WB moves to the beginning of the
 * preceding word and WD deletes through the end of the next
 * word.  The repetition counts of exercise 3 are kept and also
 * apply to the word commands (2WF moves forward two words).
 */

#include <stdio.h>
#include <ctype.h>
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
 * Type: commandT
 * --------------
 * Description of a command that amounts to calling one function
 * of the interface: its letter, the function it calls and the
 * function it calls when the letter is preceded by W.  The
 * commands with a word form are also the ones that take a
 * repetition count; the others have NULL in wordFn.
 */

typedef struct {
    char letter;
    bufferFnT charFn;
    bufferFnT wordFn;
} commandT;

static commandT simpleCommands[] = {
    { 'F', MoveCursorForward, MoveCursorForwardWord },
    { 'B', MoveCursorBackward, MoveCursorBackwardWord },
    { 'D', DeleteCharacter, DeleteWord },
    { 'J', MoveCursorToStart, NULL },
    { 'E', MoveCursorToEnd, NULL },
};

#define NSimpleCommands (sizeof simpleCommands / sizeof simpleCommands[0])

/* Private function prototypes */

static bool ExecuteCommand(bufferADT buffer, string line);
static commandT *SimpleCommand(char letter);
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
 * optional count followed by the command letter, which for F, B
 * and D may be preceded by W.  A count or a W in front of a
 * command that does not take one is an error.  The commands
 * that amount to calls to one function of the buffer.h interface
 * are described by the table simpleCommands; the others are
 * recognized here.  The function returns FALSE when the command
 * asks to leave the editor and TRUE otherwise.
 */

static bool ExecuteCommand(bufferADT buffer, string line)
{
    commandT *cmd;
    int pos, count;
    bool given, wordForm;
    char letter;

    pos = 0;
    count = ScanCount(line, &pos, &given);
    letter = toupper(line[pos]);
    wordForm = (letter == 'W');
    if (wordForm) {
        pos++;
        letter = toupper(line[pos]);
    }
    cmd = SimpleCommand(letter);
    if ((given || wordForm) && (cmd == NULL || cmd->wordFn == NULL)) {
        RejectCommand();
    } else if (cmd != NULL) {
        Repeat(buffer, (wordForm) ? cmd->wordFn : cmd->charFn, count);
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
 * Usage: cmd = SimpleCommand(letter);
 * -----------------------------------
 * Looks up the letter in the table simpleCommands and returns
 * a pointer to its entry, or NULL if the letter is not there.
 */

static commandT *SimpleCommand(char letter)
{
    int i;

    for (i = 0; i < NSimpleCommands; i++) {
        if (simpleCommands[i].letter == letter) {
            return (&simpleCommands[i]);
        }
    }
    return (NULL);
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
    printf("  nWF    Move forward to the end of the n-th next word\n");
    printf("  nWB    Move backward to the start of the n-th previous word\n");
    printf("  nWD    Delete through the end of the n-th next word\n");
    printf("  J      Jump to the beginning of the buffer\n");
    printf("  E      Jump to the end of the buffer\n");
    printf("  H      Show this list\n");
    printf("  Q      Quit\n");
}
