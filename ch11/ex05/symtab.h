/*
 * File: symtab.h
 * --------------
 * Chapter 11, exercise 5.  Symbol table abstraction: a table that
 * associates string keys with values of type void *.  The interface
 * follows the final symtab.h interface presented in Chapter 11 of
 * the book (same type and function names), extended with
 * InsertSymbol and DeleteSymbol.
 */

#ifndef _symtab_h
#define _symtab_h

#include "genlib.h"

/*
 * Type: symtabADT
 * ---------------
 * The abstract type of a symbol table.
 */

typedef struct symtabCDT *symtabADT;

/*
 * Type: symtabFnT
 * ---------------
 * The class of callback functions accepted by MapSymbolTable.
 */

typedef void (*symtabFnT)(string key, void *value, void *clientData);

/*
 * Function: NewSymbolTable
 * Usage: table = NewSymbolTable();
 * --------------------------------
 * Creates an empty symbol table.
 */

symtabADT NewSymbolTable(void);

/*
 * Function: FreeSymbolTable
 * Usage: FreeSymbolTable(table);
 * ------------------------------
 * Releases the storage used by the table (not the client's values).
 */

void FreeSymbolTable(symtabADT table);

/*
 * Function: Enter
 * Usage: Enter(table, key, value);
 * --------------------------------
 * Binds key to value, replacing any earlier binding of key.
 */

void Enter(symtabADT table, string key, void *value);

/*
 * Function: Lookup
 * Usage: value = Lookup(table, key);
 * ----------------------------------
 * Returns the value bound to key, or UNDEFINED if there is none.
 */

void *Lookup(symtabADT table, string key);

/*
 * Function: MapSymbolTable
 * Usage: MapSymbolTable(fn, table, clientData);
 * ---------------------------------------------
 * Calls fn(key, value, clientData) once for every entry in the
 * table, in an unspecified order.
 */

void MapSymbolTable(symtabFnT fn, symtabADT table, void *clientData);

/*
 * Function: InsertSymbol
 * Usage: InsertSymbol(table, key, value);
 * ---------------------------------------
 * Adds a new definition of key that hides, without destroying it,
 * any definition the key already has.  Lookup and Enter then see
 * only the new definition, until DeleteSymbol removes it and brings
 * the hidden one back.
 */

void InsertSymbol(symtabADT table, string key, void *value);

/*
 * Function: DeleteSymbol
 * Usage: DeleteSymbol(table, key);
 * --------------------------------
 * Removes the most recent definition of key.  If earlier ones were
 * hidden by InsertSymbol, the latest of them becomes visible again;
 * otherwise the key becomes undefined.  If the key is not in the
 * table, the call has no effect.
 */

void DeleteSymbol(symtabADT table, string key);

#endif
