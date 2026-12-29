/*
 * File: ex14.c
 * ------------
 * Chapter 13, programming exercise 14.
 *
 * This program tests the implementation of symbol tables based
 * on binary search trees (bsttab.c).  It stores the names of the
 * first chemical elements under their symbols and then tries
 * each function of the symtab.h interface: Lookup for keys that
 * are present and absent, Enter for a key that already exists,
 * MapSymbolTable (which lists the entries in key order and, in a
 * second call, counts them through the clientData pointer),
 * DeleteSymbol for a leaf, for an interior node, for the root of
 * the tree and for a key that is not there, and finally
 * FreeSymbolTable.
 */

#include <stdio.h>
#include "genlib.h"
#include "strlib.h"
#include "symtab.h"

/* Private data */

static string symbols[] = {
    "H", "He", "Li", "Be", "B", "C", "N", "O", "F", "Ne", "Na", "Mg"
};

static string names[] = {
    "Hydrogen", "Helium", "Lithium", "Beryllium", "Boron", "Carbon",
    "Nitrogen", "Oxygen", "Fluorine", "Neon", "Sodium", "Magnesium"
};

#define NElements (sizeof symbols / sizeof symbols[0])

/* Private function prototypes */

static void ShowLookup(symtabADT table, string key);
static void ListTable(symtabADT table);
static void DisplayEntry(string key, void *value, void *clientData);
static void CountEntry(string key, void *value, void *clientData);

/* Main program */

int main(void)
{
    symtabADT table;
    int i;

    table = NewSymbolTable();
    printf("Empty table:\n");
    ListTable(table);
    ShowLookup(table, "H");
    for (i = 0; i < NElements; i++) {
        Enter(table, symbols[i], names[i]);
    }
    printf("\nAfter entering %d elements:\n", (int) NElements);
    ListTable(table);
    ShowLookup(table, "H");
    ShowLookup(table, "Mg");
    ShowLookup(table, "C");
    ShowLookup(table, "Xe");
    ShowLookup(table, "h");

    Enter(table, "Na", "Natrium");
    printf("\nAfter entering Na again with a different value:\n");
    ShowLookup(table, "Na");
    ListTable(table);

    DeleteSymbol(table, "Mg");
    DeleteSymbol(table, "He");
    DeleteSymbol(table, "H");
    DeleteSymbol(table, "Xe");
    printf("\nAfter deleting Mg, He, H and the absent key Xe:\n");
    ListTable(table);
    ShowLookup(table, "H");
    ShowLookup(table, "He");
    ShowLookup(table, "Li");

    Enter(table, "H", "Hydrogen");
    printf("\nAfter entering H again:\n");
    ListTable(table);

    for (i = 0; i < NElements; i++) {
        DeleteSymbol(table, symbols[i]);
    }
    printf("\nAfter deleting every element:\n");
    ListTable(table);

    Enter(table, "Fe", "Iron");
    Enter(table, "Au", "Gold");
    FreeSymbolTable(table);
    printf("\nThe table has been freed.\n");
    return (0);
}

/*
 * Function: ShowLookup
 * Usage: ShowLookup(table, key);
 * ------------------------------
 * This function displays the result of looking up key.
 */

static void ShowLookup(symtabADT table, string key)
{
    void *value;

    value = Lookup(table, key);
    if (value == UNDEFINED) {
        printf("  Lookup(\"%s\") = UNDEFINED\n", key);
    } else {
        printf("  Lookup(\"%s\") = \"%s\"\n", key, (string) value);
    }
}

/*
 * Function: ListTable
 * Usage: ListTable(table);
 * ------------------------
 * This function uses MapSymbolTable twice: first to display the
 * entries and then to count them.
 */

static void ListTable(symtabADT table)
{
    int count;

    printf(" ");
    MapSymbolTable(DisplayEntry, table, NULL);
    count = 0;
    MapSymbolTable(CountEntry, table, &count);
    printf(" (%d entr%s)\n", count, (count == 1) ? "y" : "ies");
}

static void DisplayEntry(string key, void *value, void *clientData)
{
    printf(" %s=%s", key, (string) value);
}

static void CountEntry(string key, void *value, void *clientData)
{
    (*((int *) clientData))++;
}
