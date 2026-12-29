/*
 * File: symtab.h
 * --------------
 * Support module for the Chapter 16 solutions.  The interface follows
 * the symbol table interface of Chapter 11 of the book: a symbol
 * table associates string keys with values of type void *.  As in
 * Chapter 15, a symbol table is also a collection type whose iterator
 * returns the keys in alphabetical order.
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
 * The class of functions that MapSymbolTable can call.
 */

typedef void (*symtabFnT)(string key, void *value, void *clientData);

/*
 * Functions: NewSymbolTable, FreeSymbolTable
 * ------------------------------------------
 * These functions create an empty table and free a table.
 */

symtabADT NewSymbolTable(void);
void FreeSymbolTable(symtabADT table);

/*
 * Functions: Enter, Lookup
 * Usage: Enter(table, key, value);
 *        value = Lookup(table, key);
 * ----------------------------------
 * Enter associates key with value, replacing any earlier value.
 * Lookup returns the value associated with key, or the constant
 * UNDEFINED if the key is not in the table.
 */

void Enter(symtabADT table, string key, void *value);
void *Lookup(symtabADT table, string key);

/*
 * Function: MapSymbolTable
 * Usage: MapSymbolTable(fn, table, clientData);
 * ---------------------------------------------
 * Calls fn(key, value, clientData) for every entry, in no
 * particular order.
 */

void MapSymbolTable(symtabFnT fn, symtabADT table, void *clientData);

#endif
