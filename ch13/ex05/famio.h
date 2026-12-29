/*
 * File: famio.h
 * -------------
 * Chapter 13, programming exercises 5 and 6.
 *
 * This interface exports the family-tree functions of exercises
 * 1 and 2, rewritten as clients of famtree.h.  Because they use
 * only the operations of that interface, they do not depend on
 * how a person is represented.
 */

#ifndef _famio_h
#define _famio_h

#include "genlib.h"
#include "famtree.h"

/*
 * Function: ReadFamilyTree
 * Usage: root = ReadFamilyTree(filename);
 * ---------------------------------------
 * This function reads a family tree from a file and returns its
 * root.  The first line of the file is the name of the root;
 * each of the others has the form child:parent, where the parent
 * must have appeared earlier.  Blank lines are ignored.  The
 * function calls Error if the file cannot be read or is not in
 * this format.
 */

personADT ReadFamilyTree(string filename);

/*
 * Function: DisplayFamilyTree
 * Usage: DisplayFamilyTree(root);
 * -------------------------------
 * This function lists the people in the tree, one per line,
 * indenting each child two spaces to the right of its parent.
 */

void DisplayFamilyTree(personADT root);

/*
 * Function: FindPerson
 * Usage: person = FindPerson(root, name);
 * ---------------------------------------
 * This function returns the first person (in a preorder walk)
 * with the given name in the tree, or NULL if there is none.
 */

personADT FindPerson(personADT root, string name);

#endif
