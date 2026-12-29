/*
 * File: cvector.h
 * ---------------
 * This interface exports the type cVectorADT, a characteristic
 * vector packed into machine words: one bit for each integer
 * between 0 and RangeSize - 1, which is 1 if the integer
 * belongs to the set the vector represents.  The type and the
 * functions CVectorTest, CVectorSet, CVectorClear and
 * CVectorUnion are those described in section 15.5 of the book;
 * CVectorIntersection and CVectorDifference are the subject of
 * exercise 12.
 */

#ifndef _cvector_h
#define _cvector_h

#include "genlib.h"

/*
 * Constant: RangeSize
 * -------------------
 * The elements of the sets are restricted to the integers
 * between 0 and RangeSize - 1.
 */

#define RangeSize 256

/*
 * Type: cVectorADT
 * ----------------
 * This is the abstract type of a characteristic vector.
 */

typedef struct cVectorCDT *cVectorADT;

/*
 * Functions: NewCVector, FreeCVector
 * Usage: cv = NewCVector();
 *        FreeCVector(cv);
 * ----------------------------------
 * NewCVector returns a vector in which every bit is 0 (the
 * empty set); FreeCVector frees a vector.
 */

cVectorADT NewCVector(void);
void FreeCVector(cVectorADT cv);

/*
 * Functions: CVectorTest, CVectorSet, CVectorClear
 * Usage: if (CVectorTest(cv, k)) . . .
 *        CVectorSet(cv, k);
 *        CVectorClear(cv, k);
 * ------------------------------------------------
 * These functions return the state of bit k, set it to 1 and
 * set it to 0.  It is an error if k is not in the range.
 */

bool CVectorTest(cVectorADT cv, int k);
void CVectorSet(cVectorADT cv, int k);
void CVectorClear(cVectorADT cv, int k);

/*
 * Functions: CVectorUnion, CVectorIntersection, CVectorDifference
 * Usage: cv = CVectorUnion(cv1, cv2);
 *        cv = CVectorIntersection(cv1, cv2);
 *        cv = CVectorDifference(cv1, cv2);
 * ---------------------------------------------------------------
 * Each function returns a new vector, which represents the
 * union, the intersection or the difference (the elements of
 * the first set that are not in the second) of the sets
 * represented by the arguments.  The arguments are not changed.
 */

cVectorADT CVectorUnion(cVectorADT cv1, cVectorADT cv2);
cVectorADT CVectorIntersection(cVectorADT cv1, cVectorADT cv2);
cVectorADT CVectorDifference(cVectorADT cv1, cVectorADT cv2);

#endif
