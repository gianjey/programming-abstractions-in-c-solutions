/*
 * File: famtree.c
 * ---------------
 * Chapter 13, programming exercise 5.
 *
 * This file implements the famtree.h interface.  As the exercise
 * requires, the children of a person are kept in a dynamic array
 * (the representation of exercise 3), which is replaced by an
 * array twice as large whenever it fills up.
 */

#include <stdio.h>
#include "genlib.h"
#include "strlib.h"
#include "famtree.h"

/*
 * Constant: InitialCapacity
 * -------------------------
 * The number of children for which space is allocated the first
 * time a child is added to a person.
 */

#define InitialCapacity 2

/*
 * Type: personCDT
 * ---------------
 * The concrete record for a person holds the name, a pointer to
 * the parent (NULL for a root) and the dynamic array of children
 * together with its effective and allocated sizes.
 */

struct personCDT {
    string name;
    personADT parent;
    personADT *children;
    int nChildren;
    int capacity;
};

/* Private function prototypes */

static void AddChild(personADT parent, personADT child);

/* Exported entries */

personADT NewPerson(string name, personADT parent)
{
    personADT person;

    person = New(personADT);
    person->name = CopyString(name);
    person->parent = parent;
    person->children = NULL;
    person->nChildren = 0;
    person->capacity = 0;
    if (parent != NULL) AddChild(parent, person);
    return (person);
}

string GetName(personADT person)
{
    return (person->name);
}

personADT GetParent(personADT person)
{
    return (person->parent);
}

int NChildren(personADT person)
{
    return (person->nChildren);
}

personADT IthChild(personADT person, int i)
{
    if (i < 0 || i >= person->nChildren) {
        Error("IthChild: index %d is out of range", i);
    }
    return (person->children[i]);
}

/* Private functions */

/*
 * Function: AddChild
 * Usage: AddChild(parent, child);
 * -------------------------------
 * This function adds child at the end of the parent's array of
 * children, expanding the array first if it is full.
 */

static void AddChild(personADT parent, personADT child)
{
    personADT *array;
    int i, newCapacity;

    if (parent->nChildren == parent->capacity) {
        newCapacity = (parent->capacity == 0) ? InitialCapacity
                                              : 2 * parent->capacity;
        array = NewArray(newCapacity, personADT);
        for (i = 0; i < parent->nChildren; i++) {
            array[i] = parent->children[i];
        }
        if (parent->children != NULL) FreeBlock(parent->children);
        parent->children = array;
        parent->capacity = newCapacity;
    }
    parent->children[parent->nChildren++] = child;
}
