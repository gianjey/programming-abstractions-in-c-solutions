/*
 * File: ex02.c
 * ------------
 * Chapter 5, exercise 2.  This program solves the Tower of Hanoi
 * puzzle with a version of MoveTower whose simple case is n == 0
 * instead of n == 1.
 *
 * Answer to the question in the exercise: the implementation gets
 * shorter.  With 1 as the simple case, the call to MoveSingleDisk
 * has to appear twice (once in the simple case and once in the
 * recursive case).  With 0 as the simple case there is nothing at
 * all to do for an empty tower, so the body reduces to a single
 * if statement that guards the three steps of the recursive
 * decomposition, and MoveSingleDisk appears only once.  As a bonus
 * the function now also works for a tower of zero disks, where the
 * original version would recurse forever.
 */

#include <stdio.h>
#include "genlib.h"
#include "simpio.h"

/* Private function prototypes */

static void MoveTower(int n, char start, char finish, char temp);
static void MoveSingleDisk(char start, char finish);

/* Main program */

int main(void)
{
    int n;

    printf("Enter number of disks: ");
    n = GetInteger();
    if (n < 0) Error("The number of disks cannot be negative");
    MoveTower(n, 'A', 'B', 'C');
    return (0);
}

/*
 * Function: MoveTower
 * Usage: MoveTower(n, start, finish, temp);
 * -----------------------------------------
 * This function moves a tower of n disks from the start spire
 * to the finish spire, using temp as the temporary holding
 * place.  A tower of zero disks requires no work, which is the
 * simple case.
 */

static void MoveTower(int n, char start, char finish, char temp)
{
    if (n != 0) {
        MoveTower(n - 1, start, temp, finish);
        MoveSingleDisk(start, finish);
        MoveTower(n - 1, temp, finish, start);
    }
}

/*
 * Function: MoveSingleDisk
 * Usage: MoveSingleDisk(start, finish);
 * -------------------------------------
 * This function reports the move of the top disk of the start
 * spire to the finish spire.
 */

static void MoveSingleDisk(char start, char finish)
{
    printf("%c -> %c\n", start, finish);
}
