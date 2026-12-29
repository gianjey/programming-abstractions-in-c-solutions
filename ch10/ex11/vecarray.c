/*
 * File: vecarray.c
 * ----------------
 * Chapter 10, exercise 11 (dynamic-array version).
 *
 * Implementation of the vector.h interface in which the
 * elements are stored, in order, at the beginning of a dynamic
 * array.  NthElement takes constant time; insertion and
 * deletion must shift the elements that follow the position
 * and take time proportional to their number.  When the array
 * is full it is replaced by one twice as large.
 */

#include <stdio.h>
#include "genlib.h"
#include "vector.h"

/*
 * Constant: InitialVectorSize
 * ---------------------------
 * The size of the array allocated by NewVector.
 */

#define InitialVectorSize 10

/*
 * Type: vectorCDT
 * ---------------
 * elements -- dynamic array holding the elements
 * count    -- number of elements in use
 * size     -- allocated size of the array
 */

struct vectorCDT {
    vectorElementT *elements;
    int count;
    int size;
};

/* Private function prototypes */

static void ExpandVector(vectorADT vec);

/* Exported entries */

vectorADT NewVector(void)
{
    vectorADT vec;

    vec = New(vectorADT);
    vec->elements = NewArray(InitialVectorSize, vectorElementT);
    vec->count = 0;
    vec->size = InitialVectorSize;
    return (vec);
}

void FreeVector(vectorADT vec)
{
    FreeBlock(vec->elements);
    FreeBlock(vec);
}

int VectorLength(vectorADT vec)
{
    return (vec->count);
}

vectorElementT NthElement(vectorADT vec, int n)
{
    if (n < 0 || n >= vec->count) {
        Error("NthElement: index out of range");
    }
    return (vec->elements[n]);
}

/*
 * Implementation notes: InsertElement
 * -----------------------------------
 * The elements from pos to the end move up one place, starting
 * with the last one so that nothing is overwritten.
 */

void InsertElement(vectorADT vec, vectorElementT element, int pos)
{
    int i;

    if (pos < 0 || pos > vec->count) {
        Error("InsertElement: position out of range");
    }
    if (vec->count == vec->size) ExpandVector(vec);
    for (i = vec->count; i > pos; i--) {
        vec->elements[i] = vec->elements[i - 1];
    }
    vec->elements[pos] = element;
    vec->count++;
}

void DeleteElement(vectorADT vec, int pos)
{
    int i;

    if (pos < 0 || pos >= vec->count) {
        Error("DeleteElement: position out of range");
    }
    for (i = pos; i < vec->count - 1; i++) {
        vec->elements[i] = vec->elements[i + 1];
    }
    vec->count--;
}

/* Private functions */

/*
 * Function: ExpandVector
 * Usage: ExpandVector(vec);
 * -------------------------
 * Doubles the capacity of the vector by copying the elements
 * into a new array.
 */

static void ExpandVector(vectorADT vec)
{
    vectorElementT *array;
    int i;

    array = NewArray(vec->size * 2, vectorElementT);
    for (i = 0; i < vec->count; i++) {
        array[i] = vec->elements[i];
    }
    FreeBlock(vec->elements);
    vec->elements = array;
    vec->size *= 2;
}
