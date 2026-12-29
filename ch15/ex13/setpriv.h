/*
 * File: setpriv.h
 * ---------------
 * Chapter 15, exercise 13.
 * This file declares one extra function of the hybrid set
 * package.  It is NOT part of the set.h interface and ordinary
 * clients have no use for it: the representation of a set is
 * supposed to be invisible.  It exists only so that the test
 * program can verify that the representation changes when, and
 * only when, it should.
 */

#ifndef _setpriv_h
#define _setpriv_h

#include "genlib.h"
#include "set.h"

/*
 * Function: SetUsesCVector
 * Usage: if (SetUsesCVector(set)) . . .
 * -------------------------------------
 * This function returns TRUE if the set is currently stored as
 * a characteristic vector and FALSE if it is stored as a binary
 * search tree.
 */

bool SetUsesCVector(setADT set);

#endif
