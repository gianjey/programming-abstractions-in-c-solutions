/*
 * File: vector.h
 * --------------
 * Chapter 10, exercise 11.
 *
 * Interface for a vector: an ordered collection of values in
 * which the client may insert and delete elements at any index
 * position.  The types and the function prototypes are those
 * of the vector.h interface given in the book (Figure 10-6).
 */

#ifndef _vector_h
#define _vector_h

#include "genlib.h"

/*
 * Type: vectorElementT
 * --------------------
 * The type of the values stored in a vector: the generic
 * pointer type.
 */

typedef void *vectorElementT;

/*
 * Type: vectorADT
 * ---------------
 * The abstract type of a vector.
 */

typedef struct vectorCDT *vectorADT;

/*
 * Function: NewVector
 * Usage: vec = NewVector();
 * -------------------------
 * Creates a vector that holds no elements yet.
 */

vectorADT NewVector(void);

/*
 * Function: FreeVector
 * Usage: FreeVector(vec);
 * -----------------------
 * Frees the storage of the vector.  The elements themselves
 * belong to the client and are not freed.
 */

void FreeVector(vectorADT vec);

/*
 * Function: VectorLength
 * Usage: n = VectorLength(vec);
 * -----------------------------
 * Tells how many elements are in the vector at the moment.
 */

int VectorLength(vectorADT vec);

/*
 * Function: NthElement
 * Usage: element = NthElement(vec, n);
 * ------------------------------------
 * Returns the element at position n without changing the
 * vector.  Positions are numbered from 0, so the legal values
 * of n run from 0 to VectorLength(vec) - 1; any other value is
 * an error.
 */

vectorElementT NthElement(vectorADT vec, int n);

/*
 * Function: InsertElement
 * Usage: InsertElement(vec, element, pos);
 * ----------------------------------------
 * Inserts element in front of the element now at position pos,
 * so that the new element ends up at that position.  The legal
 * values of pos run from 0 to VectorLength(vec); the last one
 * adds the element at the end.  Any other value is an error.
 */

void InsertElement(vectorADT vec, vectorElementT element, int pos);

/*
 * Function: DeleteElement
 * Usage: DeleteElement(vec, pos);
 * -------------------------------
 * Removes the element at position pos, which must be between 0
 * and VectorLength(vec) - 1; any other value is an error.
 */

void DeleteElement(vectorADT vec, int pos);

#endif
