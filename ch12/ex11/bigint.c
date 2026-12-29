/*
 * File: bigint.c
 * --------------
 * Chapter 12, programming exercise 11.
 * This file implements the bigint.h interface with a tightly packed
 * representation: each cell of the linked list holds a group of
 * three decimal digits, that is an integer between 0 and 999,
 * instead of a single digit.  In other words the number is stored
 * in base 1000, least significant group first.
 */

#include <stdio.h>
#include <ctype.h>
#include "genlib.h"
#include "strlib.h"
#include "bigint.h"

/*
 * Constants
 * ---------
 * GroupDigits -- Number of decimal digits stored in one cell
 * GroupBase   -- 10 to the power GroupDigits
 */

#define GroupDigits 3
#define GroupBase   1000

/*
 * Type: bigIntCDT
 * ---------------
 * A bigIntADT is either NULL, which stands for 0, or a cell holding
 * a group g (0 <= g < GroupBase) and a bigIntADT n, which stands for
 * GroupBase * n + g.  The integer 1,234,567,890 is therefore the
 * list 890 -> 567 -> 234 -> 1.  The most significant group of a
 * number is never 0.
 */

struct bigIntCDT {
    int finalGroup;
    bigIntADT leadingGroups;
};

/* Private function prototypes */

static bigIntADT AddWithCarry(bigIntADT n1, bigIntADT n2, int carry);
static bigIntADT MultiplyByGroup(bigIntADT n, int group, int carry);
static int DigitsToGroup(string str, int start, int finish);
static string GroupToString(int group, bool pad);
static bigIntADT GroupCons(bigIntADT n, int group);
static bigIntADT LeadingGroups(bigIntADT n);
static int FinalGroup(bigIntADT n);

/* Exported entries */

bigIntADT NewBigInt(int i)
{
    if (i < 0) Error("NewBigInt: negative integers are not supported");
    if (i == 0) return (NULL);
    return (GroupCons(NewBigInt(i / GroupBase), i % GroupBase));
}

/*
 * Implementation notes: StringToBigInt
 * ------------------------------------
 * The last three characters of the string (or the whole string, if
 * it is shorter) form the final group; the characters before them
 * are converted by the recursive call.
 */

bigIntADT StringToBigInt(string str)
{
    int len, start;

    len = StringLength(str);
    if (len == 0) return (NULL);
    start = (len > GroupDigits) ? len - GroupDigits : 0;
    return (GroupCons(StringToBigInt(SubString(str, 0, start - 1)),
                      DigitsToGroup(str, start, len - 1)));
}

/*
 * Implementation notes: BigIntToString
 * ------------------------------------
 * The most significant group is written as an ordinary integer;
 * every other group must be written with exactly three digits, so
 * that for example the group 7 appears as 007.
 */

string BigIntToString(bigIntADT n)
{
    if (LeadingGroups(n) == NULL) {
        return (GroupToString(FinalGroup(n), FALSE));
    }
    return (Concat(BigIntToString(LeadingGroups(n)),
                   GroupToString(FinalGroup(n), TRUE)));
}

bigIntADT AddBigInt(bigIntADT n1, bigIntADT n2)
{
    return (AddWithCarry(n1, n2, 0));
}

/*
 * Implementation notes: MultiplyBigInt
 * ------------------------------------
 * If g is the final group of n1 and m the number formed by its
 * leading groups, then n1 * n2 = g * n2 + 1000 * (m * n2).
 * Multiplying by 1000 just adds a group of zeros in front of the
 * list.  Compared with the one-digit version, the recursion is a
 * third as deep and each level handles three digits at once.
 */

bigIntADT MultiplyBigInt(bigIntADT n1, bigIntADT n2)
{
    if (n1 == NULL) return (NULL);
    return (AddBigInt(MultiplyByGroup(n2, FinalGroup(n1), 0),
                      GroupCons(MultiplyBigInt(LeadingGroups(n1), n2),
                                0)));
}

/* Private functions */

/*
 * Function: AddWithCarry
 * Usage: n = AddWithCarry(n1, n2, carry);
 * ---------------------------------------
 * Returns n1 + n2 + carry, where carry is 0 or 1.  The sum of the
 * two final groups and the carry is at most 1999; its last three
 * digits are the final group of the result and the rest is carried
 * into the sum of the leading groups.
 */

static bigIntADT AddWithCarry(bigIntADT n1, bigIntADT n2, int carry)
{
    int sum;

    if (n1 == NULL && n2 == NULL && carry == 0) return (NULL);
    sum = FinalGroup(n1) + FinalGroup(n2) + carry;
    return (GroupCons(AddWithCarry(LeadingGroups(n1),
                                   LeadingGroups(n2), sum / GroupBase),
                      sum % GroupBase));
}

/*
 * Function: MultiplyByGroup
 * Usage: n = MultiplyByGroup(n, group, carry);
 * --------------------------------------------
 * Returns n * group + carry, where group and carry are both less
 * than GroupBase.  The intermediate product is at most
 * 999 * 999 + 999 = 998,999, which fits easily in an int, and the
 * carry passed to the next level is again less than GroupBase.
 */

static bigIntADT MultiplyByGroup(bigIntADT n, int group, int carry)
{
    int product;

    if (n == NULL) return (NewBigInt(carry));
    product = FinalGroup(n) * group + carry;
    return (GroupCons(MultiplyByGroup(LeadingGroups(n), group,
                                      product / GroupBase),
                      product % GroupBase));
}

/*
 * Function: DigitsToGroup
 * Usage: group = DigitsToGroup(str, start, finish);
 * -------------------------------------------------
 * Returns the integer written with the characters of str at index
 * positions start through finish, all of which must be digits.
 */

static int DigitsToGroup(string str, int start, int finish)
{
    int i, group;

    group = 0;
    for (i = start; i <= finish; i++) {
        if (!isdigit((unsigned char) str[i])) {
            Error("StringToBigInt: illegal digit %c", str[i]);
        }
        group = 10 * group + (str[i] - '0');
    }
    return (group);
}

/*
 * Function: GroupToString
 * Usage: str = GroupToString(group, pad);
 * ---------------------------------------
 * Converts a group to a string.  If pad is TRUE the string always
 * has GroupDigits characters, with zeros added on the left.
 */

static string GroupToString(int group, bool pad)
{
    string str;

    str = IntegerToString(group);
    while (pad && StringLength(str) < GroupDigits) {
        str = Concat("0", str);
    }
    return (str);
}

/*
 * Function: GroupCons
 * Usage: n = GroupCons(leadingGroups, finalGroup);
 * ------------------------------------------------
 * Returns the number GroupBase * leadingGroups + finalGroup.  A
 * zero group is never attached to the number 0, so that no value
 * ever has leading zero groups and 0 is always represented by NULL.
 */

static bigIntADT GroupCons(bigIntADT n, int group)
{
    bigIntADT cell;

    if (n == NULL && group == 0) return (NULL);
    cell = New(bigIntADT);
    cell->finalGroup = group;
    cell->leadingGroups = n;
    return (cell);
}

/*
 * Functions: LeadingGroups, FinalGroup
 * Usage: prefix = LeadingGroups(n);
 *        last = FinalGroup(n);
 * ------------------------------------
 * These functions return n / 1000 and n % 1000.  They accept NULL,
 * whose leading groups and final group are both zero.
 */

static bigIntADT LeadingGroups(bigIntADT n)
{
    return ((n == NULL) ? NULL : n->leadingGroups);
}

static int FinalGroup(bigIntADT n)
{
    return ((n == NULL) ? 0 : n->finalGroup);
}
