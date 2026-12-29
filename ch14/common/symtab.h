/*
 * File: symtab.h
 * --------------
 * Symbol table used by the programs of chapter 14.  The interface
 * follows the symbol table abstraction of the book (chapter 11);
 * the implementation in symtab.c was written for this repository.
 * A symbol table associates a string key with a value of type
 * void *.
 */

#ifndef _symtab_h
#define _symtab_h

#include "genlib.h"

/*
 * Type: symtabADT
 * ---------------
 * Abstract type of a symbol table.
 */

typedef struct symtabCDT *symtabADT;

/*
 * Type: symtabFnT
 * ---------------
 * Type of the functions that MapSymbolTable can call.
 */

typedef void (*symtabFnT)(string key, void *value, void *clientData);

/*
 * Functions: NewSymbolTable, FreeSymbolTable
 * Usage: table = NewSymbolTable();
 *        FreeSymbolTable(table);
 * ------------------------------------------
 * These functions allocate an empty table and free a table.
 * The values stored in the table are not freed.
 */

symtabADT NewSymbolTable(void);
void FreeSymbolTable(symtabADT table);

/*
 * Function: Enter
 * Usage: Enter(table, key, value);
 * --------------------------------
 * This function associates key with value, replacing any
 * previous value of the same key.
 */

void Enter(symtabADT table, string key, void *value);

/*
 * Function: Lookup
 * Usage: value = Lookup(table, key);
 * ----------------------------------
 * This function returns the value associated with key, or the
 * constant UNDEFINED if the key is not in the table.
 */

void *Lookup(symtabADT table, string key);

/*
 * Function: MapSymbolTable
 * Usage: MapSymbolTable(fn, table, clientData);
 * ---------------------------------------------
 * This function calls fn(key, value, clientData) for every
 * entry of the table, in no particular order.
 */

void MapSymbolTable(symtabFnT fn, symtabADT table, void *clientData);

#endif
