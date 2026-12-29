/*
 * File: testvec.c
 * ---------------
 * Chapter 10, exercise 11.
 *
 * Test program for the vector.h interface.  It uses only the
 * interface, so the same program tests the dynamic-array
 * implementation and the linked-list one, depending on the
 * file it is linked with.  After a short visible test with
 * strings, it applies a long random sequence of insertions and
 * deletions to a vector and to a plain array kept as a
 * reference, comparing the two after every operation.
 */

#include <stdio.h>
#include "genlib.h"
#include "random.h"
#include "vector.h"

#define MaxReference 400
#define NOperations 30000

/* Private function prototypes */

static void DisplayVector(string title, vectorADT vec);
static void RandomTest(void);

/* Main program */

int main(void)
{
    vectorADT vec;

    vec = NewVector();
    printf("Length of a new vector: %d\n", VectorLength(vec));
    InsertElement(vec, "C", 0);
    InsertElement(vec, "A", 0);
    InsertElement(vec, "B", 1);
    InsertElement(vec, "E", VectorLength(vec));
    InsertElement(vec, "D", 3);
    DisplayVector("After inserting C, A, B, E, D:", vec);
    DeleteElement(vec, 0);
    DisplayVector("After deleting position 0:", vec);
    DeleteElement(vec, VectorLength(vec) - 1);
    DisplayVector("After deleting the last element:", vec);
    DeleteElement(vec, 1);
    DisplayVector("After deleting position 1:", vec);
    DeleteElement(vec, 0);
    DeleteElement(vec, 0);
    DisplayVector("After deleting everything:", vec);
    InsertElement(vec, "Z", 0);
    DisplayVector("After inserting Z:", vec);
    FreeVector(vec);
    RandomTest();
    return (0);
}

/*
 * Function: DisplayVector
 * Usage: DisplayVector(title, vec);
 * ---------------------------------
 * Lists a vector of strings.
 */

static void DisplayVector(string title, vectorADT vec)
{
    int i;

    printf("%s", title);
    for (i = 0; i < VectorLength(vec); i++) {
        printf(" %s", (string) NthElement(vec, i));
    }
    printf("  (length %d)\n", VectorLength(vec));
}

/*
 * Function: RandomTest
 * Usage: RandomTest();
 * --------------------
 * Performs NOperations random insertions and deletions at
 * random positions (the first and the last position are chosen
 * more often than chance alone would do).  The elements are
 * the addresses of the entries of a static array, which makes
 * every element distinct.
 */

static void RandomTest(void)
{
    static int values[NOperations];
    static int *reference[MaxReference];
    vectorADT vec;
    int i, j, n, pos, errors;

    Randomize();
    vec = NewVector();
    n = errors = 0;
    for (i = 0; i < NOperations; i++) {
        if (n < MaxReference && (n == 0 || RandomChance(0.52))) {
            pos = RandomInteger(0, n);
            if (RandomChance(0.1)) pos = 0;
            if (RandomChance(0.1)) pos = n;
            for (j = n; j > pos; j--) {
                reference[j] = reference[j - 1];
            }
            reference[pos] = &values[i];
            n++;
            InsertElement(vec, &values[i], pos);
        } else {
            pos = RandomInteger(0, n - 1);
            if (RandomChance(0.1)) pos = 0;
            if (RandomChance(0.1)) pos = n - 1;
            for (j = pos; j < n - 1; j++) {
                reference[j] = reference[j + 1];
            }
            n--;
            DeleteElement(vec, pos);
        }
        if (VectorLength(vec) != n) errors++;
        for (j = 0; j < n && j < VectorLength(vec); j++) {
            if (NthElement(vec, j) != reference[j]) errors++;
        }
    }
    printf("Random test: %d operations, final length %d, %d errors\n",
           NOperations, n, errors);
    FreeVector(vec);
}
