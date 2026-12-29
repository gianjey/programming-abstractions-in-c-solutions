/*
 * File: editor.c
 * --------------
 * Command-driven editor used to exercise an implementation of
 * the buffer.h interface.  It accepts the commands of Table 9-1
 * of the book (I, D, F, B, J, E) plus H (help) and Q (quit).
 * The program has the same structure as the editor of Figure 9-2
 * but is written independently.  It also stops at end of input,
 * so that it can be driven by a file or a pipe.
 */

#include <stdio.h>
#include <ctype.h>
#include "genlib.h"
#include "simpio.h"
#include "buffer.h"

/* Private function prototypes */

static bool ExecuteCommand(bufferADT buffer, string line);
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
 * Executes the command contained in line.  The function returns
 * FALSE when the command asks to leave the editor.
 */

static bool ExecuteCommand(bufferADT buffer, string line)
{
    int i;

    switch (toupper(line[0])) {
      case 'I':
        for (i = 1; line[i] != '\0'; i++) {
            InsertCharacter(buffer, line[i]);
        }
        break;
      case 'D': DeleteCharacter(buffer); break;
      case 'F': MoveCursorForward(buffer); break;
      case 'B': MoveCursorBackward(buffer); break;
      case 'J': MoveCursorToStart(buffer); break;
      case 'E': MoveCursorToEnd(buffer); break;
      case 'H': HelpCommand(); break;
      case 'Q': return (FALSE);
      default:  printf("Illegal command\n"); break;
    }
    return (TRUE);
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
