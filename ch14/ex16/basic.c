/*
 * File: basic.c
 * -------------
 * Exercise 14.16: an interpreter for a minimal version of the
 * programming language BASIC, built on the expression parser and
 * evaluator of the chapter.
 *
 * A line that begins with a number is a program line: it is
 * parsed, checked and stored in the program at the position given
 * by its number, replacing any line with the same number.  A
 * number alone deletes that line.  The statements are REM, LET,
 * PRINT, INPUT, GOTO, IF ... THEN and END (see statement.h).
 *
 * A line without a number is a command:
 *
 *     RUN     executes the program from its lowest-numbered line
 *     LIST    displays the program in line-number order
 *     HELP    displays a summary of statements and commands
 *     QUIT    leaves the interpreter
 *
 * Modules: statement.c parses and executes statements, program.c
 * stores the program, parser.c in this folder is the expression
 * parser without the assignment operator; the scanner, the
 * expression type, the evaluator and the symbol table come from
 * ../common.  Errors are reported and the interpreter goes on.
 */

#include <stdio.h>
#include <ctype.h>
#include "genlib.h"
#include "strlib.h"
#include "simpio.h"
#include "exception.h"
#include "scanadt.h"
#include "eval.h"
#include "statement.h"
#include "program.h"

/*
 * Private variable: currentLine
 * -----------------------------
 * Number of the program line being executed, or NoLine when no
 * program is running.  It is used to say where an error happened.
 */

static int currentLine = NoLine;

/* Private function prototypes */

static bool ProcessLine(string line, scannerADT scanner,
                        programADT program);
static void StoreLine(int number, scannerADT scanner, programADT program);
static void RunProgram(programADT program);
static void ListProgram(programADT program);
static void DisplayHelp(void);
static bool IsNumber(string token);
static string TrimSpaces(string str);

/* Main program */

int main(void)
{
    scannerADT scanner;
    programADT program;
    string line;
    bool finished;

    printf("Minimal BASIC -- Type HELP for help.\n\n");
    scanner = NewScanner();
    SetScannerSpaceOption(scanner, IgnoreSpaces);
    program = NewProgram();
    InitVariableTable();
    finished = FALSE;
    while (!finished) {
        line = GetLine();
        if (line == NULL) break;
        try {
            finished = ProcessLine(line, scanner, program);
          except(ErrorException)
            if (currentLine == NoLine) {
                printf("Error: %s\n", (string) GetExceptionValue());
            } else {
                printf("Error in line %d: %s\n", currentLine,
                       (string) GetExceptionValue());
            }
            currentLine = NoLine;
        } endtry
    }
    return (0);
}

/*
 * Function: ProcessLine
 * Usage: finished = ProcessLine(line, scanner, program);
 * ------------------------------------------------------
 * This function handles one line typed by the user: a program
 * line if it begins with a number, a command otherwise.  It
 * returns TRUE if the command is QUIT.  Empty lines are ignored.
 */

static bool ProcessLine(string line, scannerADT scanner,
                        programADT program)
{
    string token, command;

    SetScannerString(scanner, line);
    if (!MoreTokensExist(scanner)) return (FALSE);
    token = ReadToken(scanner);
    if (IsNumber(token)) {
        StoreLine(StringToInteger(token), scanner, program);
        return (FALSE);
    }
    command = ConvertToUpperCase(token);
    if (MoreTokensExist(scanner)
        && (StringEqual(command, "RUN") || StringEqual(command, "LIST")
            || StringEqual(command, "HELP") || StringEqual(command, "QUIT"))) {
        Error("Unexpected %s after %s", ReadToken(scanner), command);
    }
    if (StringEqual(command, "RUN")) {
        RunProgram(program);
    } else if (StringEqual(command, "LIST")) {
        ListProgram(program);
    } else if (StringEqual(command, "HELP")) {
        DisplayHelp();
    } else if (StringEqual(command, "QUIT")) {
        return (TRUE);
    } else {
        Error("Unknown command %s (statements need a line number)", token);
    }
    return (FALSE);
}

/*
 * Function: StoreLine
 * Usage: StoreLine(number, scanner, program);
 * -------------------------------------------
 * This function is called when the line number has been read
 * from the scanner.  If nothing follows the number, the line is
 * deleted from the program; otherwise the rest is parsed as a
 * statement and stored.  A statement with a syntax error is
 * reported and not stored.
 */

static void StoreLine(int number, scannerADT scanner, programADT program)
{
    string text;

    if (!MoreTokensExist(scanner)) {
        DeleteProgramLine(program, number);
    } else {
        text = TrimSpaces(RestOfScannerString(scanner));
        SetProgramLine(program, number, text, ParseStatement(scanner));
    }
}

/*
 * Function: RunProgram
 * Usage: RunProgram(program);
 * ---------------------------
 * This function executes the program.  Every run starts with no
 * variables defined.  Statements are executed in line-number
 * order, except when a statement names the line to execute next;
 * execution ends at an END statement or after the last line.
 */

static void RunProgram(programADT program)
{
    int next;

    InitVariableTable();
    currentLine = FirstProgramLine(program);
    while (currentLine != NoLine) {
        next = ExecuteStatement(ProgramLineStatement(program, currentLine));
        if (next == StopProgram) {
            break;
        } else if (next == NextStatement) {
            currentLine = NextProgramLine(program, currentLine);
        } else {
            if (!ProgramLineExists(program, next)) {
                Error("Line %d does not exist", next);
            }
            currentLine = next;
        }
    }
    currentLine = NoLine;
}

/*
 * Function: ListProgram
 * Usage: ListProgram(program);
 * ----------------------------
 * This function displays the lines of the program in order.
 */

static void ListProgram(programADT program)
{
    int number;

    for (number = FirstProgramLine(program); number != NoLine;
         number = NextProgramLine(program, number)) {
        printf("%d %s\n", number, ProgramLineText(program, number));
    }
}

/*
 * Function: DisplayHelp
 * Usage: DisplayHelp();
 * ---------------------
 * This function displays the summary shown by the HELP command.
 */

static void DisplayHelp(void)
{
    printf("Enter program lines as a line number and a statement:\n");
    printf("  REM comments         comment\n");
    printf("  LET var = exp        assign the value of exp to var\n");
    printf("  PRINT exp            display the value of exp\n");
    printf("  INPUT var            read an integer into var\n");
    printf("  GOTO n               continue from line n\n");
    printf("  IF e1 op e2 THEN n   go to line n if e1 op e2 holds"
           " (op is =, < or >)\n");
    printf("  END                  end of the program\n");
    printf("A line number alone deletes that line.\n");
    printf("Commands, typed without a line number:\n");
    printf("  RUN                  execute the program\n");
    printf("  LIST                 list the program\n");
    printf("  HELP                 display this text\n");
    printf("  QUIT                 leave the interpreter\n");
}

/*
 * Function: IsNumber
 * Usage: if (IsNumber(token)) . . .
 * ---------------------------------
 * This function returns TRUE if token consists only of digits.
 */

static bool IsNumber(string token)
{
    int i;

    for (i = 0; token[i] != '\0'; i++) {
        if (!isdigit((unsigned char) token[i])) return (FALSE);
    }
    return (i > 0);
}

/*
 * Function: TrimSpaces
 * Usage: str = TrimSpaces(str);
 * -----------------------------
 * This function returns a copy of str without the white space
 * at its beginning and at its end.
 */

static string TrimSpaces(string str)
{
    int start, end;

    start = 0;
    end = StringLength(str) - 1;
    while (start <= end && isspace((unsigned char) str[start])) start++;
    while (end >= start && isspace((unsigned char) str[end])) end--;
    return (SubString(str, start, end));
}
