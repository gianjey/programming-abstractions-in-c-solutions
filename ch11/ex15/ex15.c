/*
 * File: ex15.c
 * -----------
 * Chapter 11, exercise 15.  This program is an interactive test
 * program for the symbol table package.  It reads commands from
 * the user and executes them on a symbol table whose values are
 * strings:
 *
 *     enter key = value    Enter a new value for the key
 *     lookup key           Look up and display the value of the key
 *     list                 Display all the key/value pairs
 *     clear                Eliminate all entries
 *     help                 Display the list of commands
 *     quit                 Exit from the program
 *
 * Each line is divided into tokens by the scanner abstraction, so
 * keys and values are single tokens (a run of letters and digits,
 * or one punctuation character).  The commands are dispatched
 * through a second symbol table that maps each command name to a
 * record holding a pointer to the function that implements it, the
 * technique described in the section on command dispatch tables.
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
 * Type: commandEntryT
 * -------------------
 * The value stored in the command table for each command name.
 * The function pointer is wrapped in a structure because ANSI C
 * does not allow a function pointer to be stored as a void *.
 */

typedef struct {
    commandFnT fn;
} *commandEntryT;

/*
 * Private variables
 * -----------------
 * commandTable -- Maps command names to commandEntryT records
 * symbolTable  -- The table that the commands operate on
 * scanner      -- Scanner holding the rest of the current line
 * quitFlag     -- Set by the quit command to stop the main loop
 */

static symtabADT commandTable;
static symtabADT symbolTable;
static scannerADT scanner;
static bool quitFlag;

/* Private function prototypes */

static void InitCommandTable(void);
static void DefineCommand(string cmd, commandFnT fn);
static void ExecuteCommand(string cmd);
static void EnterCmd(void);
static void LookupCmd(void);
static void ListCmd(void);
static void ClearCmd(void);
static void HelpCmd(void);
static void QuitCmd(void);
static bool EndOfCommand(void);
static void FreeValues(symtabADT table);
static void FreeValue(string key, void *value, void *clientData);

/* Main program */

int main(void)
{
    string line;

    InitCommandTable();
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
            ExecuteCommand(ReadToken(scanner));
        }
        FreeBlock(line);
    }
    return (0);
}

/* Command table functions */

/*
 * Function: InitCommandTable
 * Usage: InitCommandTable();
 * --------------------------
 * Creates the command table and defines the commands.
 */

static void InitCommandTable(void)
{
    commandTable = NewSymbolTable();
    DefineCommand("enter", EnterCmd);
    DefineCommand("lookup", LookupCmd);
    DefineCommand("list", ListCmd);
    DefineCommand("clear", ClearCmd);
    DefineCommand("help", HelpCmd);
    DefineCommand("quit", QuitCmd);
}

/*
 * Function: DefineCommand
 * Usage: DefineCommand(cmd, fn);
 * ------------------------------
 * Associates the command name cmd with the function fn.
 */

static void DefineCommand(string cmd, commandFnT fn)
{
    commandEntryT entry;

    entry = New(commandEntryT);
    entry->fn = fn;
    Enter(commandTable, cmd, entry);
}

/*
 * Function: ExecuteCommand
 * Usage: ExecuteCommand(cmd);
 * ---------------------------
 * Looks the command name up in the command table and calls the
 * corresponding function, which reads any arguments it needs from
 * the scanner.  Command names are not case sensitive.
 */

static void ExecuteCommand(string cmd)
{
    commandEntryT entry;

    entry = Lookup(commandTable, ConvertToLowerCase(cmd));
    if (entry == UNDEFINED) {
        printf("Undefined command: %s\n", cmd);
        return;
    }
    entry->fn();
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
 * Implements "help".
 */

static void HelpCmd(void)
{
    printf("Commands:\n");
    printf("  enter key = value   Enter a new value for the specified key.\n");
    printf("  lookup key          Look up and display the value of the key.\n");
    printf("  list                Display all the key/value pairs.\n");
    printf("  clear               Eliminate all entries.\n");
    printf("  help                Display this list of commands.\n");
    printf("  quit                Exit from the program.\n");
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
