/*
 * File: clstring.h
 * ----------------
 * Chapter 12, programming exercise 7.
 * This interface treats a list of characters (a listADT whose
 * element type is char) as a string and exports, for such lists,
 * counterparts of the basic functions of strlib.h.  The empty
 * string is the empty list.  Like the lists they are built from,
 * these strings are immutable: every function returns a new value
 * and leaves its arguments alone.
 */

#ifndef _clstring_h
#define _clstring_h

#include "genlib.h"
#include "list.h"

/*
 * Function: CListLength
 * Usage: len = CListLength(s);
 * ----------------------------
 * Returns the number of characters in s.
 */

int CListLength(listADT s);

/*
 * Function: CListConcat
 * Usage: s = CListConcat(s1, s2);
 * -------------------------------
 * Returns the characters of s1 followed by those of s2.
 */

listADT CListConcat(listADT s1, listADT s2);

/*
 * Function: CListSubString
 * Usage: t = CListSubString(s, n1, n2);
 * -------------------------------------
 * Returns the characters of s at index positions n1 through n2,
 * inclusive, where positions are numbered from 0.  As in SubString,
 * n1 is raised to 0 if it is negative, n2 is lowered to the last
 * position if it is beyond the end, and the result is empty if n1
 * is then greater than n2.
 */

listADT CListSubString(listADT s, int n1, int n2);

/*
 * Function: CListIthChar
 * Usage: ch = CListIthChar(s, i);
 * -------------------------------
 * Returns the character at index position i of s.  It is an error
 * if i is not between 0 and CListLength(s) - 1.
 */

char CListIthChar(listADT s, int i);

/*
 * Function: CharToCList
 * Usage: s = CharToCList(ch);
 * ---------------------------
 * Returns a one-character string consisting of ch.
 */

listADT CharToCList(char ch);

/*
 * Function: CListCompare
 * Usage: if (CListCompare(s1, s2) < 0) . . .
 * ------------------------------------------
 * Compares two strings in lexicographic order and returns a
 * negative number if s1 comes before s2, zero if they are equal,
 * and a positive number if s1 comes after s2.
 */

int CListCompare(listADT s1, listADT s2);

/*
 * Functions: StringToCList, CListToString
 * Usage: s = StringToCList(str);
 *        str = CListToString(s);
 * ---------------------------------------
 * These functions convert an ordinary C string into a list of
 * characters and back.  CListToString allocates new storage for
 * the string it returns.
 */

listADT StringToCList(string str);
string CListToString(listADT s);

#endif
