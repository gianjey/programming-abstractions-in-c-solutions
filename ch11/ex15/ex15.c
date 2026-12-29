/*
 * File: ex15.c
 * -----------
 * Chapter 11, exercise 15.  This program is an interactive test
 * program for the symbol table package.  It reads commands from
 * the user and executes them on a symbol table whose values are
 * strings:
 *
 *     enter key = value    Bind the key to the value
 *     lookup key           Show the value bound to the key
 *     list                 Show every key with its value
 *     clear                Empty the table
 *     help                 Show the list of commands
 *     quit                 Leave the program
 *
 * Each line is divided into tokens by the scanner abstraction, so
 * keys and values are single tokens (a run of letters and digits,
 * or one punctuation character).  The commands are dispatched
 * through a second symbol table, as proposed in the section on
 * command dispatch tables: every command is implemented by a
 * function of its own, and the table maps each command name to a
 * record that holds a pointer to that function.  In this program
 * the records are the elements of a constant array that describes
 * the commands, which also supplies the text displayed by help.
 *
 * The symbol table, iterator and scanner packages are in ../lib.
 */

#include <stdio.h>
#include "genlib.h"
#include "strlib.h"
#include "simpio.h"
#include "symtab.h"
#include "iterator.h"
#include "scanadt.h"

/*
 * Type: commandFnT
 * ----------------
 * The class of functions that implement commands.
 */

typedef void (*commandFnT)(void);

/*
 * Type: commandT
 * --------------
 * The description of one command: its name, the function that
 * carries it out, and the two columns of its line in the list
 * displayed by help (how to type it and what it does).  The
 * command table stores the address of one of these records for
 * each name; a record is a data object, so its address can be kept
 * in a void * (which the C standard does not guarantee for the
 * address of a function).
 */

typedef struct {
    string name;
    commandFnT run;
    string syntax;
    string effect;
} commandT;

/*
 * Private variables
 * -----------------
 * commandTable -- Maps each command name to its commandT record
 * symbolTable  -- The table that the commands operate on
 * scanner      -- Scanner holding the rest of the current line
 * quitFlag     -- Set by the quit command to stop the main loop
 */

static symtabADT commandTable;
static symtabADT symbolTable;
static scannerADT scanner;
static bool quitFlag;

/* Private function prototypes */

static void EnterCmd(void);
static void LookupCmd(void);
static void ListCmd(void);
static void ClearCmd(void);
static void HelpCmd(void);
static void QuitCmd(void);
static void BuildCommandTable(void);
static void Dispatch(string name);
static bool EndOfCommand(void);
static void FreeValues(symtabADT table);
static void FreeValue(string key, void *value, void *clientData);

/*
 * Private constant: commands
 * --------------------------
 * The commands of the program, in the order in which help lists
 * them.  A new command needs a function and a line in this array.
 */

static commandT commands[] = {
    { "enter", EnterCmd, "enter key = value", "Bind the key to the value." },
    { "lookup", LookupCmd, "lookup key", "Show the value bound to the key." },
    { "list", ListCmd, "list", "Show every key with its value." },
    { "clear", ClearCmd, "clear", "Empty the table." },
    { "help", HelpCmd, "help", "Show this list of commands." },
    { "quit", QuitCmd, "quit", "Leave the program." }
};

#define NCommands ((int) (sizeof commands / sizeof commands[0]))

/* Main program */

int main(void)
{
    string line;

    BuildCommandTable();
    symbolTable = NewSymbolTable();
    scanner = NewScanner();
    SetScannerSpaceOption(scanner, IgnoreSpaces);
    printf("Symbol table test program.  Type help for a list of commands.\n");
    quitFlag = FALSE;
    while (!quitFlag) {
        printf("> ");
        line = GetLine();
        if (line == NULL) break;
        SetScannerString(scanner, line);
        if (MoreTokensExist(scanner)) {
            Dispatch(ReadToken(scanner));
        }
        FreeBlock(line);
    }
    return (0);
}

/* Command table functions */

/*
 * Function: BuildCommandTable
 * Usage: BuildCommandTable();
 * ---------------------------
 * Creates the command table and enters every element of the
 * commands array under its name.
 */

static void BuildCommandTable(void)
{
    int i;

    commandTable = NewSymbolTable();
    for (i = 0; i < NCommands; i++) {
        Enter(commandTable, commands[i].name, &commands[i]);
    }
}

/*
 * Function: Dispatch
 * Usage: Dispatch(name);
 * ----------------------
 * Finds the command called name (in any mixture of upper and lower
 * case) in the command table and calls its function, which reads
 * the arguments it needs from the scanner.  A name that is not in
 * the table is reported to the user.
 */

static void Dispatch(string name)
{
    commandT *command;

    command = Lookup(commandTable, ConvertToLowerCase(name));
    if (command != UNDEFINED) {
        command->run();
    } else {
        printf("Unknown command: %s\n", name);
    }
}

/* Command functions */

/*
 * Function: EnterCmd
 * ------------------
 * Implements "enter key = value".
 */

static void EnterCmd(void)
{
    string key, value, oldValue;

    key = ReadToken(scanner);
    if (StringEqual(key, "") || !StringEqual(ReadToken(scanner), "=")) {
        printf("Usage: enter key = value\n");
        return;
    }
    value = ReadToken(scanner);
    if (StringEqual(value, "") || !EndOfCommand()) {
        printf("Usage: enter key = value (the value is a single token)\n");
        return;
    }
    oldValue = Lookup(symbolTable, key);
    if (oldValue != UNDEFINED) FreeBlock(oldValue);
    Enter(symbolTable, key, value);
}

/*
 * Function: LookupCmd
 * -------------------
 * Implements "lookup key".
 */

static void LookupCmd(void)
{
    string key, value;

    key = ReadToken(scanner);
    if (StringEqual(key, "") || !EndOfCommand()) {
        printf("Usage: lookup key\n");
        return;
    }
    value = Lookup(symbolTable, key);
    if (value == UNDEFINED) {
        printf("%s is undefined\n", key);
    } else {
        printf("%s = %s\n", key, value);
    }
}

/*
 * Function: ListCmd
 * -----------------
 * Implements "list".  The pairs are displayed in the order of
 * their keys, which is the order in which the iterator delivers
 * them.
 */

static void ListCmd(void)
{
    iteratorADT iterator;
    string key;
    int count;

    if (!EndOfCommand()) {
        printf("Usage: list\n");
        return;
    }
    count = 0;
    iterator = NewIterator(symbolTable);
    while (StepIterator(iterator, &key)) {
        printf("%s = %s\n", key, (string) Lookup(symbolTable, key));
        count++;
    }
    FreeIterator(iterator);
    if (count == 0) printf("The table is empty\n");
}

/*
 * Function: ClearCmd
 * ------------------
 * Implements "clear" by discarding the table and creating a new
 * one.
 */

static void ClearCmd(void)
{
    if (!EndOfCommand()) {
        printf("Usage: clear\n");
        return;
    }
    FreeValues(symbolTable);
    FreeSymbolTable(symbolTable);
    symbolTable = NewSymbolTable();
}

/*
 * Function: HelpCmd
 * -----------------
 * Implements "help": displays one line for each element of the
 * commands array.
 */

static void HelpCmd(void)
{
    int i;

    printf("Commands:\n");
    for (i = 0; i < NCommands; i++) {
        printf("  %-20s%s\n", commands[i].syntax, commands[i].effect);
    }
}

/*
 * Function: QuitCmd
 * -----------------
 * Implements "quit".
 */

static void QuitCmd(void)
{
    quitFlag = TRUE;
}

/* Utility functions */

/*
 * Function: EndOfCommand
 * Usage: if (!EndOfCommand()) . . .
 * ---------------------------------
 * Returns TRUE if the scanner has no more tokens, which means that
 * the command line has no unexpected extra text.
 */

static bool EndOfCommand(void)
{
    return (!MoreTokensExist(scanner));
}

/*
 * Functions: FreeValues, FreeValue
 * Usage: FreeValues(table);
 * --------------------------------
 * FreeValues releases the strings stored as values in the table by
 * mapping the callback function FreeValue over it.
 */

static void FreeValues(symtabADT table)
{
    MapSymbolTable(FreeValue, table, NULL);
}

static void FreeValue(string key, void *value, void *clientData)
{
    FreeBlock(value);
}
