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
        } else if (isalpha((unsigned char) ch)) {
            switch (ch) {
              case 'Q': quit = TRUE; break;
              case 'H': HelpCommand(); break;
              case 'C': ClearStack(operandStack); computed = FALSE; break;
              case 'S': DisplayStack(operandStack); break;
              default:
                printf("Unknown command: %s\n", token);
                ok = FALSE;
                break;
            }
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
    double lhs, rhs, result;

    if (op != '+' && op != '-' && op != '*' && op != '/') {
        printf("Illegal operator %c\n", op);
        return (FALSE);
    }
    if (StackDepth(operandStack) < 2) {
        printf("The operator %c needs two operands on the stack\n", op);
        return (FALSE);
    }
    rhs = Pop(operandStack);
    lhs = Pop(operandStack);
    result = 0;
    switch (op) {
      case '+': result = lhs + rhs; break;
      case '-': result = lhs - rhs; break;
      case '*': result = lhs * rhs; break;
      case '/': result = lhs / rhs; break;
    }
    Push(operandStack, result);
    return (TRUE);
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
    printf("  quit  -- Quit the program\n");
    printf("  help  -- Display this help message\n");
    printf("  clear -- Clear the calculator stack\n");
    printf("  stack -- Display all values in the stack\n");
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
 */

static void DisplayStack(stackADT operandStack)
{
    int i, depth;

    printf("Stack: ");
    depth = StackDepth(operandStack);
    if (depth == 0) {
        printf("empty\n");
    } else {
        for (i = depth - 1; i >= 0; i--) {
            if (i < depth - 1) printf(", ");
            printf("%g", GetStackElement(operandStack, i));
        }
        printf("\n");
    }
}
