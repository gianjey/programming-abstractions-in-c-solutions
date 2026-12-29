/*
 * File: compile.c
 * ---------------
 * Exercise 14.7: Compile, a function that translates a file of
 * expressions into instructions for a stack machine.  The machine
 * has these instructions:
 *
 *     LOAD #n     push the constant n
 *     LOAD var    push the value of the variable var
 *     STORE var   copy the top of the stack into var (no pop)
 *     DISPLAY     pop the top of the stack and display it
 *     ADD SUB MUL DIV
 *                 pop the right operand, then the left one, and
 *                 push the result of the operation
 *
 * The program asks for the name of the file with the expressions
 * (one per line; blank lines are skipped) and for the name of the
 * file to write.  An empty output name sends the code to the
 * screen.  The file sample.txt is a small input; stackvm.c in this
 * folder is a simulator that runs the generated code.
 */

#include <stdio.h>
#include "genlib.h"
#include "strlib.h"
#include "simpio.h"
#include "exp.h"
#include "parser.h"
#include "scanadt.h"

/* Function prototypes */

void Compile(FILE *infile, FILE *outfile);
static void CompileExp(expressionADT exp, FILE *outfile);
static bool IsBlank(string line);

/* Main program */

int main(void)
{
    FILE *infile, *outfile;
    string name;

    printf("Input file: ");
    name = GetLine();
    if (name == NULL) Error("No input file name");
    infile = fopen(name, "r");
    if (infile == NULL) Error("Cannot open %s", name);
    printf("Output file (empty for the screen): ");
    name = GetLine();
    if (name == NULL || StringEqual(name, "")) {
        printf("\n");
        outfile = stdout;
    } else {
        outfile = fopen(name, "w");
        if (outfile == NULL) Error("Cannot create %s", name);
    }
    Compile(infile, outfile);
    fclose(infile);
    if (outfile != stdout) fclose(outfile);
    return (0);
}

/*
 * Function: Compile
 * Usage: Compile(infile, outfile);
 * --------------------------------
 * This function reads the expressions in infile, one per line,
 * and writes to outfile the stack-machine instructions that
 * evaluate each expression and display its value.  The code for
 * an expression leaves exactly one value on the stack, which the
 * DISPLAY instruction that follows removes.
 */

void Compile(FILE *infile, FILE *outfile)
{
    scannerADT scanner;
    string line;

    scanner = NewScanner();
    SetScannerSpaceOption(scanner, IgnoreSpaces);
    while ((line = ReadLine(infile)) != NULL) {
        if (!IsBlank(line)) {
            SetScannerString(scanner, line);
            CompileExp(ParseExp(scanner), outfile);
            fprintf(outfile, "DISPLAY\n");
        }
        FreeBlock(line);
    }
    FreeScanner(scanner);
}

/*
 * Function: CompileExp
 * Usage: CompileExp(exp, outfile);
 * --------------------------------
 * This function writes the instructions whose net effect is to
 * push the value of exp on the stack.  For an arithmetic operator
 * the code of the left operand comes first, then the code of the
 * right operand, then the instruction of the operator, which
 * finds the right operand on top of the stack and the left one
 * below it.  For an assignment the code of the right side is
 * followed by a STORE, which leaves the value on the stack as the
 * value of the assignment itself.
 */

static void CompileExp(expressionADT exp, FILE *outfile)
{
    switch (ExpType(exp)) {
      case IntegerType:
        fprintf(outfile, "LOAD #%d\n", ExpInteger(exp));
        break;
      case IdentifierType:
        fprintf(outfile, "LOAD %s\n", ExpIdentifier(exp));
        break;
      case CompoundType:
        if (ExpOperator(exp) == '=') {
            if (ExpType(ExpLHS(exp)) != IdentifierType) {
                Error("The left side of = must be a variable");
            }
            CompileExp(ExpRHS(exp), outfile);
            fprintf(outfile, "STORE %s\n", ExpIdentifier(ExpLHS(exp)));
        } else {
            CompileExp(ExpLHS(exp), outfile);
            CompileExp(ExpRHS(exp), outfile);
            switch (ExpOperator(exp)) {
              case '+': fprintf(outfile, "ADD\n"); break;
              case '-': fprintf(outfile, "SUB\n"); break;
              case '*': fprintf(outfile, "MUL\n"); break;
              case '/': fprintf(outfile, "DIV\n"); break;
              default:  Error("Illegal operator %c", ExpOperator(exp));
            }
        }
        break;
    }
}

/*
 * Function: IsBlank
 * Usage: if (IsBlank(line)) . . .
 * -------------------------------
 * This function returns TRUE if line contains only white space.
 */

static bool IsBlank(string line)
{
    int i;

    for (i = 0; line[i] != '\0'; i++) {
        if (line[i] != ' ' && line[i] != '\t' && line[i] != '\r') {
            return (FALSE);
        }
    }
    return (TRUE);
}
