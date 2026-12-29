/*
 * File: symtab.h
 * --------------
 * This interface exports a symbol table, a structure that
 * associates string keys with values.  It follows the symtab.h
 * interface of Chapter 11 of the book.  In this version
 * (Chapter 15, exercise 8) a symbol table is a collection type:
 * its keys can be visited, in alphabetical order, with the
 * polymorphic iterator of iterator.h, the same one that works
 * for sets:
 *
 *     iterator = NewIterator(table);
 *     while (StepIterator(iterator, &key)) {
 *         . . . body of the loop, which uses the string key . . .
 *     }
 *     FreeIterator(iterator);
 */

#ifndef _symtab_h
#define _symtab_h

#include "genlib.h"

/*
 * Type: symtabADT
 * ---------------
 * This is the abstract type of a symbol table.
 */

typedef struct symtabCDT *symtabADT;

/*
 * Type: symtabFnT
 * ---------------
 * This is the class of functions that MapSymbolTable can apply
 * to the entries of a table.
 */

typedef void (*symtabFnT)(string key, void *value, void *clientData);

/*
 * Functions: NewSymbolTable, FreeSymbolTable
 * Usage: table = NewSymbolTable();
 *        FreeSymbolTable(table);
 * ------------------------------------------
 * These functions create an empty table and free a table.  The
 * values stored in the table are not freed.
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
