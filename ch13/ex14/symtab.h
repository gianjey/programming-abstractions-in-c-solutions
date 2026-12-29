/*
 * File: symtab.h
 * --------------
 * Chapter 13, programming exercise 14.
 *
 * This file is the interface to the symbol table abstraction of
 * Chapter 11.  The types and the prototypes are those of the
 * book's symtab.h, including the mapping function; DeleteSymbol
 * is the addition suggested by the exercise.  The comments are
 * new.
 */

#ifndef _symtab_h
#define _symtab_h

#include "genlib.h"

/*
 * Type: symtabADT
 * ---------------
 * This is the abstract type for a symbol table, which associates
 * string keys with values of type void *.
 */

typedef struct symtabCDT *symtabADT;

/*
 * Type: symtabFnT
 * ---------------
 * This is the type of the functions that MapSymbolTable can
 * apply to the entries of a table.
 */

typedef void (*symtabFnT)(string key, void *value, void *clientData);

/*
 * Function: NewSymbolTable
 * Usage: table = NewSymbolTable();
 * --------------------------------
 * This function creates an empty symbol table.
 */

symtabADT NewSymbolTable(void);

/*
 * Function: FreeSymbolTable
 * Usage: FreeSymbolTable(table);
 * ------------------------------
 * This function frees the table and its copies of the keys.  The
 * values belong to the client and are not freed.
 */

void FreeSymbolTable(symtabADT table);

/*
 * Function: Enter
 * Usage: Enter(table, key, value);
 * --------------------------------
 * This function associates key with value, replacing any value
 * previously entered for the same key.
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
 * Function: DeleteSymbol
 * Usage: DeleteSymbol(table, key);
 * --------------------------------
 * This function removes key and its value from the table.  If
 * the key is not in the table, the function does nothing.
 */

void DeleteSymbol(symtabADT table, string key);

/*
 * Function: MapSymbolTable
 * Usage: MapSymbolTable(fn, table, clientData);
 * ---------------------------------------------
 * This function calls fn(key, value, clientData) for every entry
 * in the table.  In this implementation the entries are always
 * processed in increasing order of their keys.
 */

void MapSymbolTable(symtabFnT fn, symtabADT table, void *clientData);

#endif
