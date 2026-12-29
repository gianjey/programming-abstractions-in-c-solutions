/*
 * File: ex05.c
 * ------------
 * Chapter 10, exercise 5.
 *
 * Test program for the priority-queue extension of the
 * linked-list queue (PriorityEnqueue in queue.h / queue.c).
 * It checks that
 *   - a client that uses only Enqueue still gets FIFO order;
 *   - PriorityEnqueue orders the elements by priority, and by
 *     arrival among elements of equal priority;
 *   - the two kinds of insertion can be mixed and the tail
 *     pointer stays correct (Enqueue after PriorityEnqueue).
 * Each test prints the order in which the elements come out
 * next to the order that is expected.
 */

#include <stdio.h>
#include "genlib.h"
#include "strlib.h"
#include "queue.h"

/* Private function prototypes */

static string DrainQueue(queueADT queue);
static void Check(string title, string actual, string expected);

static int failures = 0;

/* Main program */

int main(void)
{
    queueADT queue;

    queue = NewQueue();

    Enqueue(queue, "A");
    Enqueue(queue, "B");
    Enqueue(queue, "C");
    Check("Enqueue only", DrainQueue(queue), "A B C");

    PriorityEnqueue(queue, "c3", 3);
    PriorityEnqueue(queue, "a1", 1);
    PriorityEnqueue(queue, "b2", 2);
    PriorityEnqueue(queue, "d1", 1);
    PriorityEnqueue(queue, "e3", 3);
    PriorityEnqueue(queue, "f2", 2);
    Check("Priorities, ties in FIFO order",
          DrainQueue(queue), "a1 d1 b2 f2 c3 e3");

    PriorityEnqueue(queue, "p5", 5);
    Enqueue(queue, "x");
    PriorityEnqueue(queue, "p9", 9);
    Enqueue(queue, "y");
    PriorityEnqueue(queue, "p0", 0);
    PriorityEnqueue(queue, "n", -4);
    Check("Mixed with Enqueue", DrainQueue(queue), "n p0 p5 p9 x y");

    PriorityEnqueue(queue, "m2", 2);
    PriorityEnqueue(queue, "m1", 1);
    if (QueueLength(queue) != 2
        || !StringEqual(GetQueueElement(queue, 0), "m1")
        || !StringEqual(GetQueueElement(queue, 1), "m2")) {
        printf("FAILED: QueueLength / GetQueueElement\n");
        failures++;
    }
    (void) Dequeue(queue);
    Enqueue(queue, "z");
    PriorityEnqueue(queue, "m3", 3);
    Check("After a partial dequeue", DrainQueue(queue), "m2 m3 z");

    FreeQueue(queue);
    if (failures == 0) {
        printf("All tests passed.\n");
    } else {
        printf("%d test(s) failed.\n", failures);
    }
    return (failures != 0);
}

/*
 * Function: DrainQueue
 * Usage: str = DrainQueue(queue);
 * -------------------------------
 * Dequeues every element (the elements must be strings) and
 * returns them, in the order of removal, separated by spaces.
 */

static string DrainQueue(queueADT queue)
{
    string result;

    result = "";
    while (!QueueIsEmpty(queue)) {
        if (StringLength(result) > 0) result = Concat(result, " ");
        result = Concat(result, (string) Dequeue(queue));
    }
    return (result);
}

/*
 * Function: Check
 * Usage: Check(title, actual, expected);
 * --------------------------------------
 * Prints the two strings and records a failure if they differ.
 */

static void Check(string title, string actual, string expected)
{
    printf("%s\n   got:      %s\n   expected: %s\n",
           title, actual, expected);
    if (!StringEqual(actual, expected)) {
        printf("   FAILED\n");
        failures++;
    }
}
