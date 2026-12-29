/*
 * File: symtab.h
 * --------------
 * Chapter 11, exercise 8.  Symbol table abstraction: a table that
 * associates string keys with values of type void *.  The interface
 * follows the final symtab.h interface presented in Chapter 11 of
 * the book (same type and function names), extended with
 * CopySymbolTable.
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
 * Function: CopySymbolTable
 * Usage: newTable = CopySymbolTable(oldTable);
 * --------------------------------------------
 * Creates a new symbol table that holds the same key/value pairs
 * as oldTable.  The two tables are independent: entering keys in
 * one, or freeing it, does not affect the other.  The values are
 * the client's pointers and are copied as pointers; the data they
 * point to is shared by the two tables.
 */

symtabADT CopySymbolTable(symtabADT oldTable);

#endif
