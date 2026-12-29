/*
 * File: strlist.h
 * ---------------
 * Chapter 12 -- exercise 2 (GetList) and helper for exercises 1 to 6.
 * This interface exports two client-level functions for lists whose
 * elements are strings: GetList, which is the solution to exercise 2,
 * and DisplayStringList, the display function described in the text
 * of the chapter (rewritten here).
 */

#ifndef _strlist_h
#define _strlist_h

#include "genlib.h"
#include "list.h"

/*
 * Function: GetList
 * Usage: list = GetList();
 * ------------------------
 * Reads a line from the user and returns the list of strings it
 * describes.  The line must consist of a left parenthesis, zero or
 * more scanner tokens separated by spaces, and a right parenthesis,
 * as in
 *
 *     (Mercury Venus Earth Mars)
 *
 * Extra spaces anywhere in the line are ignored.  A line that does
 * not have this form is reported by calling Error.
 */

listADT GetList(void);

/*
 * Function: DisplayStringList
 * Usage: DisplayStringList(list);
 * -------------------------------
 * Displays a list of strings on one line, enclosed in parentheses
 * and with the elements separated by single spaces.
 */

void DisplayStringList(listADT list);

#endif
