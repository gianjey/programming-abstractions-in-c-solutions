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
static void MoveCursor(bufferADT buffer, int count);
static void DeleteCharacters(bufferADT buffer, int count);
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
      case 'D': DeleteCharacters(buffer, count); break;
      case 'F': MoveCursor(buffer, count); break;
      case 'B': MoveCursor(buffer, -count); break;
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
