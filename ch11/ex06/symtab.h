/*
 * File: symtab.h
 * --------------
 * Chapter 11, exercise 6.  Symbol table abstraction: a table that
 * associates string keys with values of type void *.  The interface
 * follows the final symtab.h interface presented in Chapter 11 of
 * the book (same type and function names), extended with
 * DisplayHashTableStatistics (from exercise 3), which makes the
 * growth of the table visible.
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
 * Function: DisplayHashTableStatistics
 * Usage: DisplayHashTableStatistics(table);
 * -----------------------------------------
 * Displays the number of buckets and of entries of the hash table
 * and the mean and the standard deviation of the lengths of its
 * bucket chains, together with the shortest and longest length.
 */

void DisplayHashTableStatistics(symtabADT table);

#endif
