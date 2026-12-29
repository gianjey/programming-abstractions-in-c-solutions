/*
 * File: cvector.c
 * ---------------
 * Chapter 15, exercise 12.
 * This file implements the cvector.h interface.  The
 * representation and the functions that work on one bit follow
 * section 15.5 of the book.  The exercise asks for
 * CVectorIntersection and CVectorDifference, written on the
 * model of CVectorUnion: every word of the result is computed
 * from the corresponding words of the arguments with a single
 * bitwise operation, which processes all the elements stored in
 * the word at once.
 */

#include <stdio.h>
#include "genlib.h"
#include "cvector.h"

/*
 * Constants
 * ---------
 * BitsPerByte -- Number of bits in a byte
 * BitsPerLong -- Number of bits in an unsigned long
 * CVecWords   -- Number of words needed for RangeSize bits,
 *                rounded up
 */

#define BitsPerByte 8
#define BitsPerLong ((int) (BitsPerByte * sizeof (long)))
#define CVecWords ((RangeSize + BitsPerLong - 1) / BitsPerLong)

/*
 * Type: cVectorCDT
 * ----------------
 * A characteristic vector is an array of words.  Bit k of the
 * vector is bit number k % BitsPerLong (counting from the right)
 * of the word with index k / BitsPerLong.
 */

struct cVectorCDT {
    unsigned long words[CVecWords];
};

/* Private function prototypes */

static unsigned long BitMask(int k);

/* Exported entries */

cVectorADT NewCVector(void)
{
    cVectorADT cv;
    int i;

    cv = New(cVectorADT);
    for (i = 0; i < CVecWords; i++) {
        cv->words[i] = 0;
    }
    return (cv);
}

void FreeCVector(cVectorADT cv)
{
    FreeBlock(cv);
}

bool CVectorTest(cVectorADT cv, int k)
{
    if (k < 0 || k >= RangeSize) {
        Error("CVectorTest: Value is out of range");
    }
    return ((cv->words[k / BitsPerLong] & BitMask(k)) != 0);
}

void CVectorSet(cVectorADT cv, int k)
{
    if (k < 0 || k >= RangeSize) {
        Error("CVectorSet: Value is out of range");
    }
    cv->words[k / BitsPerLong] |= BitMask(k);
}

void CVectorClear(cVectorADT cv, int k)
{
    if (k < 0 || k >= RangeSize) {
        Error("CVectorClear: Value is out of range");
    }
    cv->words[k / BitsPerLong] &= ~BitMask(k);
}

/*
 * Implementation notes: CVectorUnion, CVectorIntersection,
 *                       CVectorDifference
 * --------------------------------------------------------
 * An element belongs to the union if its bit is 1 in either
 * vector, which is the definition of the OR operator.  It
 * belongs to the intersection if its bit is 1 in both vectors,
 * which is the AND operator.  It belongs to the difference if
 * its bit is 1 in the first vector and 0 in the second; the
 * complement of the second word has a 1 exactly where the
 * second vector has a 0, so the result is the AND of the first
 * word with that complement.  The bits beyond RangeSize in the
 * last word, if there are any, stay 0 in all three cases,
 * because they are 0 in the first argument.
 */

cVectorADT CVectorUnion(cVectorADT cv1, cVectorADT cv2)
{
    cVectorADT result;
    int i;

    result = New(cVectorADT);
    for (i = 0; i < CVecWords; i++) {
        result->words[i] = cv1->words[i] | cv2->words[i];
    }
    return (result);
}

cVectorADT CVectorIntersection(cVectorADT cv1, cVectorADT cv2)
{
    cVectorADT result;
    int i;

    result = New(cVectorADT);
    for (i = 0; i < CVecWords; i++) {
        result->words[i] = cv1->words[i] & cv2->words[i];
    }
    return (result);
}

cVectorADT CVectorDifference(cVectorADT cv1, cVectorADT cv2)
{
    cVectorADT result;
    int i;

    result = New(cVectorADT);
    for (i = 0; i < CVecWords; i++) {
        result->words[i] = cv1->words[i] & ~cv2->words[i];
    }
    return (result);
}

/* Private functions */

/*
 * Function: BitMask
 * Usage: mask = BitMask(k);
 * -------------------------
 * This function returns a word in which the only 1 bit is the
 * one that corresponds to element k within its word.
 */

static unsigned long BitMask(int k)
{
    return ((unsigned long) 1 << (k % BitsPerLong));
}
