/*
 * File: ex16.c
 * ------------
 * Chapter 2, programming exercise 16.
 * Simulates dynamic allocation without malloc.  The function
 * myalloc hands out consecutive pieces of one large global array;
 * memory obtained from it is never given back.  The test program
 * allocates a few blocks, uses them, and shows where each block
 * lies inside the array and what happens when the space runs out.
 */

#include <stdio.h>
#include <string.h>
#include "genlib.h"

/*
 * Constants
 * ---------
 * HeapSize   -- Number of bytes available for allocation
 * Alignment  -- Every block starts at a multiple of this value
 */

#define HeapSize  10000
#define Alignment (sizeof (alignT))

/*
 * Type: alignT
 * ------------
 * A union of the types with the strictest storage requirements.
 * Declaring the pool as an array of alignT guarantees that its
 * first byte, and so every offset that is a multiple of Alignment,
 * is a legal address for a value of any ordinary type.
 */

typedef union {
    long l;
    long long ll;
    double d;
    long double ld;
    void *p;
    void (*fp)(void);
} alignT;

/*
 * Private variables
 * -----------------
 * heap      -- The global array from which all blocks are taken
 * nextFree  -- Offset in bytes of the first byte not yet given
 *              out.  Its static initialization to 0 is what makes
 *              the first call to myalloc work: the first block
 *              starts at the beginning of the array.
 */

static alignT heap[(HeapSize + Alignment - 1) / Alignment];
static size_t nextFree = 0;

/* Private function prototypes */

static void *myalloc(size_t nBytes);
static void ReportBlock(string name, void *block, size_t nBytes);

/* Main program */

int main(void)
{
    char *text;
    int *numbers;
    double *reals;
    void *big;
    size_t rest;
    int i;

    text = myalloc(6);
    ReportBlock("text", text, 6);
    numbers = myalloc(10 * sizeof (int));
    ReportBlock("numbers", numbers, 10 * sizeof (int));
    reals = myalloc(3 * sizeof (double));
    ReportBlock("reals", reals, 3 * sizeof (double));

    strcpy(text, "hello");
    for (i = 0; i < 10; i++) numbers[i] = i * i;
    for (i = 0; i < 3; i++) reals[i] = i / 2.0;
    printf("text = \"%s\"\n", text);
    printf("numbers =");
    for (i = 0; i < 10; i++) printf(" %d", numbers[i]);
    printf("\nreals =");
    for (i = 0; i < 3; i++) printf(" %g", reals[i]);
    printf("\n");

    big = myalloc(HeapSize);
    printf("myalloc(%d) %s\n", HeapSize,
           (big == NULL) ? "returns NULL: not enough space left"
                         : "succeeds (unexpected)");
    rest = HeapSize - nextFree;
    big = myalloc(rest);
    ReportBlock("rest", big, rest);
    printf("myalloc(1) %s\n",
           (myalloc(1) == NULL) ? "returns NULL: the array is used up"
                                : "succeeds (unexpected)");
    return 0;
}

/*
 * Function: myalloc
 * Usage: ptr = myalloc(nBytes);
 * -----------------------------
 * Returns a pointer to a block of nBytes bytes taken from the
 * global array, beginning where the previous block left off.  Like
 * malloc, the function returns NULL when there is not enough room
 * left.  The memory stays assigned for the lifetime of the program:
 * there is no way to free it.
 *
 * The size of each block is rounded up to a multiple of Alignment
 * before the position is advanced, so that the next block also
 * starts at an address suitable for any type of data.  The pointer
 * to the block is computed by treating the pool as an array of
 * bytes.
 */

static void *myalloc(size_t nBytes)
{
    void *block;
    size_t rounded;

    if (nBytes > HeapSize - nextFree) return (NULL);
    block = (char *) heap + nextFree;
    rounded = (nBytes + Alignment - 1) / Alignment * Alignment;
    if (rounded > HeapSize - nextFree) rounded = HeapSize - nextFree;
    nextFree += rounded;
    return (block);
}

/*
 * Function: ReportBlock
 * Usage: ReportBlock(name, block, nBytes);
 * ----------------------------------------
 * Displays the position of a block inside the global array.
 */

static void ReportBlock(string name, void *block, size_t nBytes)
{
    if (block == NULL) {
        printf("%-8s could not be allocated\n", name);
    } else {
        printf("%-8s %5lu bytes at offset %5lu\n", name,
               (unsigned long) nBytes,
               (unsigned long) ((char *) block - (char *) heap));
    }
}
