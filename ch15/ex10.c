/*
 * File: ex10.c
 * ------------
 * Chapter 15, exercise 10.
 * This program reads two strings of exactly 16 binary digits,
 * converts each of them into a value of type unsigned that has
 * the same pattern of bits, and displays, again as 16 binary
 * digits, the results of applying the bitwise operators of C
 * to the two values:  x & y,  x | y,  x ^ y,  ~y  and  x & ~y.
 */

#include <stdio.h>
#include "genlib.h"
#include "simpio.h"
#include "strlib.h"

/*
 * Constant: NBits
 * ---------------
 * This is the number of bits the program reads and displays.
 * The type unsigned is guaranteed to have at least 16 bits.
 */

#define NBits 16

/* Private function prototypes */

static unsigned GetBits(string prompt);
static bool IsBitString(string str);
static unsigned StringToBits(string str);
static string BitsToString(unsigned bits);

/* Main program */

int main(void)
{
    unsigned x, y;

    x = GetBits("Enter x:  ");
    y = GetBits("Enter y:  ");
    printf("\n");
    printf("  x & y = %s\n", BitsToString(x & y));
    printf("  x | y = %s\n", BitsToString(x | y));
    printf("  x ^ y = %s\n", BitsToString(x ^ y));
    printf("     ~y = %s\n", BitsToString(~y));
    printf(" x & ~y = %s\n", BitsToString(x & ~y));
    return (0);
}

/*
 * Function: GetBits
 * Usage: x = GetBits(prompt);
 * ---------------------------
 * This function displays the prompt, reads a line and returns
 * the unsigned value whose low-order NBits bits are the ones
 * written on the line.  If the line is not a string of exactly
 * NBits characters, each a 0 or a 1, the function asks again.
 */

static unsigned GetBits(string prompt)
{
    string line;
    unsigned result;

    while (TRUE) {
        printf("%s", prompt);
        line = GetLine();
        if (IsBitString(line)) break;
        printf("Please enter exactly %d characters, each 0 or 1.\n", NBits);
        FreeBlock(line);
    }
    result = StringToBits(line);
    FreeBlock(line);
    return (result);
}

/*
 * Function: IsBitString
 * Usage: if (IsBitString(str)) . . .
 * ----------------------------------
 * This function returns TRUE if str consists of exactly NBits
 * characters, all of which are 0 or 1.
 */

static bool IsBitString(string str)
{
    int i;

    if (StringLength(str) != NBits) return (FALSE);
    for (i = 0; i < NBits; i++) {
        if (str[i] != '0' && str[i] != '1') return (FALSE);
    }
    return (TRUE);
}

/*
 * Function: StringToBits
 * Usage: x = StringToBits(str);
 * -----------------------------
 * This function converts a legal bit string into an unsigned
 * value.  The characters are taken from left to right, that is,
 * from the most significant bit to the least: at each step the
 * bits collected so far are shifted one position to the left
 * and the new bit is set, if it is a 1, with the OR operator.
 */

static unsigned StringToBits(string str)
{
    unsigned result;
    int i;

    result = 0;
    for (i = 0; str[i] != '\0'; i++) {
        result <<= 1;
        if (str[i] == '1') result |= 1;
    }
    return (result);
}

/*
 * Function: BitsToString
 * Usage: str = BitsToString(x);
 * -----------------------------
 * This function returns a new string of NBits characters that
 * shows the low-order NBits bits of its argument.  A mask with
 * a single 1 bit, which starts at the leftmost of those
 * positions and moves right, selects the bits one by one.  The
 * bits above position NBits - 1, which the ~ operator turns on
 * when unsigned is wider than NBits bits, are never examined.
 */

static string BitsToString(unsigned bits)
{
    string result;
    unsigned mask;
    int i;

    result = GetBlock(NBits + 1);
    mask = 1U << (NBits - 1);
    for (i = 0; i < NBits; i++) {
        result[i] = (bits & mask) ? '1' : '0';
        mask >>= 1;
    }
    result[NBits] = '\0';
    return (result);
}
