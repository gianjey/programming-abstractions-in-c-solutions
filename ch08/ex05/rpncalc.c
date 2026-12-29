/*
 * File: rpncalc.c
 * ---------------
 * Chapter 8, programming exercise 5.
 *
 * This program simulates a calculator that uses reverse Polish
 * notation, in which each operator follows its two operands.  It
 * behaves like the calculator presented in the chapter (one
 * number, operator or command per line), but it is written for
 * the general-purpose version of the stack.h interface, in which
 * stackElementT is void * rather than double.  A double cannot be
 * stored in a pointer, so the program
 *
 *   - allocates a new block of memory for every value it pushes
 *     and pushes the address of that block (PushOperand);
 *   - dereferences every pointer it pops, and frees the block once
 *     the value has been copied out of it (PopOperand).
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

/* Private function prototypes */

static void PushOperand(stackADT operandStack, double value);
static double PopOperand(stackADT operandStack);
static void ApplyOperator(char op, stackADT operandStack);
static void HelpCommand(void);
static void ClearStack(stackADT operandStack);
static void DisplayStack(stackADT operandStack);

/* Main program */

int main(void)
{
    stackADT operandStack;
    string line;
    char ch;

    printf("RPN Calculator Simulation (type H for help)\n");
    operandStack = NewStack();
    while (TRUE) {
        printf("> ");
        line = GetLine();
        ch = toupper((unsigned char) line[0]);
        if (ch == 'Q') break;
        switch (ch) {
          case 'H': HelpCommand(); break;
          case 'C': ClearStack(operandStack); break;
          case 'S': DisplayStack(operandStack); break;
          case '\0': break;
          default:
            if (isdigit((unsigned char) ch)) {
                PushOperand(operandStack, StringToReal(line));
            } else {
                ApplyOperator(ch, operandStack);
            }
            break;
        }
        FreeBlock(line);
    }
    ClearStack(operandStack);
    FreeStack(operandStack);
    return (0);
}

/*
 * Function: PushOperand
 * Usage: PushOperand(operandStack, value);
 * ----------------------------------------
 * Copies value into newly allocated memory and pushes a pointer to
 * that memory on the stack.
 */

static void PushOperand(stackADT operandStack, double value)
{
    double *dp;

    dp = New(double *);
    *dp = value;
    Push(operandStack, dp);
}

/*
 * Function: PopOperand
 * Usage: value = PopOperand(operandStack);
 * ----------------------------------------
 * Pops a pointer from the stack, fetches the number it points to
 * and releases the memory that held it.
 */

static double PopOperand(stackADT operandStack)
{
    double *dp;
    double value;

    dp = Pop(operandStack);
    value = *dp;
    FreeBlock(dp);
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
    double lhs, rhs, result;

    if (op != '+' && op != '-' && op != '*' && op != '/') {
        printf("Illegal operator %c\n", op);
        return;
    }
    if (StackDepth(operandStack) < 2) {
        printf("The operator %c needs two operands on the stack\n", op);
        return;
    }
    rhs = PopOperand(operandStack);
    lhs = PopOperand(operandStack);
    result = 0;
    switch (op) {
      case '+': result = lhs + rhs; break;
      case '-': result = lhs - rhs; break;
      case '*': result = lhs * rhs; break;
      case '/': result = lhs / rhs; break;
    }
    printf("%g\n", result);
    PushOperand(operandStack, result);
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
    printf("  Q -- Quit the program\n");
    printf("  H -- Display this help message\n");
    printf("  C -- Clear the calculator stack\n");
    printf("  S -- Display all values in the stack\n");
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
 */

static void DisplayStack(stackADT operandStack)
{
    int i, depth;
    double *dp;

    printf("Stack: ");
    depth = StackDepth(operandStack);
    if (depth == 0) {
        printf("empty\n");
    } else {
        for (i = depth - 1; i >= 0; i--) {
            if (i < depth - 1) printf(", ");
            dp = GetStackElement(operandStack, i);
            printf("%g", *dp);
        }
        printf("\n");
    }
}
