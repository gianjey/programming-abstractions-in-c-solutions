/*
 * File: brackets.c
 * ----------------
 * Chapter 8, programming exercise 4.
 *
 * This program reads lines from the user and reports whether the
 * bracketing operators in each line -- parentheses, square
 * brackets and curly braces -- are properly matched.  It uses a
 * stack of characters (stack.h with stackElementT defined as
 * char): every opening operator is pushed, and every closing
 * operator must correspond to the operator popped from the top of
 * the stack.  The line is balanced if no mismatch occurs and the
 * stack is empty at the end.  A blank line ends the program.
 */

#include <stdio.h>
#include "genlib.h"
#include "simpio.h"
#include "strlib.h"
#include "stack.h"

/* Private function prototypes */

static bool IsBalanced(string str);
static bool IsOpenBracket(char ch);
static bool IsCloseBracket(char ch);
static char MatchingOpenBracket(char ch);

/* Main program */

int main(void)
{
    string line;

    printf("This program checks bracketing operators.\n");
    printf("Enter a blank line to stop.\n");
    while (TRUE) {
        printf("> ");
        line = GetLine();
        if (StringLength(line) == 0) break;
        if (IsBalanced(line)) {
            printf("The bracketing operators are properly matched.\n");
        } else {
            printf("The bracketing operators are NOT properly matched.\n");
        }
        FreeBlock(line);
    }
    return (0);
}

/*
 * Function: IsBalanced
 * Usage: if (IsBalanced(str)) . . .
 * ---------------------------------
 * Returns TRUE if the parentheses, brackets and braces in str are
 * correctly nested.  Characters that are not bracketing operators
 * are ignored.  The three ways in which a string can fail are
 * detected as follows:
 *
 *   - a closing operator arrives when the stack is empty (it comes
 *     before its opening operator);
 *   - a closing operator does not correspond to the most recent
 *     unmatched opening operator (improper nesting);
 *   - opening operators are left on the stack at the end of the
 *     string (a closing operator is missing).
 */

static bool IsBalanced(string str)
{
    stackADT stack;
    bool ok;
    int i;
    char ch;

    stack = NewStack();
    ok = TRUE;
    for (i = 0; ok && str[i] != '\0'; i++) {
        ch = str[i];
        if (IsOpenBracket(ch)) {
            Push(stack, ch);
        } else if (IsCloseBracket(ch)) {
            ok = !StackIsEmpty(stack)
                 && Pop(stack) == MatchingOpenBracket(ch);
        }
    }
    if (!StackIsEmpty(stack)) ok = FALSE;
    FreeStack(stack);
    return (ok);
}

/*
 * Functions: IsOpenBracket, IsCloseBracket
 * Usage: if (IsOpenBracket(ch)) . . .
 *        if (IsCloseBracket(ch)) . . .
 * ----------------------------------------
 * Classify a character as an opening or a closing bracketing
 * operator.
 */

static bool IsOpenBracket(char ch)
{
    return (ch == '(' || ch == '[' || ch == '{');
}

static bool IsCloseBracket(char ch)
{
    return (ch == ')' || ch == ']' || ch == '}');
}

/*
 * Function: MatchingOpenBracket
 * Usage: open = MatchingOpenBracket(ch);
 * --------------------------------------
 * Returns the opening operator that corresponds to the closing
 * operator ch.
 */

static char MatchingOpenBracket(char ch)
{
    switch (ch) {
      case ')': return ('(');
      case ']': return ('[');
      case '}': return ('{');
      default:  Error("MatchingOpenBracket: %c is not a closing operator", ch);
    }
    return ('\0');
}
