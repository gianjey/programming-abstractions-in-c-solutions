/*
 * File: stackvm.c
 * ---------------
 * Exercise 14.7 (support program, not asked by the exercise):
 * a simulator of the stack machine for which compile.c generates
 * code.  It makes it possible to check that the compiled code
 * displays the same values the interpreter would.  The program
 * asks for the name of a file of instructions and executes them
 * in order.
 */

#include <stdio.h>
#include "genlib.h"
#include "strlib.h"
#include "simpio.h"
#include "scanadt.h"
#include "symtab.h"

/*
 * Constant: MaxStack
 * ------------------
 * Maximum number of values on the stack of the machine.
 */

#define MaxStack 1000

/* Private variables: the stack and the variables of the machine */

static int stack[MaxStack];
static int count = 0;
static symtabADT variables;

/* Private function prototypes */

static void Execute(string line);
static void Push(int value);
static int Pop(void);
static string Operand(string line, int start);

/* Main program */

int main(void)
{
    FILE *infile;
    string name, line;

    printf("Code file: ");
    name = GetLine();
    if (name == NULL) Error("No file name");
    infile = fopen(name, "r");
    if (infile == NULL) Error("Cannot open %s", name);
    variables = NewSymbolTable();
    while ((line = ReadLine(infile)) != NULL) {
        Execute(line);
        FreeBlock(line);
    }
    fclose(infile);
    return (0);
}

/*
 * Function: Execute
 * Usage: Execute(line);
 * ---------------------
 * This function executes the instruction written in line.
 */

static void Execute(string line)
{
    string arg;
    int lhs, rhs, *ip;

    if (FindString("LOAD #", line, 0) == 0) {
        Push(StringToInteger(Operand(line, 6)));
    } else if (FindString("LOAD ", line, 0) == 0) {
        arg = Operand(line, 5);
        ip = Lookup(variables, arg);
        if (ip == UNDEFINED) Error("%s is undefined", arg);
        Push(*ip);
    } else if (FindString("STORE ", line, 0) == 0) {
        if (count == 0) Error("Stack is empty");
        ip = New(int *);
        *ip = stack[count - 1];
        Enter(variables, Operand(line, 6), ip);
    } else if (FindString("DISPLAY", line, 0) == 0) {
        printf("%d\n", Pop());
    } else if (FindString("ADD", line, 0) == 0
               || FindString("SUB", line, 0) == 0
               || FindString("MUL", line, 0) == 0
               || FindString("DIV", line, 0) == 0) {
        rhs = Pop();
        lhs = Pop();
        switch (line[0]) {
          case 'A': Push(lhs + rhs); break;
          case 'S': Push(lhs - rhs); break;
          case 'M': Push(lhs * rhs); break;
          case 'D':
            if (rhs == 0) Error("Division by zero");
            Push(lhs / rhs);
            break;
        }
    } else if (StringLength(Operand(line, 0)) > 0) {
        Error("Illegal instruction: %s", line);
    }
}

/*
 * Functions: Push, Pop
 * Usage: Push(value);
 *        value = Pop();
 * ---------------------
 * These functions add a value to the stack of the machine and
 * remove the value on top of it.
 */

static void Push(int value)
{
    if (count == MaxStack) Error("Stack is full");
    stack[count++] = value;
}

static int Pop(void)
{
    if (count == 0) Error("Stack is empty");
    return (stack[--count]);
}

/*
 * Function: Operand
 * Usage: arg = Operand(line, start);
 * ----------------------------------
 * This function returns the part of line that begins at index
 * start, without the white space around it.
 */

static string Operand(string line, int start)
{
    int end;

    end = StringLength(line) - 1;
    while (start <= end && (line[start] == ' ' || line[start] == '\t')) {
        start++;
    }
    while (end >= start && (line[end] == ' ' || line[end] == '\t'
                            || line[end] == '\r')) {
        end--;
    }
    return (SubString(line, start, end));
}
