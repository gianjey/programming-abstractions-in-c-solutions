/*
 * File: editor.c
 * --------------
 * Chapter 9, exercise 3.  Command-driven editor in which the F,
 * B and D commands accept a repetition count written as a string
 * of digits before the command letter: 17F moves the cursor
 * forward 17 characters, 3D deletes the next three characters.
 * Without a count the commands act once, as before.
 *
 * The other commands are those of the editor in the book (I, J,
 * E, H, Q) and take no count.  The program also stops at end of
 * input, so that it can be driven by a file or a pipe.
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

/* Private function prototypes */

static bool ExecuteCommand(bufferADT buffer, string line);
static int ScanCount(string line, int *pos, bool *given);
static void HelpCommand(void);

/* Main program */

int main(void)
{
    bufferADT buffer;
    string line;

    buffer = NewBuffer();
    while (TRUE) {
        printf("*");
        line = GetLine();
        if (line == NULL || !ExecuteCommand(buffer, line)) break;
        FreeBlock(line);
        DisplayBuffer(buffer);
    }
    FreeBuffer(buffer);
    return (0);
}

/*
 * Function: ExecuteCommand
 * Usage: if (!ExecuteCommand(buffer, line)) break;
 * ------------------------------------------------
 * Executes the command contained in line, which consists of an
 * optional count followed by the command letter.  A count in
 * front of a command that does not take one is an error.  The
 * function returns FALSE when the command asks to leave the
 * editor.
 */

static bool ExecuteCommand(bufferADT buffer, string line)
{
    int i, pos, count;
    bool given;
    char cmd;

    pos = 0;
    count = ScanCount(line, &pos, &given);
    cmd = toupper(line[pos]);
    if (given && cmd != 'F' && cmd != 'B' && cmd != 'D') {
        printf("Illegal command\n");
        return (TRUE);
    }
    switch (cmd) {
      case 'I':
        for (i = pos + 1; line[i] != '\0'; i++) {
            InsertCharacter(buffer, line[i]);
        }
        break;
      case 'D':
        for (i = 0; i < count; i++) DeleteCharacter(buffer);
        break;
      case 'F':
        for (i = 0; i < count; i++) MoveCursorForward(buffer);
        break;
      case 'B':
        for (i = 0; i < count; i++) MoveCursorBackward(buffer);
        break;
      case 'J': MoveCursorToStart(buffer); break;
      case 'E': MoveCursorToEnd(buffer); break;
      case 'H': HelpCommand(); break;
      case 'Q': return (FALSE);
      default:  printf("Illegal command\n"); break;
    }
    return (TRUE);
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
    printf("  H      Show this list\n");
    printf("  Q      Quit\n");
}
