/*
 * File: rpncalc.c
 * ---------------
 * Chapter 8, programming exercise 6.
 *
 * This is the reverse Polish notation calculator of exercise 5
 * (general-purpose stack, stackElementT defined as void *),
 * rewritten with the help of the ref.h interface.  NewRefDouble
 * turns a number into a pointer that can be pushed, and RefToDouble
 * recovers the number from a pointer, so the program no longer
 * needs any variable of type double * or any allocation code of
 * its own.
 *
 * Commands: Q quits, H displays a help message, C clears the stack
 * and S displays the contents of the stack.
 */

#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include "genlib.h"
#include "simpio.h"
#include "strlib.h"
#include "stack.h"
#include "ref.h"

/* Private function prototypes */

static bool ExecuteLine(string line, stackADT operandStack);
static double PopOperand(stackADT operandStack);
static void ApplyOperator(char op, stackADT operandStack);
static bool IsOperator(char op);
static double Combine(char op, double left, double right);
static void HelpCommand(void);
static void ClearStack(stackADT operandStack);
static void DisplayStack(stackADT operandStack);

/* Main program */

int main(void)
{
    stackADT operandStack;
    string line;
    bool finished;

    printf("RPN Calculator Simulation (type H for help)\n");
    operandStack = NewStack();
    finished = FALSE;
    while (!finished) {
        printf("> ");
        line = GetLine();
        finished = !ExecuteLine(line, operandStack);
        FreeBlock(line);
    }
    ClearStack(operandStack);
    FreeStack(operandStack);
    return (0);
}

/*
 * Function: ExecuteLine
 * Usage: if (!ExecuteLine(line, operandStack)) . . .
 * --------------------------------------------------
 * Carries out one line of input, which is identified by its first
 * character: a digit begins a number, which is pushed on the
 * stack; one of the letters Q, H, C and S (in either case) is a
 * command; anything else is taken to be an operator.  An empty
 * line does nothing.  The function returns FALSE if the line is
 * the command to quit and TRUE otherwise.
 */

static bool ExecuteLine(string line, stackADT operandStack)
{
    char ch;

    ch = toupper((unsigned char) line[0]);
    if (ch == 'Q') return (FALSE);
    if (isdigit((unsigned char) ch)) {
        Push(operandStack, NewRefDouble(StringToReal(line)));
    } else if (ch == 'H') {
        HelpCommand();
    } else if (ch == 'C') {
        ClearStack(operandStack);
    } else if (ch == 'S') {
        DisplayStack(operandStack);
    } else if (ch != '\0') {
        ApplyOperator(ch, operandStack);
    }
    return (TRUE);
}

/*
 * Function: PopOperand
 * Usage: value = PopOperand(operandStack);
 * ----------------------------------------
 * Pops a reference from the stack, fetches the number it refers to
 * and releases the memory that held it.
 */

static double PopOperand(stackADT operandStack)
{
    void *ref;
    double value;

    ref = Pop(operandStack);
    value = RefToDouble(ref);
    FreeBlock(ref);
    return (value);
}

/*
 * Function: ApplyOperator
 * Usage: ApplyOperator(op, operandStack);
 * ---------------------------------------
 * Applies the operator to the two values on top of the stack,
 * displays the result and pushes it back.  The right operand is on
 * top, so it is popped first.  An unknown operator or a stack with
 * fewer than two values is reported without changing the stack.
 */

static void ApplyOperator(char op, stackADT operandStack)
{
    double left, right, value;

    if (!IsOperator(op)) {
        printf("Unknown operator: %c\n", op);
        return;
    }
    if (StackDepth(operandStack) < 2) {
        printf("The operator %c needs two operands on the stack\n", op);
        return;
    }
    right = PopOperand(operandStack);
    left = PopOperand(operandStack);
    value = Combine(op, left, right);
    printf("%g\n", value);
    Push(operandStack, NewRefDouble(value));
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
    printf("This calculator uses reverse Polish notation: type the\n");
    printf("operands first and then the operator (+, -, *, /).\n");
    printf("Every line holds one number, one operator or one of\n");
    printf("these commands:\n");
    printf("  Q   leave the calculator\n");
    printf("  H   show these instructions\n");
    printf("  C   remove every value from the stack\n");
    printf("  S   list the values on the stack\n");
}

/*
 * Function: ClearStack
 * Usage: ClearStack(operandStack);
 * --------------------------------
 * Empties the stack.  Popping through PopOperand also frees the
 * memory of each value.
 */

static void ClearStack(stackADT operandStack)
{
    while (!StackIsEmpty(operandStack)) {
        (void) PopOperand(operandStack);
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
        printf(" %g%s", RefToDouble(GetStackElement(operandStack, level)),
               (level > 0) ? "," : "\n");
    }
}
