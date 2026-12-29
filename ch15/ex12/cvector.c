/*
 * File: cvector.c
 * ---------------
 * Chapter 15, exercise 12.
 * This file implements the cvector.h interface: characteristic
 * vectors packed into machine words, the technique of section
 * 15.5 of the book.  The exercise asks for CVectorIntersection
 * and CVectorDifference, written on the model of CVectorUnion:
 * every word of the result is computed from the corresponding
 * words of the arguments with a single bitwise operation, which
 * processes all the elements stored in the word at once.
 *
 * The interface is the one the chapter describes; this complete
 * package (how the bits are laid out and addressed, and the
 * code of all the functions) was written for this repository.
 */

#include <stdio.h>
#include <limits.h>
#include "genlib.h"
#include "cvector.h"

/*
 * Type: packT
 * -----------
 * The bits of a vector are stored in groups ("packs"), each of
 * which is one value of this unsigned type.
 */

typedef unsigned long packT;

/*
 * Constants: PackBits, NPacks
 * ---------------------------
 * PackBits is the number of bits in a pack.  NPacks is the
 * number of packs a vector needs: the last element,
 * RangeSize - 1, determines the index of the last pack.
 */

#define PackBits ((int) (CHAR_BIT * sizeof (packT)))
#define NPacks ((RangeSize - 1) / PackBits + 1)

/*
 * Type: cVectorCDT
 * ----------------
 * A characteristic vector is an array of packs.  The elements
 * are assigned to the packs in increasing order, PackBits at a
 * time, and inside a pack the element with the lowest value
 * owns the rightmost (least significant) bit.
 */

struct cVectorCDT {
    packT pack[NPacks];
};

/*
 * Type: placeT
 * ------------
 * This record says where the bit of an element is: in which
 * pack of the vector, and which bit of that pack (as a value
 * with that one bit set).
 */

typedef struct {
    packT *pack;
    packT bit;
} placeT;

/* Private function prototypes */

static placeT PlaceOf(cVectorADT cv, int k, string caller);

/* Exported entries */

cVectorADT NewCVector(void)
{
    cVectorADT cv;
    int i;

    cv = New(cVectorADT);
    for (i = 0; i < NPacks; i++) {
        cv->pack[i] = 0;
    }
    return (cv);
}

void FreeCVector(cVectorADT cv)
{
    FreeBlock(cv);
}

bool CVectorTest(cVectorADT cv, int k)
{
    placeT place;

    place = PlaceOf(cv, k, "CVectorTest");
    return ((*place.pack & place.bit) != 0);
}

void CVectorSet(cVectorADT cv, int k)
{
    placeT place;

    place = PlaceOf(cv, k, "CVectorSet");
    *place.pack |= place.bit;
}

void CVectorClear(cVectorADT cv, int k)
{
    placeT place;

    place = PlaceOf(cv, k, "CVectorClear");
    *place.pack &= ~place.bit;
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
 * complement of the second pack has a 1 exactly where the
 * second vector has a 0, so the result is the AND of the first
 * pack with that complement.  The bits beyond RangeSize in the
 * last pack, if there are any, stay 0 in all three cases,
 * because they are 0 in the first argument.
 */

cVectorADT CVectorUnion(cVectorADT cv1, cVectorADT cv2)
{
    cVectorADT cv;
    int i;

    cv = New(cVectorADT);
    for (i = 0; i < NPacks; i++) {
        cv->pack[i] = cv1->pack[i] | cv2->pack[i];
    }
    return (cv);
}

cVectorADT CVectorIntersection(cVectorADT cv1, cVectorADT cv2)
{
    cVectorADT cv;
    int i;

    cv = New(cVectorADT);
    for (i = 0; i < NPacks; i++) {
        cv->pack[i] = cv1->pack[i] & cv2->pack[i];
    }
    return (cv);
}

cVectorADT CVectorDifference(cVectorADT cv1, cVectorADT cv2)
{
    cVectorADT cv;
    int i;

    cv = New(cVectorADT);
    for (i = 0; i < NPacks; i++) {
        cv->pack[i] = cv1->pack[i] & ~cv2->pack[i];
    }
    return (cv);
}

/* Private functions */

/*
 * Function: PlaceOf
 * Usage: place = PlaceOf(cv, k, "CVectorTest");
 * ---------------------------------------------
 * This function locates the bit of element k in the vector cv.
 * It is also where the three functions that work on one element
 * have their argument checked: if k is not between 0 and
 * RangeSize - 1, the function reports an error in the name of
 * the exported function caller.
 */

static placeT PlaceOf(cVectorADT cv, int k, string caller)
{
    placeT place;

    if (k < 0 || k >= RangeSize) {
        Error("%s: %d is not between 0 and %d", caller, k, RangeSize - 1);
    }
    place.pack = &cv->pack[k / PackBits];
    place.bit = (packT) 1 << (k % PackBits);
    return (place);
}
