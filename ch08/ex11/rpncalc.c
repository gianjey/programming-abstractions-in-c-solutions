/*
 * File: rpncalc.c
 * ---------------
 * Chapter 8, programming exercise 11.
 *
 * This program is a reverse Polish notation calculator in which a
 * whole expression is typed on a single line, for example
 *
 *     > 50.0 1.5 * 3.8 2.0 / +
 *     76.9
 *
 * Each line is divided into tokens by the scanner of exercise 10
 * with the option ScanNumbersAsReals, so that a number such as
 * 50.0 or 1.5E3 arrives as one token.  Numbers are pushed on a
 * stack of doubles; an operator (+, -, *, /) replaces the two
 * values on top of the stack with the result.  When the line has
 * been processed, the value on top of the stack is displayed.
 * The stack is not cleared between lines, so the next line can
 * continue the calculation.
 *
 * Besides numbers and operators, the calculator accepts the words
 * quit, help, clear and stack (or their initials).  Since a minus
 * sign is always an operator, a negative number has to be entered
 * as a subtraction (0 5 -).
 */

#include <stdio.h>
#include <ctype.h>
#include "genlib.h"
#include "simpio.h"
#include "strlib.h"
#include "stack.h"
#include "scanadt.h"

/* Private function prototypes */

static bool ProcessLine(scannerADT scanner, stackADT operandStack);
static bool ApplyOperator(char op, stackADT operandStack);
static bool IsOperator(char op);
static double Combine(char op, double left, double right);
static void HelpCommand(void);
static void ClearStack(stackADT operandStack);
static void DisplayStack(stackADT operandStack);

/* Main program */

int main(void)
{
    scannerADT scanner;
    stackADT operandStack;
    string line;
    bool finished;

    printf("RPN Calculator Simulation\n");
    scanner = NewScanner();
    SetScannerSpaceOption(scanner, IgnoreSpaces);
    SetScannerNumberOption(scanner, ScanNumbersAsReals);
    operandStack = NewStack();
    finished = FALSE;
    while (!finished) {
        printf("> ");
        line = GetLine();
        SetScannerString(scanner, line);
        finished = !ProcessLine(scanner, operandStack);
        FreeBlock(line);
    }
    FreeStack(operandStack);
    FreeScanner(scanner);
    return (0);
}

/*
 * Function: ProcessLine
 * Usage: if (!ProcessLine(scanner, operandStack)) . . .
 * -----------------------------------------------------
 * Executes all the tokens of the line loaded in the scanner and,
 * if the line contained at least one number or operator and no
 * error, displays the value left on top of the stack.  An error
 * (unknown token, too few operands) is reported and the rest of
 * the line is ignored.  The function returns FALSE if the user
 * asked to quit and TRUE otherwise.
 */

static bool ProcessLine(scannerADT scanner, stackADT operandStack)
{
    string token;
    char ch;
    bool ok, computed, quit;

    ok = TRUE;
    computed = quit = FALSE;
    while (ok && !quit && MoreTokensExist(scanner)) {
        token = ReadToken(scanner);
        ch = toupper((unsigned char) token[0]);
        if (isdigit((unsigned char) ch)) {
            Push(operandStack, StringToReal(token));
            computed = TRUE;
        } else if (ch == 'Q') {
            quit = TRUE;
        } else if (ch == 'H') {
            HelpCommand();
        } else if (ch == 'C') {
            ClearStack(operandStack);
            computed = FALSE;
        } else if (ch == 'S') {
            DisplayStack(operandStack);
        } else if (isalpha((unsigned char) ch)) {
            printf("Unknown command: %s\n", token);
            ok = FALSE;
        } else {
            ok = ApplyOperator(ch, operandStack);
            computed = TRUE;
        }
        FreeBlock(token);
    }
    if (ok && computed && !quit) {
        printf("%g\n", GetStackElement(operandStack, 0));
    }
    return (!quit);
}

/*
 * Function: ApplyOperator
 * Usage: ok = ApplyOperator(op, operandStack);
 * --------------------------------------------
 * Applies the operator to the two values on top of the stack and
 * pushes the result.  The right operand is on top, so it is popped
 * first.  If op is not an operator or the stack holds fewer than
 * two values, the function displays a message, leaves the stack
 * unchanged and returns FALSE.
 */

static bool ApplyOperator(char op, stackADT operandStack)
{
    double left, right;

    if (!IsOperator(op)) {
        printf("Unknown operator: %c\n", op);
        return (FALSE);
    }
    if (StackDepth(operandStack) < 2) {
        printf("The operator %c needs two operands on the stack\n", op);
        return (FALSE);
    }
    right = Pop(operandStack);
    left = Pop(operandStack);
    Push(operandStack, Combine(op, left, right));
    return (TRUE);
}

/*
 * Function: IsOperator
 * Usage: if (IsOperator(op)) . . .
 * --------------------------------
 * Returns TRUE if op is one of the four arithmetic operators the
 * calculator knows.
 */

static bool IsOperator(char op)
{
    return (op == '+' || op == '-' || op == '*' || op == '/');
}

/*
 * Function: Combine
 * Usage: value = Combine(op, left, right);
 * ----------------------------------------
 * Returns the result of the operation "left op right".  The
 * caller guarantees that op is one of the four operators.
 */

static double Combine(char op, double left, double right)
{
    if (op == '+') return (left + right);
    if (op == '-') return (left - right);
    if (op == '*') return (left * right);
    return (left / right);
}

/*
 * Function: HelpCommand
 * Usage: HelpCommand();
 * ---------------------
 * Displays a short description of what the calculator accepts.
 */

static void HelpCommand(void)
{
    printf("Type an expression in reverse Polish notation on one\n");
    printf("line, with each operator (+, -, *, /) after its two\n");
    printf("operands, for example:  1 2 3 * +\n");
    printf("The result stays on the stack for the next line.\n");
    printf("Commands:\n");
    printf("  quit    leave the calculator\n");
    printf("  help    show these instructions\n");
    printf("  clear   remove every value from the stack\n");
    printf("  stack   list the values on the stack\n");
}

/*
 * Function: ClearStack
 * Usage: ClearStack(operandStack);
 * --------------------------------
 * Removes every value from the stack.
 */

static void ClearStack(stackADT operandStack)
{
    while (!StackIsEmpty(operandStack)) {
        (void) Pop(operandStack);
    }
}

/*
 * Function: DisplayStack
 * Usage: DisplayStack(operandStack);
 * ----------------------------------
 * Displays the values in the stack from the bottom to the top.
 * GetStackElement counts from the top, so the bottom element is
 * the one whose index is the depth of the stack minus one.
 */

static void DisplayStack(stackADT operandStack)
{
    int level;

    level = StackDepth(operandStack);
    if (level == 0) {
        printf("Stack: empty\n");
        return;
    }
    printf("Stack:");
    while (level > 0) {
        level--;
        printf(" %g%s", GetStackElement(operandStack, level),
               (level > 0) ? "," : "\n");
    }
}
