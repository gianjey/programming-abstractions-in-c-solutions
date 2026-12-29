/*
 * File: bsttab.c
 * --------------
 * Chapter 13, programming exercise 14.
 *
 * This file implements the symtab.h interface on top of the
 * binary search tree package in bst.h.  The representation and
 * the functions NewSymbolTable, Enter and Lookup follow the
 * partial implementation in Figure 13-11 of the book.  The
 * functions the exercise asks for are FreeSymbolTable,
 * MapSymbolTable and DeleteSymbol.
 */

#include <stdio.h>
#include "genlib.h"
#include "strlib.h"
#include "cmpfn.h"
#include "bst.h"
#include "symtab.h"

/*
 * Type: symtabCDT
 * ---------------
 * The concrete symbol table consists of a binary search tree.
 */

struct symtabCDT {
    bstADT bst;
};

/*
 * Type: symtabNodeT
 * -----------------
 * This is the node stored in the tree.  The key is the first
 * field, so the address of a node is also the address of its
 * key and StringCmpFn can be used to compare a key with a node.
 */

typedef struct {
    string key;
    void *value;
} symtabNodeT;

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

static void InitEntry(void *np, void *kp, void *clientData);
static void FreeEntry(void *np, void *clientData);
static void CallClientFn(void *np, void *clientData);

/* Exported entries */

symtabADT NewSymbolTable(void)
{
    symtabADT table;

    table = New(symtabADT);
    table->bst = NewBST(sizeof (symtabNodeT), StringCmpFn, InitEntry);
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
    FreeBST(table->bst, FreeEntry);
    FreeBlock(table);
}

void Enter(symtabADT table, string key, void *value)
{
    symtabNodeT *np;

    np = InsertBSTNode(table->bst, &key, NULL);
    np->value = value;
}

void *Lookup(symtabADT table, string key)
{
    symtabNodeT *np;

    np = FindBSTNode(table->bst, &key);
    if (np == NULL) return (UNDEFINED);
    return (np->value);
}

/*
 * Implementation notes: DeleteSymbol
 * ----------------------------------
 * DeleteBSTNode unlinks the node from the tree and returns it,
 * leaving its storage to the caller.
 */

void DeleteSymbol(symtabADT table, string key)
{
    symtabNodeT *np;

    np = DeleteBSTNode(table->bst, &key);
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
    MapBST(CallClientFn, table->bst, InOrder, &data);
}

/* Private functions */

/*
 * Function: InitEntry
 * -------------------
 * This is the node initialization function for the tree.  It
 * stores a private copy of the key in the new node.
 */

static void InitEntry(void *np, void *kp, void *clientData)
{
    symtabNodeT *entry;

    entry = np;
    entry->key = CopyString(*((string *) kp));
    entry->value = UNDEFINED;
}

/*
 * Function: FreeEntry
 * -------------------
 * This function frees the storage for a node that is no longer
 * part of the tree, or that is being discarded with the tree.
 */

static void FreeEntry(void *np, void *clientData)
{
    FreeBlock(((symtabNodeT *) np)->key);
    FreeBlock(np);
}

/*
 * Function: CallClientFn
 * ----------------------
 * This is the callback passed to MapBST by MapSymbolTable.
 */

static void CallClientFn(void *np, void *clientData)
{
    symtabNodeT *entry;
    mapDataT *dp;

    entry = np;
    dp = clientData;
    dp->fn(entry->key, entry->value, dp->clientData);
}
