/*
 * File: ex13.c
 * -----------
 * Chapter 11, exercise 13.  Test program for the symbol table with
 * keys of type void *.  It uses four tables: one with the default
 * behavior (string keys), one whose keys are pointers to integers,
 * one whose keys are pointers to records holding the coordinates
 * of a point, and one whose keys are strings compared without
 * regard to case.  Each check is reported as it is made.
 */

#include <stdio.h>
#include <ctype.h>
#include "genlib.h"
#include "strlib.h"
#include "symtab.h"

/* Constants */

#define NKeys 1000

/*
 * Type: pointT
 * ------------
 * A record used as a key.
 */

typedef struct {
    int x, y;
} pointT;

/* Private function prototypes */

static void Check(string what, bool ok);
static void TestStringKeys(void);
static void TestIntegerKeys(void);
static void TestPointKeys(void);
static void TestCaseInsensitiveKeys(void);
static int IntCmpFn(const void *p1, const void *p2);
static int IntHashFn(const void *key, int nBuckets);
static int PointCmpFn(const void *p1, const void *p2);
static int PointHashFn(const void *key, int nBuckets);
static int NoCaseCmpFn(const void *p1, const void *p2);
static int NoCaseHashFn(const void *key, int nBuckets);
static void CountEntry(void *key, void *value, void *clientData);
static void SumIntegerKey(void *key, void *value, void *clientData);

/* Private variable: number of failed checks */

static int nFailures = 0;

/* Main program */

int main(void)
{
    TestStringKeys();
    TestIntegerKeys();
    TestPointKeys();
    TestCaseInsensitiveKeys();
    printf("%d check(s) failed.\n", nFailures);
    return (nFailures == 0 ? 0 : 1);
}

/*
 * Function: Check
 * Usage: Check(what, ok);
 * -----------------------
 * Reports the outcome of one test and counts the failures.
 */

static void Check(string what, bool ok)
{
    printf("%s: %s\n", ok ? "ok    " : "FAILED", what);
    if (!ok) nFailures++;
}

/*
 * Function: TestStringKeys
 * ------------------------
 * Checks that a new table works as the original package did: keys
 * are strings compared by content, and the table keeps its own copy
 * of each key (the buffer that held the key is reused here).
 */

static void TestStringKeys(void)
{
    symtabADT table;
    static int numbers[NKeys];
    char buffer[20];
    int i, count;
    bool ok;

    printf("String keys (default functions)\n");
    table = NewSymbolTable();
    for (i = 0; i < NKeys; i++) {
        sprintf(buffer, "key%d", i);
        Enter(table, buffer, &numbers[i]);
    }
    ok = TRUE;
    for (i = 0; i < NKeys; i++) {
        sprintf(buffer, "key%d", i);
        if (Lookup(table, buffer) != &numbers[i]) ok = FALSE;
    }
    Check("1000 keys built in one buffer are all found", ok);
    Enter(table, "key5", NULL);
    Check("Enter supersedes the previous value",
          Lookup(table, "key5") == NULL);
    Check("A missing key is UNDEFINED", Lookup(table, "KEY5") == UNDEFINED);
    count = 0;
    MapSymbolTable(CountEntry, table, &count);
    Check("MapSymbolTable visits 1000 entries", count == NKeys);
    FreeSymbolTable(table);
}

/*
 * Function: TestIntegerKeys
 * -------------------------
 * Uses the addresses of integers as keys.  Two different addresses
 * that hold the same number are the same key.
 */

static void TestIntegerKeys(void)
{
    symtabADT table;
    static int keys[NKeys];
    int i, probe, count;
    long sum;
    bool ok;

    printf("Integer keys\n");
    table = NewSymbolTable();
    SetCompareAndHashFunctions(table, IntCmpFn, IntHashFn);
    for (i = 0; i < NKeys; i++) {
        keys[i] = 7 * i - 3000;
        Enter(table, &keys[i], IntegerToString(keys[i]));
    }
    ok = TRUE;
    for (i = 0; i < NKeys; i++) {
        probe = 7 * i - 3000;
        if (!StringEqual(Lookup(table, &probe), IntegerToString(probe))) {
            ok = FALSE;
        }
    }
    Check("1000 integer keys are found through another address", ok);
    probe = -3001;
    Check("An integer that was not entered is UNDEFINED",
          Lookup(table, &probe) == UNDEFINED);
    probe = 3;                          /* equal to keys[429] */
    Enter(table, &probe, "three");
    Enter(table, &probe, "THREE");
    count = 0;
    MapSymbolTable(CountEntry, table, &count);
    Check("Reentering an equal key does not add an entry",
          count == NKeys && StringEqual(Lookup(table, &keys[429]), "THREE"));
    sum = 0;
    MapSymbolTable(SumIntegerKey, table, &sum);
    Check("The mapping function receives the keys (sum 496500)",
          sum == 496500L);
    FreeSymbolTable(table);
}

/*
 * Function: TestPointKeys
 * -----------------------
 * Uses the addresses of pointT records as keys.
 */

static void TestPointKeys(void)
{
    symtabADT table;
    static pointT points[30][30];
    pointT probe;
    int x, y;
    bool ok;

    printf("Record keys\n");
    table = NewSymbolTable();
    SetCompareAndHashFunctions(table, PointCmpFn, PointHashFn);
    for (x = 0; x < 30; x++) {
        for (y = 0; y < 30; y++) {
            points[x][y].x = x;
            points[x][y].y = y;
            Enter(table, &points[x][y], &points[x][y]);
        }
    }
    ok = TRUE;
    for (x = 0; x < 30; x++) {
        for (y = 0; y < 30; y++) {
            probe.x = x;
            probe.y = y;
            if (Lookup(table, &probe) != &points[x][y]) ok = FALSE;
        }
    }
    Check("900 points are found by their coordinates", ok);
    probe.x = 30;
    probe.y = 0;
    Check("A point that was not entered is UNDEFINED",
          Lookup(table, &probe) == UNDEFINED);
    FreeSymbolTable(table);
}

/*
 * Function: TestCaseInsensitiveKeys
 * ---------------------------------
 * Uses string keys with client functions that ignore the
 * difference between uppercase and lowercase letters.
 */

static void TestCaseInsensitiveKeys(void)
{
    symtabADT table;
    int count;

    printf("String keys compared without regard to case\n");
    table = NewSymbolTable();
    SetCompareAndHashFunctions(table, NoCaseCmpFn, NoCaseHashFn);
    Enter(table, "Tomorrow", "first");
    Enter(table, "and", "second");
    Check("Lookup ignores case",
          StringEqual(Lookup(table, "TOMORROW"), "first")
          && StringEqual(Lookup(table, "And"), "second"));
    Enter(table, "tomorrow", "third");
    count = 0;
    MapSymbolTable(CountEntry, table, &count);
    Check("Keys that differ only in case are the same key",
          count == 2 && StringEqual(Lookup(table, "Tomorrow"), "third"));
    Check("A missing key is UNDEFINED",
          Lookup(table, "tomorro") == UNDEFINED);
    FreeSymbolTable(table);
}

/*
 * Functions: IntCmpFn, IntHashFn
 * ------------------------------
 * Comparison and hash functions for keys that point to integers.
 */

static int IntCmpFn(const void *p1, const void *p2)
{
    int v1, v2;

    v1 = *(int *) p1;
    v2 = *(int *) p2;
    if (v1 == v2) return (0);
    return ((v1 < v2) ? -1 : +1);
}

static int IntHashFn(const void *key, int nBuckets)
{
    return ((unsigned) *(int *) key % nBuckets);
}

/*
 * Functions: PointCmpFn, PointHashFn
 * ----------------------------------
 * Comparison and hash functions for keys that point to a pointT.
 */

static int PointCmpFn(const void *p1, const void *p2)
{
    const pointT *pt1 = p1, *pt2 = p2;

    if (pt1->x != pt2->x) return ((pt1->x < pt2->x) ? -1 : +1);
    if (pt1->y != pt2->y) return ((pt1->y < pt2->y) ? -1 : +1);
    return (0);
}

static int PointHashFn(const void *key, int nBuckets)
{
    const pointT *pt = key;

    return (((unsigned) pt->x * 31u + (unsigned) pt->y) % nBuckets);
}

/*
 * Functions: NoCaseCmpFn, NoCaseHashFn
 * ------------------------------------
 * Comparison and hash functions for string keys in which the case
 * of the letters does not matter.  The hash code is computed from
 * the lowercase form of each character, so that keys that compare
 * as equal also hash to the same bucket.
 */

static int NoCaseCmpFn(const void *p1, const void *p2)
{
    const unsigned char *s1 = p1, *s2 = p2;

    while (*s1 != '\0' && tolower(*s1) == tolower(*s2)) {
        s1++;
        s2++;
    }
    return (tolower(*s1) - tolower(*s2));
}

static int NoCaseHashFn(const void *key, int nBuckets)
{
    const unsigned char *s = key;
    unsigned long hashcode;

    hashcode = 0;
    while (*s != '\0') {
        hashcode = hashcode * 31 + tolower(*s++);
    }
    return (hashcode % nBuckets);
}

/*
 * Function: CountEntry
 * --------------------
 * Callback that adds one to the integer addressed by clientData.
 */

static void CountEntry(void *key, void *value, void *clientData)
{
    (*(int *) clientData)++;
}

/*
 * Function: SumIntegerKey
 * -----------------------
 * Callback for a table with integer keys: adds the key to the long
 * addressed by clientData.
 */

static void SumIntegerKey(void *key, void *value, void *clientData)
{
    *(long *) clientData += *(int *) key;
}
