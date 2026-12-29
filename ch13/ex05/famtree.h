/*
 * File: famtree.h
 * ---------------
 * Chapter 13, programming exercise 5.
 *
 * This interface lets a client build a family tree one person
 * at a time and move through it from parent to child and back.
 * The types and the function prototypes follow the interface
 * given in Figure 13-13 of the book; the comments are new.
 */

#ifndef _famtree_h
#define _famtree_h

#include "genlib.h"

/*
 * Type: personADT
 * ---------------
 * This abstract type represents one person, that is, one node
 * of a family tree.  A whole tree is identified by its root.
 */

typedef struct personCDT *personADT;

/*
 * Function: NewPerson
 * Usage: person = NewPerson(name, parent);
 * ----------------------------------------
 * This function creates a person with the given name.  If parent
 * is not NULL, the new person is added after the existing
 * children of parent.  If parent is NULL, the new person has no
 * parent and is the root of a new tree.
 */

personADT NewPerson(string name, personADT parent);

/*
 * Functions: GetName, GetParent
 * Usage: name = GetName(person);
 *        parent = GetParent(person);
 * ----------------------------------
 * These functions return the name of a person and the parent
 * of a person.  The parent of a root is NULL.
 */

string GetName(personADT person);
personADT GetParent(personADT person);

/*
 * Functions: NChildren, IthChild
 * Usage: n = NChildren(person);
 *        child = IthChild(person, i);
 * -----------------------------------
 * NChildren returns the number of children of a person.
 * IthChild returns one of them; the index i runs from 0 (the
 * child that was entered first) to NChildren(person) - 1, and
 * any other value is an error.
 */

int NChildren(personADT person);
personADT IthChild(personADT person, int i);

#endif
