/*
 * File: hanoi.c
 * -------------
 * Chapter 8, programming exercise 3.
 *
 * This program solves the Tower of Hanoi puzzle without recursion.
 * It keeps an explicit stack of pending tasks, each of which is a
 * pointer to a record that says how many disks have to be moved
 * and which spires act as start, finish and temporary storage.
 * The stack initially holds the single task of moving the whole
 * tower.  The program repeatedly pops a task and executes it: a
 * task for one disk is carried out directly, while a task for n
 * disks is replaced by the three smaller tasks into which the
 * recursive solution of Chapter 4 would decompose it.
 *
 * The stack is the general-purpose one (stackElementT is void *).
 * The moves are displayed in the same form as in Chapter 4.
 */

#include <stdio.h>
#include "genlib.h"
#include "simpio.h"
#include "stack.h"

/*
 * Type: taskT
 * -----------
 * A pending task: move a tower of n disks from spire start to
 * spire finish, using spire temp as temporary storage.
 */

typedef struct {
    int n;
    char start, finish, temp;
} *taskT;

/* Private function prototypes */

static void MoveTower(int n, char start, char finish, char temp);
static void MoveSingleDisk(char start, char finish);
static taskT NewTask(int n, char start, char finish, char temp);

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
 * Moves a tower of n disks from start to finish using temp as the
 * temporary spire.  Executing a task with more than one disk means
 * pushing its three subtasks:
 *
 *   1. move n - 1 disks from start to temp;
 *   2. move one disk from start to finish;
 *   3. move n - 1 disks from temp to finish.
 *
 * They are pushed in the order 3, 2, 1 because a stack returns its
 * elements last-in/first-out and subtask 1 has to be executed
 * first.  Each task record is freed as soon as it has been
 * executed.
 */

static void MoveTower(int n, char start, char finish, char temp)
{
    stackADT pending;
    taskT task;

    pending = NewStack();
    if (n > 0) Push(pending, NewTask(n, start, finish, temp));
    while (!StackIsEmpty(pending)) {
        task = Pop(pending);
        if (task->n == 1) {
            MoveSingleDisk(task->start, task->finish);
        } else {
            Push(pending, NewTask(task->n - 1, task->temp,
                                  task->finish, task->start));
            Push(pending, NewTask(1, task->start,
                                  task->finish, task->temp));
            Push(pending, NewTask(task->n - 1, task->start,
                                  task->temp, task->finish));
        }
        FreeBlock(task);
    }
    FreeStack(pending);
}

/*
 * Function: MoveSingleDisk
 * Usage: MoveSingleDisk(start, finish);
 * -------------------------------------
 * Records the move of the top disk of spire start to spire finish.
 */

static void MoveSingleDisk(char start, char finish)
{
    printf("%c -> %c\n", start, finish);
}

/*
 * Function: NewTask
 * Usage: task = NewTask(n, start, finish, temp);
 * ----------------------------------------------
 * Allocates a task record and fills in its fields.
 */

static taskT NewTask(int n, char start, char finish, char temp)
{
    taskT task;

    task = New(taskT);
    task->n = n;
    task->start = start;
    task->finish = finish;
    task->temp = temp;
    return (task);
}
