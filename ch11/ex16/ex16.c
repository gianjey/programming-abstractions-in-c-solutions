/*
 * File: ex16.c
 * -----------
 * Chapter 11, exercise 16.  This program is a client of the
 * cmdscan.h interface designed for the exercise: a calculator that
 * works on a stack of integers and is driven by typed commands.
 *
 *     push n ...   Push one or more integers on the stack
 *     add          Replace the top two values with their sum
 *     sub          Replace the top two values with their difference
 *     mul          Replace the top two values with their product
 *     +  -  *      Short forms of add, sub and mul
 *     pop          Remove the top value
 *     show         Display the stack, top value first
 *     clear        Empty the stack
 *     do a ; b     Execute several commands written on one line
 *     help  ?      Display the list of commands
 *     quit         Exit from the program
 *
 * The program has no global variables: the stack reaches the
 * command functions through the client data pointer of the command
 * scanner.  A line that begins with a number is not a command; the
 * program handles it through the undefined-command hook and treats
 * it as a push.
 */

#include <stdio.h>
#include <ctype.h>
#include "genlib.h"
#include "strlib.h"
#include "cmdscan.h"

/*
 * Constant: MaxStack
 * ------------------
 * The largest number of values the calculator can hold.
 */

#define MaxStack 100

/*
 * Type: calcT
 * -----------
 * The state of the calculator: a stack of count integers.
 */

typedef struct {
    int values[MaxStack];
    int count;
} calcT;

/* Private function prototypes */

static void PushCmd(cmdScannerADT cs);
static void AddCmd(cmdScannerADT cs);
static void SubCmd(cmdScannerADT cs);
static void MulCmd(cmdScannerADT cs);
static void PopCmd(cmdScannerADT cs);
static void ShowCmd(cmdScannerADT cs);
static void ClearCmd(cmdScannerADT cs);
static void DoCmd(cmdScannerADT cs);
static void ByeCmd(cmdScannerADT cs);
static void NumberOrUndefined(cmdScannerADT cs);
static void ApplyOperator(cmdScannerADT cs, char op);
static void PushValue(calcT *calc, int value);
static bool IsNumber(string token);
static bool NoArguments(cmdScannerADT cs);

/* Main program */

int main(void)
{
    cmdScannerADT cs;
    calcT calc;

    calc.count = 0;
    cs = NewCommandScanner();
    SetCommandData(cs, &calc);
    DefineCommand(cs, "push", PushCmd, "push n ...  Push integers");
    DefineCommand(cs, "add", AddCmd, "add, +      Add the top two values");
    DefineCommand(cs, "sub", SubCmd, "sub, -      Subtract the top value"
                                     " from the one below it");
    DefineCommand(cs, "mul", MulCmd, "mul, *      Multiply the top two values");
    DefineCommand(cs, "+", AddCmd, NULL);
    DefineCommand(cs, "-", SubCmd, NULL);
    DefineCommand(cs, "*", MulCmd, NULL);
    DefineCommand(cs, "pop", PopCmd, "pop         Remove the top value");
    DefineCommand(cs, "show", ShowCmd, "show        Display the stack");
    DefineCommand(cs, "clear", ClearCmd, "clear       Empty the stack");
    DefineCommand(cs, "do", DoCmd, "do a ; b    Execute several commands");
    DefineCommand(cs, "help", HelpCommand, "help, ?     Display this list");
    DefineCommand(cs, "?", HelpCommand, NULL);
    DefineCommand(cs, "quit", ByeCmd, "quit        Exit from the program");
    SetUndefinedCommandFn(cs, NumberOrUndefined);
    printf("Stack calculator.  Type help for a list of commands.\n");
    CommandLoop(cs, "calc> ");
    FreeCommandScanner(cs);
    return (0);
}

/* Command functions */

/*
 * Function: PushCmd
 * -----------------
 * Implements "push n ...": pushes each argument on the stack.  A
 * minus sign in front of a number makes it negative.
 */

static void PushCmd(cmdScannerADT cs)
{
    calcT *calc = GetCommandData(cs);
    string token;
    int sign;

    if (!MoreCommandTokensExist(cs)) {
        printf("Usage: push n ...\n");
        return;
    }
    while (MoreCommandTokensExist(cs)) {
        token = ReadCommandToken(cs);
        sign = 1;
        if (StringEqual(token, "-")) {
            sign = -1;
            token = ReadCommandToken(cs);
        }
        if (!IsNumber(token)) {
            printf("%s: \"%s\" is not an integer\n", GetCommandName(cs), token);
            return;
        }
        PushValue(calc, sign * StringToInteger(token));
    }
}

/*
 * Functions: AddCmd, SubCmd, MulCmd
 * ---------------------------------
 * Implement the three arithmetic commands.
 */

static void AddCmd(cmdScannerADT cs)
{
    ApplyOperator(cs, '+');
}

static void SubCmd(cmdScannerADT cs)
{
    ApplyOperator(cs, '-');
}

static void MulCmd(cmdScannerADT cs)
{
    ApplyOperator(cs, '*');
}

/*
 * Function: PopCmd
 * ----------------
 * Implements "pop".
 */

static void PopCmd(cmdScannerADT cs)
{
    calcT *calc = GetCommandData(cs);

    if (!NoArguments(cs)) return;
    if (calc->count == 0) {
        printf("The stack is empty\n");
    } else {
        printf("%d\n", calc->values[--calc->count]);
    }
}

/*
 * Function: ShowCmd
 * -----------------
 * Implements "show".
 */

static void ShowCmd(cmdScannerADT cs)
{
    calcT *calc = GetCommandData(cs);
    int i;

    if (!NoArguments(cs)) return;
    if (calc->count == 0) printf("The stack is empty\n");
    for (i = calc->count - 1; i >= 0; i--) {
        printf("%d\n", calc->values[i]);
    }
}

/*
 * Function: ClearCmd
 * ------------------
 * Implements "clear".
 */

static void ClearCmd(cmdScannerADT cs)
{
    calcT *calc = GetCommandData(cs);

    if (!NoArguments(cs)) return;
    calc->count = 0;
}

/*
 * Function: DoCmd
 * ---------------
 * Implements "do a ; b ; ...".  The function rebuilds the text of
 * each command from its tokens and passes it to ExecuteCommand; it
 * stops at the first one that is neither a command nor a line of
 * numbers (which ExecuteCommand reports as undefined even though
 * NumberOrUndefined takes care of it).
 */

static void DoCmd(cmdScannerADT cs)
{
    string token, command, first;
    bool ok;

    ok = TRUE;
    while (ok && MoreCommandTokensExist(cs)) {
        command = first = "";
        while (MoreCommandTokensExist(cs)) {
            token = ReadCommandToken(cs);
            if (StringEqual(token, ";")) break;
            if (StringEqual(command, "")) first = token;
            command = Concat(command, Concat(token, " "));
        }
        ok = ExecuteCommand(cs, command) || IsNumber(first);
    }
    if (!ok) printf("%s: stopped\n", GetCommandName(cs));
}

/*
 * Function: ByeCmd
 * ----------------
 * Implements "quit": says goodbye and then asks the package to
 * leave the command loop.
 */

static void ByeCmd(cmdScannerADT cs)
{
    calcT *calc = GetCommandData(cs);

    printf("Bye (%d value(s) left on the stack)\n", calc->count);
    QuitCommand(cs);
}

/*
 * Function: NumberOrUndefined
 * ---------------------------
 * Called by the package for a line whose first token is not a
 * command.  If the token is a number, the line is executed as if
 * it began with "push"; otherwise the function reports the error.
 */

static void NumberOrUndefined(cmdScannerADT cs)
{
    if (IsNumber(GetCommandName(cs))) {
        ExecuteCommand(cs, Concat("push ", GetCommandLine(cs)));
    } else {
        printf("\"%s\" is not a command; type help for a list\n",
               GetCommandName(cs));
    }
}

/* Utility functions */

/*
 * Function: ApplyOperator
 * Usage: ApplyOperator(cs, op);
 * -----------------------------
 * Replaces the top two values of the stack with the result of
 * applying op to them and displays the result.
 */

static void ApplyOperator(cmdScannerADT cs, char op)
{
    calcT *calc = GetCommandData(cs);
    int lhs, rhs, result;

    if (!NoArguments(cs)) return;
    if (calc->count < 2) {
        printf("%s: the stack holds fewer than two values\n",
               GetCommandName(cs));
        return;
    }
    rhs = calc->values[--calc->count];
    lhs = calc->values[--calc->count];
    switch (op) {
      case '+': result = lhs + rhs; break;
      case '-': result = lhs - rhs; break;
      default:  result = lhs * rhs; break;
    }
    PushValue(calc, result);
    printf("%d\n", result);
}

/*
 * Function: PushValue
 * Usage: PushValue(calc, value);
 * ------------------------------
 * Pushes value on the stack, or reports that the stack is full.
 */

static void PushValue(calcT *calc, int value)
{
    if (calc->count == MaxStack) {
        printf("The stack is full\n");
    } else {
        calc->values[calc->count++] = value;
    }
}

/*
 * Function: IsNumber
 * Usage: if (IsNumber(token)) . . .
 * ---------------------------------
 * Returns TRUE if token consists of one to nine digits, which is
 * small enough to fit in an int.
 */

static bool IsNumber(string token)
{
    int i;

    for (i = 0; token[i] != '\0'; i++) {
        if (!isdigit((unsigned char) token[i])) return (FALSE);
    }
    return (i >= 1 && i <= 9);
}

/*
 * Function: NoArguments
 * Usage: if (!NoArguments(cs)) return;
 * ------------------------------------
 * Returns TRUE if nothing follows the command name.  Otherwise the
 * function displays an error message and returns FALSE.
 */

static bool NoArguments(cmdScannerADT cs)
{
    if (!MoreCommandTokensExist(cs)) return (TRUE);
    printf("%s takes no arguments\n", GetCommandName(cs));
    return (FALSE);
}
