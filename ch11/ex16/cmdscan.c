/*
 * File: cmdscan.c
 * ---------------
 * Chapter 11, exercise 16.  This file implements the cmdscan.h
 * interface.  The commands are kept in a symbol table that maps
 * each command name (in lower case) to a record holding the
 * pointer to the callback function and the help text; a scanner
 * divides each command line into tokens.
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
#include "cmdscan.h"

/*
 * Type: cmdRecordT
 * ----------------
 * What the package knows about one command: the callback function
 * that carries it out and a private copy of its help text (NULL
 * for a command that help does not list).  The command table
 * stores a pointer to one of these records under each name.
 */

typedef struct {
    cmdFnT action;
    string helpText;
} *cmdRecordT;

/*
 * Type: cmdScannerCDT
 * -------------------
 * commandTable -- Maps command names to cmdRecordT records
 * scanner      -- Scanner positioned after the command name
 * name, line   -- Command name and full text of the current line
 * data         -- The pointer stored by SetCommandData
 * undefinedFn  -- Function for undefined commands, or NULL
 * quit         -- Set by QuitCommand, tested by CommandLoop
 */

struct cmdScannerCDT {
    symtabADT commandTable;
    scannerADT scanner;
    string name;
    string line;
    void *data;
    cmdFnT undefinedFn;
    bool quit;
};

/* Private function prototypes */

static void FreeEntry(string key, void *value, void *clientData);

/* Exported entries */

cmdScannerADT NewCommandScanner(void)
{
    cmdScannerADT cs;

    cs = New(cmdScannerADT);
    cs->commandTable = NewSymbolTable();
    cs->scanner = NewScanner();
    SetScannerSpaceOption(cs->scanner, IgnoreSpaces);
    cs->name = cs->line = "";
    cs->data = NULL;
    cs->undefinedFn = NULL;
    cs->quit = FALSE;
    return (cs);
}

void FreeCommandScanner(cmdScannerADT cs)
{
    MapSymbolTable(FreeEntry, cs->commandTable, NULL);
    FreeSymbolTable(cs->commandTable);
    FreeScanner(cs->scanner);
    FreeBlock(cs);
}

void DefineCommand(cmdScannerADT cs, string cmd, cmdFnT fn, string helpText)
{
    cmdRecordT entry;
    scannerADT scanner;
    string key, token;
    bool ok;

    if (fn == NULL) Error("DefineCommand: NULL command function");
    scanner = NewScanner();
    SetScannerSpaceOption(scanner, IgnoreSpaces);
    SetScannerString(scanner, cmd);
    token = ReadToken(scanner);
    ok = StringEqual(token, cmd) && !StringEqual(cmd, "");
    FreeBlock(token);
    FreeScanner(scanner);
    if (!ok) Error("DefineCommand: \"%s\" is not a single token", cmd);
    key = ConvertToLowerCase(cmd);
    entry = Lookup(cs->commandTable, key);
    if (entry == UNDEFINED) {
        entry = New(cmdRecordT);
        Enter(cs->commandTable, key, entry);
    } else if (entry->helpText != NULL) {
        FreeBlock(entry->helpText);
    }
    entry->action = fn;
    entry->helpText = (helpText == NULL) ? NULL : CopyString(helpText);
    FreeBlock(key);
}

bool IsCommandDefined(cmdScannerADT cs, string cmd)
{
    string key;
    bool result;

    key = ConvertToLowerCase(cmd);
    result = (Lookup(cs->commandTable, key) != UNDEFINED);
    FreeBlock(key);
    return (result);
}

void SetCommandData(cmdScannerADT cs, void *data)
{
    cs->data = data;
}

void *GetCommandData(cmdScannerADT cs)
{
    return (cs->data);
}

void SetUndefinedCommandFn(cmdScannerADT cs, cmdFnT fn)
{
    cs->undefinedFn = fn;
}

/*
 * Implementation notes: ExecuteCommand
 * ------------------------------------
 * A command function may call ExecuteCommand itself (to run a
 * script, for example).  For that reason the function works with a
 * scanner of its own for each line and saves the state of the line
 * that was being executed, restoring it before it returns.
 */

bool ExecuteCommand(cmdScannerADT cs, string line)
{
    scannerADT savedScanner;
    string savedName, savedLine, key;
    cmdRecordT entry;
    bool defined;

    savedScanner = cs->scanner;
    savedName = cs->name;
    savedLine = cs->line;
    cs->scanner = NewScanner();
    SetScannerSpaceOption(cs->scanner, IgnoreSpaces);
    SetScannerString(cs->scanner, line);
    cs->line = line;
    defined = TRUE;
    if (MoreTokensExist(cs->scanner)) {
        cs->name = ReadToken(cs->scanner);
        key = ConvertToLowerCase(cs->name);
        entry = Lookup(cs->commandTable, key);
        FreeBlock(key);
        if (entry != UNDEFINED) {
            entry->action(cs);
        } else {
            defined = FALSE;
            if (cs->undefinedFn != NULL) {
                cs->undefinedFn(cs);
            } else {
                printf("Unknown command: %s\n", cs->name);
            }
        }
        FreeBlock(cs->name);
    }
    FreeScanner(cs->scanner);
    cs->scanner = savedScanner;
    cs->name = savedName;
    cs->line = savedLine;
    return (defined);
}

void CommandLoop(cmdScannerADT cs, string prompt)
{
    string line;

    cs->quit = FALSE;
    while (!cs->quit) {
        printf("%s", prompt);
        line = GetLine();
        if (line == NULL) break;
        ExecuteCommand(cs, line);
        FreeBlock(line);
    }
    cs->quit = FALSE;
}

string ReadCommandToken(cmdScannerADT cs)
{
    return (ReadToken(cs->scanner));
}

bool MoreCommandTokensExist(cmdScannerADT cs)
{
    return (MoreTokensExist(cs->scanner));
}

string GetCommandName(cmdScannerADT cs)
{
    return (cs->name);
}

string GetCommandLine(cmdScannerADT cs)
{
    return (cs->line);
}

void QuitCommand(cmdScannerADT cs)
{
    cs->quit = TRUE;
}

void HelpCommand(cmdScannerADT cs)
{
    iteratorADT iterator;
    cmdRecordT entry;
    string key;

    iterator = NewIterator(cs->commandTable);
    while (StepIterator(iterator, &key)) {
        entry = Lookup(cs->commandTable, key);
        if (entry->helpText != NULL) printf("  %s\n", entry->helpText);
    }
    FreeIterator(iterator);
}

/* Private functions */

/*
 * Function: FreeEntry
 * -------------------
 * Callback for MapSymbolTable that frees one command record.
 */

static void FreeEntry(string key, void *value, void *clientData)
{
    cmdRecordT entry = value;

    if (entry->helpText != NULL) FreeBlock(entry->helpText);
    FreeBlock(entry);
}
