/*
 * File: parser.c
 * --------------
 * Exercise 14.16: expression parser of the BASIC interpreter.  It
 * is ../common/parser.c without the assignment operator, because
 * in BASIC assignment is a statement (LET) and the equal sign in
 * an IF statement is a comparison handled by the statement parser.
 * ReadE therefore stops in front of =, < and >, which is what the
 * statement parser needs.
 *
 * The operators are described by a table and ReadE is an
 * operator-precedence parser that keeps the operators it cannot
 * apply yet on an explicit stack.
 *
 * Operators:   + -     level 2, group left to right
 *              * /     level 3, group left to right
 */

#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "genlib.h"
#include "strlib.h"
#include "scanadt.h"
#include "exp.h"
#include "parser.h"

/*
 * Type: operatorT
 * ---------------
 * One line of the operator table: the character of the operator,
 * its level of precedence (a higher level binds more tightly) and
 * whether a row of operators of that level groups from the right.
 */

typedef struct {
    char symbol;
    int level;
    bool fromRight;
} operatorT;

static const operatorT operatorTable[] = {
    { '+', 2, FALSE },
    { '-', 2, FALSE },
    { '*', 3, FALSE },
    { '/', 3, FALSE }
};

#define NOperators ((int) (sizeof operatorTable / sizeof operatorTable[0]))

/*
 * Type: pendingT
 * --------------
 * An operator that has been read but cannot be applied yet,
 * because its right operand is not complete, together with its
 * left operand.  The pending operators form a stack.
 */

typedef struct pendingT {
    const operatorT *op;
    expressionADT left;
    struct pendingT *below;
} pendingT;

/* Private function prototypes */

static const operatorT *FindOperator(string token);
static void Suspend(pendingT **stack, const operatorT *op, expressionADT left);
static expressionADT ApplyPending(pendingT **stack, expressionADT right,
                                  const operatorT *next);
static expressionADT NumberTerm(string token);
static expressionADT ParenthesizedTerm(scannerADT scanner);

/* Exported entries */

expressionADT ParseExp(scannerADT scanner)
{
    expressionADT tree;

    tree = ReadE(scanner, 0);
    if (MoreTokensExist(scanner)) {
        Error("Unexpected %s after the expression", ReadToken(scanner));
    }
    return (tree);
}

/*
 * Implementation notes: ReadE
 * ---------------------------
 * The function reads terms and operators in turn.  The variable
 * operand always holds the operand read last.  When an operator
 * arrives, the operators waiting on the stack that must be applied
 * before it are applied (see ApplyPending); what they produce is
 * the left operand of the new operator, which then waits on the
 * stack in its turn while its right operand is read.  The loop
 * ends at the first token that is not an operator of a level
 * above prec: everything still waiting is applied and the token is
 * given back to the scanner.
 */

expressionADT ReadE(scannerADT scanner, int prec)
{
    pendingT *stack;
    const operatorT *op;
    expressionADT operand;
    string token;

    stack = NULL;
    operand = ReadT(scanner);
    for (;;) {
        token = ReadToken(scanner);
        op = FindOperator(token);
        if (op == NULL || op->level <= prec) break;
        operand = ApplyPending(&stack, operand, op);
        Suspend(&stack, op, operand);
        operand = ReadT(scanner);
    }
    operand = ApplyPending(&stack, operand, NULL);
    SaveToken(scanner, token);
    return (operand);
}

/*
 * Implementation notes: ReadT
 * ---------------------------
 * The first character of the token is enough to tell what kind of
 * term begins, because the scanner returns a run of letters and
 * digits as one token and any other character alone.
 */

expressionADT ReadT(scannerADT scanner)
{
    string token;
    unsigned char first;

    token = ReadToken(scanner);
    first = token[0];
    if (first == '\0') Error("Expression is incomplete");
    if (isdigit(first)) return (NumberTerm(token));
    if (isalpha(first)) return (NewIdentifierExp(token));
    if (first != '(') Error("A term cannot begin with %s", token);
    return (ParenthesizedTerm(scanner));
}

int Precedence(string token)
{
    const operatorT *op;

    op = FindOperator(token);
    return ((op == NULL) ? 0 : op->level);
}

/* Private functions */

/*
 * Function: FindOperator
 * Usage: op = FindOperator(token);
 * --------------------------------
 * This function returns the line of the operator table for the
 * token, or NULL if the token is not an operator.
 */

static const operatorT *FindOperator(string token)
{
    int i;

    if (token[0] == '\0' || token[1] != '\0') return (NULL);
    for (i = 0; i < NOperators; i++) {
        if (operatorTable[i].symbol == token[0]) return (&operatorTable[i]);
    }
    return (NULL);
}

/*
 * Function: Suspend
 * Usage: Suspend(&stack, op, left);
 * ---------------------------------
 * This function pushes the operator op and its left operand on
 * the stack of pending operators.
 */

static void Suspend(pendingT **stack, const operatorT *op, expressionADT left)
{
    pendingT *entry;

    entry = New(pendingT *);
    entry->op = op;
    entry->left = left;
    entry->below = *stack;
    *stack = entry;
}

/*
 * Function: ApplyPending
 * Usage: exp = ApplyPending(&stack, right, next);
 * -----------------------------------------------
 * This function is called when the operand right is complete and
 * the operator next follows it (next is NULL at the end of the
 * expression).  It applies, from the top of the stack down, the
 * pending operators that take the operand before next does: those
 * of a higher level than next, and those of the same level unless
 * they group from the right.  Each operator applied is
 * removed from the stack and its result becomes the right operand
 * of the one below.  The function returns the expression that is
 * left, which is the left operand of next.
 */

static expressionADT ApplyPending(pendingT **stack, expressionADT right,
                                  const operatorT *next)
{
    pendingT *top;

    while ((top = *stack) != NULL) {
        if (next != NULL) {
            if (top->op->level < next->level) break;
            if (top->op->level == next->level && top->op->fromRight) break;
        }
        right = NewCompoundExp(top->op->symbol, top->left, right);
        *stack = top->below;
        FreeBlock(top);
    }
    return (right);
}

/*
 * Function: NumberTerm
 * Usage: exp = NumberTerm(token);
 * -------------------------------
 * This function returns the integer node for a token that begins
 * with a digit.  Such a token may also contain letters (as in
 * 2x), in which case it is not a number.
 */

static expressionADT NumberTerm(string token)
{
    if (token[strspn(token, "0123456789")] != '\0') {
        Error("Illegal number %s", token);
    }
    return (NewIntegerExp(StringToInteger(token)));
}

/*
 * Function: ParenthesizedTerm
 * Usage: exp = ParenthesizedTerm(scanner);
 * ----------------------------------------
 * This function reads the rest of a term in parentheses, after
 * the opening parenthesis: a whole expression and the closing
 * parenthesis.
 */

static expressionADT ParenthesizedTerm(scannerADT scanner)
{
    expressionADT inner;
    string token;

    inner = ReadE(scanner, 0);
    token = ReadToken(scanner);
    if (token[0] != ')') Error("Missing ) in the expression");
    return (inner);
}
