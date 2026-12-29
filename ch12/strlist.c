/*
 * File: strlist.c
 * ---------------
 * Chapter 12 -- exercise 2 (GetList) and helper for exercises 1 to 6.
 * This file implements the strlist.h interface.  Both functions are
 * written as clients of list.h and both are recursive at their core.
 */

#include <stdio.h>
#include "genlib.h"
#include "simpio.h"
#include "strlib.h"
#include "list.h"
#include "scanadt.h"
#include "strlist.h"

/* Private function prototypes */

static listADT ReadListElements(scannerADT scanner);
static void ShowElements(listADT list, string before);

/* Exported entries */

/*
 * Implementation notes: GetList
 * -----------------------------
 * GetList checks the opening parenthesis and then lets the recursive
 * function ReadListElements read everything up to and including the
 * closing one.  Nothing may follow the closing parenthesis.
 */

listADT GetList(void)
{
    scannerADT scanner;
    string line, token;
    listADT list;

    line = GetLine();
    scanner = NewScanner();
    SetScannerSpaceOption(scanner, IgnoreSpaces);
    SetScannerString(scanner, line);
    token = ReadToken(scanner);
    if (!StringEqual(token, "(")) {
        Error("GetList: a list must begin with a left parenthesis");
    }
    list = ReadListElements(scanner);
    if (MoreTokensExist(scanner)) {
        Error("GetList: unexpected text after the right parenthesis");
    }
    FreeScanner(scanner);
    FreeBlock(line);
    return (list);
}

/*
 * Implementation notes: DisplayStringList
 * ---------------------------------------
 * The first element is written right after the parenthesis and
 * each of the others after a space; ShowElements takes the text
 * that goes before an element as its second argument.
 */

void DisplayStringList(listADT list)
{
    putchar('(');
    ShowElements(list, "");
    puts(")");
}

/* Private functions */

/*
 * Function: ReadListElements
 * Usage: list = ReadListElements(scanner);
 * ----------------------------------------
 * Reads the rest of a list from the scanner.  If the next token is
 * the right parenthesis, the rest of the list is empty.  Otherwise
 * the token is the head of the list and the tail is whatever a
 * recursive call reads after it.
 */

static listADT ReadListElements(scannerADT scanner)
{
    string token;

    if (!MoreTokensExist(scanner)) {
        Error("GetList: missing right parenthesis");
    }
    token = ReadToken(scanner);
    if (StringEqual(token, ")")) return (NULL);
    if (StringEqual(token, "(")) {
        Error("GetList: nested lists are not allowed");
    }
    return (ListCons(token, ReadListElements(scanner)));
}

/*
 * Function: ShowElements
 * Usage: ShowElements(list, before);
 * ----------------------------------
 * Writes the elements of a list of strings on one line.  The string
 * before is written in front of the first of them and a space in
 * front of every later one, which the recursive call sees as the
 * first element of the tail.
 */

static void ShowElements(listADT list, string before)
{
    if (list == NULL) return;
    printf("%s%s", before, (string) ListHead(list));
    ShowElements(ListTail(list), " ");
}
