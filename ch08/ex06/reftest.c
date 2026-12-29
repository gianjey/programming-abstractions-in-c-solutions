/*
 * File: reftest.c
 * ---------------
 * Chapter 8, programming exercise 6 (test program).
 *
 * This program checks the ref.h implementation: for every atomic
 * type it creates a reference to a value, reads the value back
 * and verifies that it is unchanged, using values at the limits of
 * each type.  It also checks that two references to the same value
 * are distinct blocks of memory.
 */

#include <stdio.h>
#include <limits.h>
#include <float.h>
#include "genlib.h"
#include "ref.h"

/* Private state: number of failed checks */

static int nFailures = 0;

/* Private function prototypes */

static void Check(string name, bool ok);

/* Main program */

int main(void)
{
    void *r1, *r2;

    Check("int", RefToInt(NewRefInt(INT_MIN)) == INT_MIN
                 && RefToInt(NewRefInt(INT_MAX)) == INT_MAX);
    Check("short", RefToShort(NewRefShort(SHRT_MIN)) == SHRT_MIN
                   && RefToShort(NewRefShort(SHRT_MAX)) == SHRT_MAX);
    Check("long", RefToLong(NewRefLong(LONG_MIN)) == LONG_MIN
                  && RefToLong(NewRefLong(LONG_MAX)) == LONG_MAX);
    Check("float", RefToFloat(NewRefFloat(FLT_MAX)) == FLT_MAX
                   && RefToFloat(NewRefFloat(-0.5F)) == -0.5F);
    Check("double", RefToDouble(NewRefDouble(DBL_MAX)) == DBL_MAX
                    && RefToDouble(NewRefDouble(-76.9)) == -76.9);
    Check("char", RefToChar(NewRefChar('A')) == 'A'
                  && RefToChar(NewRefChar('\0')) == '\0');
    Check("bool", RefToBool(NewRefBool(TRUE)) == TRUE
                  && RefToBool(NewRefBool(FALSE)) == FALSE);
    Check("unsigned",
          RefToUnsigned(NewRefUnsigned(UINT_MAX)) == UINT_MAX);
    Check("unsigned short",
          RefToUnsignedShort(NewRefUnsignedShort(USHRT_MAX)) == USHRT_MAX);
    Check("unsigned long",
          RefToUnsignedLong(NewRefUnsignedLong(ULONG_MAX)) == ULONG_MAX);
    Check("unsigned char",
          RefToUnsignedChar(NewRefUnsignedChar(UCHAR_MAX)) == UCHAR_MAX);
    r1 = NewRefInt(17);
    r2 = NewRefInt(17);
    Check("distinct blocks", r1 != r2 && RefToInt(r1) == RefToInt(r2));
    FreeBlock(r1);
    FreeBlock(r2);
    if (nFailures == 0) {
        printf("All tests passed.\n");
    } else {
        printf("%d test(s) failed.\n", nFailures);
    }
    return (nFailures == 0 ? 0 : 1);
}

/*
 * Function: Check
 * Usage: Check(name, ok);
 * -----------------------
 * Displays the outcome of one test and counts the failures.
 */

static void Check(string name, bool ok)
{
    printf("%-16s %s\n", name, ok ? "ok" : "FAILED");
    if (!ok) nFailures++;
}
