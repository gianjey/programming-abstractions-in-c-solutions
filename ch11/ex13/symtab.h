/*
 * File: symtab.h
 * --------------
 * Chapter 11, exercise 13.  A more general symbol table, in which
 * a key is an arbitrary pointer (void *) instead of a string.  The
 * names of the types and functions are those of the symtab.h
 * interface of Chapter 11 of the book; the new function
 * SetCompareAndHashFunctions lets the client tell the package how
 * to compare and how to hash its keys.  A table for which that
 * function is never called treats its keys as strings and behaves
 * exactly like the original package.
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

typedef void (*symtabFnT)(void *key, void *value, void *clientData);

/*
 * Type: cmpFnT
 * ------------
 * The class of comparison functions (the same definition as in the
 * cmpfn.h interface of the book).  The package calls the function
 * with two keys, that is, with two of the pointers that the client
 * passed as keys.  The result must be zero if the keys are to be
 * considered equal and different from zero otherwise; the usual
 * negative/zero/positive convention satisfies this rule, so the
 * comparison functions written for qsort can be used whenever the
 * key is the address of the data to compare (for example, IntCmpFn
 * when keys are pointers to integers).
 */

typedef int (*cmpFnT)(const void *p1, const void *p2);

/*
 * Type: hashFnT
 * -------------
 * The class of hash functions.  A hash function takes a key and the
 * number of buckets in the table and returns the hash code of the
 * key, which must be an integer between 0 and nBuckets - 1.  Two
 * keys that the comparison function considers equal must have the
 * same hash code.  Passing the number of buckets as an argument
 * (instead of letting the package reduce an arbitrary integer)
 * mirrors the private Hash function of the original implementation
 * and leaves the client free to choose how the reduction is done.
 */

typedef int (*hashFnT)(const void *key, int nBuckets);

/*
 * Function: NewSymbolTable
 * Usage: table = NewSymbolTable();
 * --------------------------------
 * Creates an empty symbol table, set up for keys that are strings.
 */

symtabADT NewSymbolTable(void);

/*
 * Function: FreeSymbolTable
 * Usage: FreeSymbolTable(table);
 * ------------------------------
 * Releases the storage used by the table (not the client's values
 * and, for tables with client-supplied functions, not the keys).
 */

void FreeSymbolTable(symtabADT table);

/*
 * Function: SetCompareAndHashFunctions
 * Usage: SetCompareAndHashFunctions(table, cmpFn, hashFn);
 * --------------------------------------------------------
 * Makes the table use cmpFn to decide whether two keys are equal
 * and hashFn to compute hash codes.  The function must be called
 * while the table is still empty, because entries stored under one
 * hash function could not be found with another.
 *
 * In a table that uses the default string functions, Enter stores
 * a private copy of each key, as the original package did.  The
 * package cannot copy keys whose structure it does not know, so
 * after this call the table stores the key pointers themselves:
 * the data they point to must remain valid and unchanged for as
 * long as the entry is in the table.
 */

void SetCompareAndHashFunctions(symtabADT table,
                                cmpFnT cmpFn, hashFnT hashFn);

/*
 * Function: Enter
 * Usage: Enter(table, key, value);
 * --------------------------------
 * Binds key to value, replacing any earlier binding of a key that
 * is equal to key.
 */

void Enter(symtabADT table, void *key, void *value);

/*
 * Function: Lookup
 * Usage: value = Lookup(table, key);
 * ----------------------------------
 * Returns the value bound to key, or UNDEFINED if there is none.
 */

void *Lookup(symtabADT table, void *key);

/*
 * Function: MapSymbolTable
 * Usage: MapSymbolTable(fn, table, clientData);
 * ---------------------------------------------
 * Calls fn(key, value, clientData) once for every entry in the
 * table, in an unspecified order.
 */

void MapSymbolTable(symtabFnT fn, symtabADT table, void *clientData);

#endif
