/*
 * File: ex09.c
 * ------------
 * Chapter 15, exercise 9.
 * This program tests the implementation of the ref.h interface
 * that checks types at run time (file ref.c in this folder).
 * It stores a value of each atomic type and reads it back, then
 * makes several illegal calls and shows the errors that the
 * package reports.
 */

#include <stdio.h>
#include "genlib.h"
#include "exception.h"
#include "ref.h"

/* Private function prototypes */

static void TestLegalCalls(void);
static void Report(string what, bool ok);

/* Main program */

int main(void)
{
    void *ref;
    long buffer[16];
    int i;

    TestLegalCalls();

    printf("\nIllegal calls:\n");
    ref = NewRefInt(17);
    try {
        printf("  RefToDouble(NewRefInt(17)) = %g\n", RefToDouble(ref));
      except(ErrorException)
        printf("  Error: %s\n", (string) GetExceptionValue());
    } endtry
    try {
        printf("  RefToUnsigned(NewRefInt(17)) = %u\n", RefToUnsigned(ref));
      except(ErrorException)
        printf("  Error: %s\n", (string) GetExceptionValue());
    } endtry
    ref = NewRefUnsignedChar('x');
    try {
        printf("  RefToChar(NewRefUnsignedChar('x')) = %c\n", RefToChar(ref));
      except(ErrorException)
        printf("  Error: %s\n", (string) GetExceptionValue());
    } endtry
    ref = NewRefDouble(2.5);
    try {
        printf("  RefToFloat(NewRefDouble(2.5)) = %g\n", RefToFloat(ref));
      except(ErrorException)
        printf("  Error: %s\n", (string) GetExceptionValue());
    } endtry
    /* A pointer to memory that is not a reference block */
    for (i = 0; i < 16; i++) buffer[i] = 17;
    try {
        printf("  RefToInt(address of an ordinary variable) = %d\n",
               RefToInt(buffer));
      except(ErrorException)
        printf("  Error: %s\n", (string) GetExceptionValue());
    } endtry
    try {
        printf("  RefToLong(NULL) = %ld\n", RefToLong(NULL));
      except(ErrorException)
        printf("  Error: %s\n", (string) GetExceptionValue());
    } endtry
    return (0);
}

/*
 * Function: TestLegalCalls
 * Usage: TestLegalCalls();
 * ------------------------
 * This function creates a reference of each type, including a
 * few extreme values, and checks that the matching RefTo
 * function returns the value that was stored.
 */

static void TestLegalCalls(void)
{
    void *r1, *r2;

    printf("Legal calls:\n");
    Report("int", RefToInt(NewRefInt(17)) == 17
                  && RefToInt(NewRefInt(-2000000000)) == -2000000000);
    Report("short", RefToShort(NewRefShort(-32768)) == -32768);
    Report("long", RefToLong(NewRefLong(2147483647L)) == 2147483647L);
    Report("float", RefToFloat(NewRefFloat(1.5F)) == 1.5F);
    Report("double", RefToDouble(NewRefDouble(3.141592653589793))
                     == 3.141592653589793);
    Report("char", RefToChar(NewRefChar('A')) == 'A');
    Report("bool", RefToBool(NewRefBool(TRUE)) == TRUE
                   && RefToBool(NewRefBool(FALSE)) == FALSE);
    Report("unsigned", RefToUnsigned(NewRefUnsigned(4000000000U))
                       == 4000000000U);
    Report("unsigned short",
           RefToUnsignedShort(NewRefUnsignedShort(65535)) == 65535);
    Report("unsigned long",
           RefToUnsignedLong(NewRefUnsignedLong(4294967295UL))
           == 4294967295UL);
    Report("unsigned char",
           RefToUnsignedChar(NewRefUnsignedChar(255)) == 255);
    r1 = NewRefInt(1);
    r2 = NewRefInt(2);
    Report("two references are independent",
           r1 != r2 && RefToInt(r1) == 1 && RefToInt(r2) == 2);
    Report("a reference can be read more than once",
           RefToInt(r1) == 1 && RefToInt(r1) == 1);
}

/*
 * Function: Report
 * Usage: Report(what, ok);
 * ------------------------
 * This function prints the outcome of one test.
 */

static void Report(string what, bool ok)
{
    printf("  %-6s %s\n", ok ? "ok" : "FAILED", what);
}
