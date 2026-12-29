/*
 * File: settest.h
 * ---------------
 * This interface exports a test suite for the set.h interface.
 * The suite uses nothing but the functions in set.h and in
 * iterator.h, so the same tests can be run on every
 * implementation of the set package in this chapter (the tree
 * version in setlib/, the list version of exercise 4 and the
 * hybrid version of exercise 13).
 */

#ifndef _settest_h
#define _settest_h

/*
 * Function: TestSetPackage
 * Usage: failures = TestSetPackage();
 * -----------------------------------
 * This function runs the tests on the implementation of set.h
 * linked with the program, prints one line per group of tests
 * and returns the number of checks that failed.
 */

int TestSetPackage(void);

#endif
