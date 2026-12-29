/*
 * File: ex07.c
 * ------------
 * Chapter 3, programming exercise 7.
 * This program encodes messages with a cyclic letter-substitution
 * cipher: each letter is replaced by the one a fixed distance
 * (the key) further along the alphabet, wrapping around at the
 * end.  EncodeString is written with the functions of strlib.h.
 */

#include <stdio.h>
#include <ctype.h>
#include "genlib.h"
#include "simpio.h"
#include "strlib.h"

/* Private function prototypes */

static string EncodeString(string str, int key);
static char EncodeChar(char ch, int key);

/* Main program */

int main(void)
{
    int key;
    string message;

    printf("This program encodes messages using a cyclic cipher.\n");
    printf("To stop, enter 0 as the key.\n");
    while (TRUE) {
        printf("Enter the key: ");
        key = GetInteger();
        if (key == 0) break;
        printf("Enter a message: ");
        message = GetLine();
        if (message == NULL) break;
        printf("Encoded message: %s\n", EncodeString(message, key));
    }
    return 0;
}

/*
 * Function: EncodeString
 * Usage: coded = EncodeString(str, key);
 * --------------------------------------
 * Returns a new string in which every letter of str has been
 * shifted key positions forward in the alphabet (backward if key
 * is negative), cycling around the ends.  The case of each letter
 * is kept and all other characters are copied unchanged.
 */

static string EncodeString(string str, int key)
{
    string result;
    int i, len;

    result = "";
    len = StringLength(str);
    for (i = 0; i < len; i++) {
        result = Concat(result,
                        CharToString(EncodeChar(IthChar(str, i), key)));
    }
    return (result);
}

/*
 * Function: EncodeChar
 * Usage: ch = EncodeChar(ch, key);
 * --------------------------------
 * Encodes a single character.  The key is first reduced to the
 * range 0 to 25 so that negative and large keys work; note that
 * the % operator of C may give a negative result for a negative
 * left operand, which is why 26 is added before the second %.
 */

static char EncodeChar(char ch, int key)
{
    int shift;

    shift = (key % 26 + 26) % 26;
    if (isupper((unsigned char) ch)) {
        return ('A' + (ch - 'A' + shift) % 26);
    }
    if (islower((unsigned char) ch)) {
        return ('a' + (ch - 'a' + shift) % 26);
    }
    return (ch);
}
