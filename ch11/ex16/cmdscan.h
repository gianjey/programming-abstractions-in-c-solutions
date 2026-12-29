/*
 * File: cmdscan.h
 * ---------------
 * Chapter 11, exercise 16.  This interface exports a general
 * command scanner: an abstraction that reads command lines, finds
 * the command named by the first token of each line and calls the
 * callback function that the client has associated with that
 * command.  A client builds a command-driven program in three
 * steps:
 *
 *     cs = NewCommandScanner();
 *     DefineCommand(cs, "name", NameCmd, "name arg  What it does");
 *     . . . one call for each command . . .
 *     CommandLoop(cs, "> ");
 *
 * Design decisions:
 *
 * o  The command scanner is an abstract type, so that a program
 *    can have several independent sets of commands (for example,
 *    one for each mode of the application).
 *
 * o  A command function receives the command scanner as its only
 *    argument.  Through it the function can read the arguments
 *    that follow the command name, token by token, and can reach
 *    the data of the application, which the client registers once
 *    with SetCommandData.  This plays the role of the clientData
 *    argument of mapping functions and makes global variables
 *    unnecessary.
 *
 * o  Each command is defined together with a line of help text, so
 *    that the package can provide a ready-made help command that
 *    never gets out of step with the commands actually defined.
 *    Ready-made functions are exported for the two commands that
 *    nearly every program needs (HelpCommand and QuitCommand); the
 *    client decides under which names, if any, to define them.
 *
 * o  Command names are not case sensitive.
 *
 * o  Besides the loop that reads from the console, the interface
 *    exports the operation that executes a single line, for clients
 *    that get their commands from somewhere else (a file, a script,
 *    a command given as argument to another command).
 */

#ifndef _cmdscan_h
#define _cmdscan_h

#include "genlib.h"

/*
 * Type: cmdScannerADT
 * -------------------
 * The abstract type of a command scanner.
 */

typedef struct cmdScannerCDT *cmdScannerADT;

/*
 * Type: cmdFnT
 * ------------
 * The class of callback functions that implement commands.
 */

typedef void (*cmdFnT)(cmdScannerADT cs);

/*
 * Functions: NewCommandScanner, FreeCommandScanner
 * Usage: cs = NewCommandScanner();
 *        FreeCommandScanner(cs);
 * ------------------------------------------------
 * These functions create a command scanner with no commands and
 * release the storage of one that is no longer needed.
 */

cmdScannerADT NewCommandScanner(void);
void FreeCommandScanner(cmdScannerADT cs);

/*
 * Function: DefineCommand
 * Usage: DefineCommand(cs, cmd, fn, helpText);
 * --------------------------------------------
 * Associates the command name cmd with the callback function fn.
 * The name must be a single token as defined by the scanner
 * abstraction: a run of letters and digits or one other character
 * (which allows commands such as "?" or "+").  Defining a name
 * again replaces its previous definition.  The helpText string is
 * the line that HelpCommand displays for the command; if it is
 * NULL the command works but is not listed.
 */

void DefineCommand(cmdScannerADT cs, string cmd, cmdFnT fn, string helpText);

/*
 * Function: IsCommandDefined
 * Usage: if (IsCommandDefined(cs, cmd)) . . .
 * -------------------------------------------
 * Returns TRUE if cmd is the name of a command.
 */

bool IsCommandDefined(cmdScannerADT cs, string cmd);

/*
 * Functions: SetCommandData, GetCommandData
 * Usage: SetCommandData(cs, data);
 *        data = GetCommandData(cs);
 * -----------------------------------------
 * SetCommandData stores in the command scanner a pointer supplied
 * by the client, typically the address of the data structure that
 * the commands work on; the package does not interpret it.
 * GetCommandData returns the pointer (NULL if none was stored) and
 * is normally called by the command functions.
 */

void SetCommandData(cmdScannerADT cs, void *data);
void *GetCommandData(cmdScannerADT cs);

/*
 * Function: SetUndefinedCommandFn
 * Usage: SetUndefinedCommandFn(cs, fn);
 * -------------------------------------
 * Tells the package to call fn when a line starts with a token
 * that is not a command name.  Inside fn, GetCommandName returns
 * the offending token and the scanner functions deliver the rest
 * of the line.  If fn is NULL, which is the initial state, the
 * package displays the message "Undefined command: xxx".
 */

void SetUndefinedCommandFn(cmdScannerADT cs, cmdFnT fn);

/*
 * Function: ExecuteCommand
 * Usage: ok = ExecuteCommand(cs, line);
 * -------------------------------------
 * Executes one command line.  The first token is the command name
 * and the rest of the line is available to the command function.
 * The function returns TRUE if the line named a defined command
 * and FALSE if the command was undefined; an empty line does
 * nothing and returns TRUE.  Command functions may themselves
 * call ExecuteCommand.
 */

bool ExecuteCommand(cmdScannerADT cs, string line);

/*
 * Function: CommandLoop
 * Usage: CommandLoop(cs, prompt);
 * -------------------------------
 * Repeatedly displays the prompt, reads a line from the console
 * and executes it, until a command function calls QuitCommand or
 * the input reaches its end.
 */

void CommandLoop(cmdScannerADT cs, string prompt);

/*
 * Functions: ReadCommandToken, MoreCommandTokensExist
 * Usage: token = ReadCommandToken(cs);
 *        if (MoreCommandTokensExist(cs)) . . .
 * ---------------------------------------------------
 * These functions give a command function access to its arguments.
 * ReadCommandToken returns the next token of the current command
 * line after the command name (skipping white space), or the empty
 * string when the line is exhausted.  MoreCommandTokensExist tells
 * whether any tokens are left.
 */

string ReadCommandToken(cmdScannerADT cs);
bool MoreCommandTokensExist(cmdScannerADT cs);

/*
 * Functions: GetCommandName, GetCommandLine
 * Usage: name = GetCommandName(cs);
 *        line = GetCommandLine(cs);
 * -----------------------------------------
 * GetCommandName returns the name of the command being executed,
 * as the user typed it, and GetCommandLine the complete text of
 * the line.  The strings belong to the package and remain valid
 * until the command function returns.
 */

string GetCommandName(cmdScannerADT cs);
string GetCommandLine(cmdScannerADT cs);

/*
 * Function: QuitCommand
 * Usage: DefineCommand(cs, "quit", QuitCommand, "quit  Exit");
 *        QuitCommand(cs);
 * ------------------------------------------------------------
 * Makes the innermost active CommandLoop return when the current
 * command is finished.  The function belongs to the class cmdFnT,
 * so it can be defined directly as a command or be called by a
 * client function that needs to do something else before leaving.
 */

void QuitCommand(cmdScannerADT cs);

/*
 * Function: HelpCommand
 * Usage: DefineCommand(cs, "help", HelpCommand, "help  List commands");
 *        HelpCommand(cs);
 * ---------------------------------------------------------------------
 * Displays the help text of every command, in alphabetical order
 * of the command names.  Like QuitCommand, this function can be
 * defined directly as a command.
 */

void HelpCommand(cmdScannerADT cs);

#endif
