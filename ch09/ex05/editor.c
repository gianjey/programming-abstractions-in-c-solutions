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
 * optional count followed by the command letter, which for F, B
 * and D may be preceded by W.  A count in front of a command
 * that does not take one is an error.  The
 * function returns FALSE when the command asks to leave the
 * editor.
 */

static bool ExecuteCommand(bufferADT buffer, string line)
{
    int i, pos, count;
    bool given, word;
    char cmd;

    pos = 0;
    count = ScanCount(line, &pos, &given);
    cmd = toupper(line[pos]);
    if (given && cmd != 'F' && cmd != 'B' && cmd != 'D' && cmd != 'W') {
        printf("Illegal command\n");
        return (TRUE);
    }
    word = FALSE;
    if (cmd == 'W') {
        word = TRUE;
        cmd = toupper(line[++pos]);
        if (cmd != 'F' && cmd != 'B' && cmd != 'D') {
            printf("Illegal command\n");
            return (TRUE);
        }
    }
    switch (cmd) {
      case 'I':
        for (i = pos + 1; line[i] != '\0'; i++) {
            InsertCharacter(buffer, line[i]);
        }
        break;
      case 'D':
        for (i = 0; i < count; i++) {
            if (word) {
                DeleteWord(buffer);
            } else {
                DeleteCharacter(buffer);
            }
        }
        break;
      case 'F':
        for (i = 0; i < count; i++) {
            if (word) {
                MoveCursorForwardWord(buffer);
            } else {
                MoveCursorForward(buffer);
            }
        }
        break;
      case 'B':
        for (i = 0; i < count; i++) {
            if (word) {
                MoveCursorBackwardWord(buffer);
            } else {
                MoveCursorBackward(buffer);
            }
        }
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
    printf("  nWF    Move forward to the end of the n-th next word\n");
    printf("  nWB    Move backward to the start of the n-th previous word\n");
    printf("  nWD    Delete through the end of the n-th next word\n");
    printf("  J      Jump to the beginning of the buffer\n");
    printf("  E      Jump to the end of the buffer\n");
    printf("  H      Show this list\n");
    printf("  Q      Quit\n");
}
