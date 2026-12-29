/*
 * File: statement.c
 * -----------------
 * Exercise 14.16: this file implements the statement.h interface.
 * Statements are parsed with the scanner and with the low-level
 * entry point ReadE of the expression parser, and their
 * expressions are evaluated with EvalExp.
 */

#include <stdio.h>
#include <ctype.h>
#include "genlib.h"
#include "strlib.h"
#include "simpio.h"
#include "scanadt.h"
#include "exp.h"
#include "parser.h"
#include "eval.h"
#include "statement.h"

/*
 * Type: statementTypeT
 * --------------------
 * The kinds of statement.
 */

typedef enum {
    RemStatement,
    LetStatement,
    PrintStatement,
    InputStatement,
    GotoStatement,
    IfStatement,
    EndStatement
} statementTypeT;

/*
 * Type: statementCDT
 * ------------------
 * Internal form of a statement.  Which fields are meaningful
 * depends on the type:
 *
 *     LET var = exp          var, exp
 *     PRINT exp              exp
 *     INPUT var              var
 *     GOTO target            target
 *     IF exp op rhs THEN target
 *                            exp, op, rhs, target
 */

struct statementCDT {
    statementTypeT type;
    string var;
    expressionADT exp;
    char op;
    expressionADT rhs;
    int target;
};

/* Private function prototypes */

static string ReadVariable(scannerADT scanner);
static int ReadLineNumber(scannerADT scanner);
static void ExpectKeyword(scannerADT scanner, string keyword);
static bool IsKeyword(string token, string keyword);
static bool IsNumber(string token);
static int ReadInputValue(void);

/* Exported entries */

statementADT ParseStatement(scannerADT scanner)
{
    statementADT stmt;
    string token;

    stmt = New(statementADT);
    stmt->var = NULL;
    stmt->exp = stmt->rhs = NULL;
    stmt->op = '\0';
    stmt->target = 0;
    token = ReadToken(scanner);
    if (IsKeyword(token, "REM")) {
        stmt->type = RemStatement;
        return (stmt);
    } else if (IsKeyword(token, "LET")) {
        stmt->type = LetStatement;
        stmt->var = ReadVariable(scanner);
        if (!StringEqual(ReadToken(scanner), "=")) {
            Error("Missing = in LET statement");
        }
        stmt->exp = ReadE(scanner, 0);
    } else if (IsKeyword(token, "PRINT")) {
        stmt->type = PrintStatement;
        stmt->exp = ReadE(scanner, 0);
    } else if (IsKeyword(token, "INPUT")) {
        stmt->type = InputStatement;
        stmt->var = ReadVariable(scanner);
    } else if (IsKeyword(token, "GOTO")) {
        stmt->type = GotoStatement;
        stmt->target = ReadLineNumber(scanner);
    } else if (IsKeyword(token, "IF")) {
        stmt->type = IfStatement;
        stmt->exp = ReadE(scanner, 0);
        token = ReadToken(scanner);
        if (!StringEqual(token, "=") && !StringEqual(token, "<")
            && !StringEqual(token, ">")) {
            Error("Missing =, < or > in IF statement");
        }
        stmt->op = token[0];
        stmt->rhs = ReadE(scanner, 0);
        ExpectKeyword(scanner, "THEN");
        stmt->target = ReadLineNumber(scanner);
    } else if (IsKeyword(token, "END")) {
        stmt->type = EndStatement;
    } else if (StringEqual(token, "")) {
        Error("Missing statement");
    } else {
        Error("Illegal statement: %s", token);
    }
    if (MoreTokensExist(scanner)) {
        Error("Unexpected %s at the end of the statement",
              ReadToken(scanner));
    }
    return (stmt);
}

int ExecuteStatement(statementADT stmt)
{
    int lhs, rhs;
    bool condition;

    switch (stmt->type) {
      case RemStatement:
        break;
      case LetStatement:
        SetIdentifierValue(stmt->var, EvalExp(stmt->exp));
        break;
      case PrintStatement:
        printf("%d\n", EvalExp(stmt->exp));
        break;
      case InputStatement:
        SetIdentifierValue(stmt->var, ReadInputValue());
        break;
      case GotoStatement:
        return (stmt->target);
      case IfStatement:
        lhs = EvalExp(stmt->exp);
        rhs = EvalExp(stmt->rhs);
        condition = FALSE;
        switch (stmt->op) {
          case '=': condition = (lhs == rhs); break;
          case '<': condition = (lhs < rhs); break;
          case '>': condition = (lhs > rhs); break;
        }
        if (condition) return (stmt->target);
        break;
      case EndStatement:
        return (StopProgram);
    }
    return (NextStatement);
}

/* Private functions */

/*
 * Function: ReadVariable
 * Usage: name = ReadVariable(scanner);
 * ------------------------------------
 * This function reads the next token, which must be a variable
 * name (a token that begins with a letter), and returns it.
 */

static string ReadVariable(scannerADT scanner)
{
    string token;

    token = ReadToken(scanner);
    if (!isalpha((unsigned char) token[0])) {
        Error("Variable name expected");
    }
    return (token);
}

/*
 * Function: ReadLineNumber
 * Usage: n = ReadLineNumber(scanner);
 * -----------------------------------
 * This function reads the next token, which must be a line
 * number, and returns its value.
 */

static int ReadLineNumber(scannerADT scanner)
{
    string token;

    token = ReadToken(scanner);
    if (!IsNumber(token)) Error("Line number expected");
    return (StringToInteger(token));
}

/*
 * Function: ExpectKeyword
 * Usage: ExpectKeyword(scanner, keyword);
 * ---------------------------------------
 * This function reads the next token and calls Error if it is
 * not the given keyword.
 */

static void ExpectKeyword(scannerADT scanner, string keyword)
{
    if (!IsKeyword(ReadToken(scanner), keyword)) {
        Error("Missing %s", keyword);
    }
}

/*
 * Function: IsKeyword
 * Usage: if (IsKeyword(token, keyword)) . . .
 * -------------------------------------------
 * This function returns TRUE if token is the keyword, which is
 * given in upper case, written in any mixture of cases.
 */

static bool IsKeyword(string token, string keyword)
{
    return (StringEqual(ConvertToUpperCase(token), keyword));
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
 * Function: ReadInputValue
 * Usage: value = ReadInputValue();
 * --------------------------------
 * This function carries out the INPUT statement: it displays the
 * prompt " ? " and reads an integer from the user, asking again
 * until the line typed is an integer.  It calls Error if the
 * input ends.
 */

static int ReadInputValue(void)
{
    string line;
    int value;
    char extra;

    while (TRUE) {
        printf(" ? ");
        line = GetLine();
        if (line == NULL) Error("End of input in INPUT statement");
        if (sscanf(line, " %d %c", &value, &extra) == 1) break;
        printf("Please enter an integer\n");
        FreeBlock(line);
    }
    FreeBlock(line);
    return (value);
}
