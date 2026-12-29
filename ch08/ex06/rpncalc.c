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
 * needs any pointer variable or any allocation code of its own.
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
                Push(operandStack, NewRefDouble(StringToReal(line)));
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
    Push(operandStack, NewRefDouble(result));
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

    printf("Stack: ");
    depth = StackDepth(operandStack);
    if (depth == 0) {
        printf("empty\n");
    } else {
        for (i = depth - 1; i >= 0; i--) {
            if (i < depth - 1) printf(", ");
            printf("%g", RefToDouble(GetStackElement(operandStack, i)));
        }
        printf("\n");
    }
}
