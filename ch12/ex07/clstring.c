/*
 * File: clstring.c
 * ----------------
 * Chapter 12, programming exercise 7.
 * This file implements the clstring.h interface.  It is a client of
 * list.h (with listElementT defined as char) and, except for the
 * conversion to a C string, every function is written recursively
 * on the structure of the list.
 */

#include <stdio.h>
#include "genlib.h"
#include "list.h"
#include "clstring.h"

/* Private function prototypes */

static void CopyCListChars(listADT s, char *cp);

/* Exported entries */

/*
 * Implementation notes: CListLength
 * ---------------------------------
 * The empty string has length 0; any other string is one character
 * longer than its tail.
 */

int CListLength(listADT s)
{
    if (s == NULL) return (0);
    return (1 + CListLength(ListTail(s)));
}

/*
 * Implementation notes: CListConcat
 * ---------------------------------
 * If s1 is empty the result is s2 itself.  Otherwise it is the
 * first character of s1 followed by the concatenation of the rest
 * of s1 with s2.  The cells of s2 are shared, not copied.
 */

listADT CListConcat(listADT s1, listADT s2)
{
    if (s1 == NULL) return (s2);
    return (ListCons(ListHead(s1), CListConcat(ListTail(s1), s2)));
}

/*
 * Implementation notes: CListSubString
 * ------------------------------------
 * The cases are examined in this order:
 *
 *   1. Nothing can be selected from the empty string or when the
 *      last position wanted precedes the first one (or is negative).
 *   2. If n1 is positive, the head is not wanted; the substring is
 *      then found in the tail, where every index is one less.
 *   3. Otherwise the head is the first character of the result and
 *      the rest consists of positions 0 to n2 - 1 of the tail.
 */

listADT CListSubString(listADT s, int n1, int n2)
{
    if (n1 < 0) n1 = 0;
    if (s == NULL || n2 < n1) return (NULL);
    if (n1 > 0) {
        return (CListSubString(ListTail(s), n1 - 1, n2 - 1));
    }
    return (ListCons(ListHead(s),
                     CListSubString(ListTail(s), 0, n2 - 1)));
}

/*
 * Implementation notes: CListIthChar
 * ----------------------------------
 * Character 0 is the head; character i (i > 0) is character i - 1
 * of the tail.  Reaching the end of the list, or starting with a
 * negative index, means that the index was out of range.
 */

char CListIthChar(listADT s, int i)
{
    if (s == NULL || i < 0) {
        Error("CListIthChar: index outside of string range");
    }
    if (i == 0) return (ListHead(s));
    return (CListIthChar(ListTail(s), i - 1));
}

listADT CharToCList(char ch)
{
    return (ListCons(ch, NULL));
}

/*
 * Implementation notes: CListCompare
 * ----------------------------------
 * Two empty strings are equal, and an empty string precedes any
 * nonempty one.  If both strings have a first character and the
 * two characters differ, they decide the result; if they are the
 * same, the result is that of comparing the tails.  Characters are
 * compared as unsigned values, as strcmp does.
 */

int CListCompare(listADT s1, listADT s2)
{
    unsigned char c1, c2;

    if (s1 == NULL && s2 == NULL) return (0);
    if (s1 == NULL) return (-1);
    if (s2 == NULL) return (+1);
    c1 = ListHead(s1);
    c2 = ListHead(s2);
    if (c1 != c2) return ((c1 < c2) ? -1 : +1);
    return (CListCompare(ListTail(s1), ListTail(s2)));
}

/*
 * Implementation notes: StringToCList
 * -----------------------------------
 * The list for the empty string is the empty list.  For any other
 * string it is the first character followed by the list for the
 * string that begins at the next character, which is simply the
 * address str + 1.
 */

listADT StringToCList(string str)
{
    if (str == NULL) Error("StringToCList: NULL string");
    if (str[0] == '\0') return (NULL);
    return (ListCons(str[0], StringToCList(str + 1)));
}

/*
 * Implementation notes: CListToString
 * -----------------------------------
 * The result needs one byte per character plus one for the null
 * terminator.  The characters are stored by CopyCListChars.
 */

string CListToString(listADT s)
{
    string str;

    str = GetBlock(CListLength(s) + 1);
    CopyCListChars(s, str);
    return (str);
}

/* Private functions */

/*
 * Function: CopyCListChars
 * Usage: CopyCListChars(s, cp);
 * -----------------------------
 * Stores the characters of s, followed by a null character, in the
 * memory that begins at address cp.
 */

static void CopyCListChars(listADT s, char *cp)
{
    if (s == NULL) {
        *cp = '\0';
    } else {
        *cp = ListHead(s);
        CopyCListChars(ListTail(s), cp + 1);
    }
}
