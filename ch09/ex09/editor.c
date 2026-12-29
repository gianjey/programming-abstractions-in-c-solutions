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

/* Private function prototypes */

static bool ExecuteCommand(bufferADT buffer, string line);
static int ScanCount(string line, int *pos, bool *given);
static void ReplaceCommand(bufferADT buffer, string args);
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
      case 'S':
        if (!SearchBuffer(buffer, line + pos + 1)) {
            printf("Search failed.\n");
        }
        break;
      case 'R': ReplaceCommand(buffer, line + pos + 1); break;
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
 * Function: ReplaceCommand
 * Usage: ReplaceCommand(buffer, args);
 * ------------------------------------
 * Executes the R command.  args is the text that follows the
 * command letter and has the form old/new.
 */

static void ReplaceCommand(bufferADT buffer, string args)
{
    string old, new;
    int i, slash, n;

    slash = FindChar('/', args, 0);
    if (slash == -1) {
        printf("Illegal command\n");
        return;
    }
    old = SubString(args, 0, slash - 1);
    new = args + slash + 1;
    if (SearchBuffer(buffer, old)) {
        n = StringLength(old);
        for (i = 0; i < n; i++) MoveCursorBackward(buffer);
        for (i = 0; i < n; i++) DeleteCharacter(buffer);
        for (i = 0; new[i] != '\0'; i++) {
            InsertCharacter(buffer, new[i]);
        }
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
