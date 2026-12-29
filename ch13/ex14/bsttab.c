/*
 * File: bsttab.c
 * --------------
 * Chapter 13, programming exercise 14.
 *
 * This file implements the symtab.h interface on top of the
 * binary search tree package in bst.h, which is the design that
 * Figure 13-11 of the book outlines.  The exercise asks for the
 * functions missing from that figure, FreeSymbolTable and
 * MapSymbolTable, and suggests DeleteSymbol; the whole file,
 * including the functions the figure does contain, was written
 * for this repository.  It differs from the figure in what it
 * gives the tree package as a key: the string itself rather than
 * the address of a variable that holds it, compared by a
 * function of its own, so that the key does not have to be the
 * first field of an entry.
 */

#include <stdio.h>
#include <string.h>
#include "genlib.h"
#include "strlib.h"
#include "cmpfn.h"
#include "bst.h"
#include "symtab.h"

/*
 * Type: entryT
 * ------------
 * This is the client part of a node of the tree: one entry of
 * the table, with the table's own copy of the key.
 */

typedef struct {
    void *value;
    string name;
} entryT;

/*
 * Type: symtabCDT
 * ---------------
 * A symbol table is a binary search tree of entries ordered by
 * name.
 */

struct symtabCDT {
    bstADT entries;
};

/*
 * Type: mapDataT
 * --------------
 * MapSymbolTable must hand two things to its callback for MapBST
 * through the single clientData pointer: the client's function
 * and the client's own data.  This record holds both.
 */

typedef struct {
    symtabFnT fn;
    void *clientData;
} mapDataT;

/* Private function prototypes */

static int CompareNameWithEntry(const void *kp, const void *np);
static void StartEntry(void *np, void *kp, void *clientData);
static void FreeEntry(void *np, void *clientData);
static void CallClientFn(void *np, void *clientData);

/* Exported entries */

symtabADT NewSymbolTable(void)
{
    symtabADT table;

    table = New(symtabADT);
    table->entries = NewBST(sizeof (entryT), CompareNameWithEntry,
                            StartEntry);
    return (table);
}

/*
 * Implementation notes: FreeSymbolTable
 * -------------------------------------
 * FreeBST walks the tree in postorder and calls FreeEntry for
 * each node, which frees the copy of the key and the node.
 */

void FreeSymbolTable(symtabADT table)
{
    FreeBST(table->entries, FreeEntry);
    FreeBlock(table);
}

/*
 * Implementation notes: Enter, Lookup
 * -----------------------------------
 * InsertBSTNode returns the entry for the key whether it was
 * already there or has just been created by StartEntry, so in
 * both cases all that remains is to store the value.  The key
 * string is passed as it is; CompareNameWithEntry and
 * StartEntry expect it in that form.
 */

void Enter(symtabADT table, string key, void *value)
{
    entryT *entry;

    entry = InsertBSTNode(table->entries, key, NULL);
    entry->value = value;
}

void *Lookup(symtabADT table, string key)
{
    entryT *entry;

    entry = FindBSTNode(table->entries, key);
    return ((entry == NULL) ? UNDEFINED : entry->value);
}

/*
 * Implementation notes: DeleteSymbol
 * ----------------------------------
 * DeleteBSTNode unlinks the node from the tree and returns it,
 * leaving its storage to the caller.
 */

void DeleteSymbol(symtabADT table, string key)
{
    void *np;

    np = DeleteBSTNode(table->entries, key);
    if (np != NULL) FreeEntry(np, NULL);
}

/*
 * Implementation notes: MapSymbolTable
 * ------------------------------------
 * The inorder traversal of a binary search tree visits the keys
 * in increasing order, which gives clients a sorted listing for
 * free.  The callback CallClientFn converts the node it receives
 * from MapBST into the key and value the client's function
 * expects.
 */

void MapSymbolTable(symtabFnT fn, symtabADT table, void *clientData)
{
    mapDataT data;

    data.fn = fn;
    data.clientData = clientData;
    MapBST(CallClientFn, table->entries, InOrder, &data);
}

/* Private functions */

/*
 * Function: CompareNameWithEntry
 * ------------------------------
 * This is the comparison function for the tree.  The package
 * always calls it with the key being sought, which here is the
 * string itself, and the address of a node.
 */

static int CompareNameWithEntry(const void *kp, const void *np)
{
    return (strcmp(kp, ((const entryT *) np)->name));
}

/*
 * Function: StartEntry
 * --------------------
 * This is the node initialization function for the tree.  It
 * gives the new entry a private copy of the key, so that the
 * table does not depend on what the client does with the
 * original string afterwards.
 */

static void StartEntry(void *np, void *kp, void *clientData)
{
    entryT *entry;

    entry = np;
    entry->name = CopyString(kp);
    entry->value = UNDEFINED;
}

/*
 * Function: FreeEntry
 * -------------------
 * This function frees the storage for an entry that is no
 * longer part of the tree, or that is being discarded with the
 * tree: first the copy of the key and then the node.
 */

static void FreeEntry(void *np, void *clientData)
{
    entryT *entry;

    entry = np;
    FreeBlock(entry->name);
    FreeBlock(entry);
}

/*
 * Function: CallClientFn
 * ----------------------
 * This is the callback passed to MapBST by MapSymbolTable.
 */

static void CallClientFn(void *np, void *clientData)
{
    entryT *entry;
    mapDataT *dp;

    entry = np;
    dp = clientData;
    dp->fn(entry->name, entry->value, dp->clientData);
}
