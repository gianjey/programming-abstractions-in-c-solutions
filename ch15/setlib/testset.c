/*
 * File: testset.c
 * ---------------
 * This program runs the test suite of settest.h on the
 * tree-based implementation of the set package in this folder,
 * which is the one the other exercises of the chapter use.
 */

#include <stdio.h>
#include "genlib.h"
#include "settest.h"

int main(void)
{
    int failures;

    printf("Testing set.c (binary search trees)\n");
    failures = TestSetPackage();
    if (failures == 0) {
        printf("All tests passed.\n");
    } else {
        printf("%d checks failed.\n", failures);
    }
    return ((failures == 0) ? 0 : 1);
}
